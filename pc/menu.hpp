#pragma once
#include "font.hpp"
#include "../include/scroll_menu.h"
#include "../include/player_pad.h"
#include <functional>
#include <map>

namespace turismo {
struct MenuLayout {
    short scroll_off;
    signed char idx[24],alpha[24];
    short x[24],y[24];
};
// Original scroll-menu C emits native drawing jobs instead of 24-bit
// ordering-table pointers. Each bucket preserves prepend order.
class MenuRenderer {
public:
    explicit MenuRenderer(PrimitiveRenderer& renderer);
    MenuRenderer(PrimitiveRenderer& renderer,std::span<const std::uint8_t> font_atlas);
    int poll(ScrollMenu& menu, ::PadState& pad, const std::function<void(int)>& sound = {});
    MenuLayout draw(ScrollMenu& menu, int x, int y, int brightness, unsigned frame);
    int invoke(const std::function<int()>& callback, const std::function<void(int)>& play_sound = {});
    void render(const std::function<void()>& callback);
    void enqueue(int bucket, std::function<void()> job);
    PrimitiveRenderer& renderer;
    BitmapFont font;
    unsigned selected_font=3, rgb=0x808080;
    bool semitransparent=false;
    std::function<void(int)> sound;
private:
    std::map<int,std::vector<std::function<void()>>,std::greater<int>> jobs_;
};
// GTOS menu_draw_screen bitmap header (blue banner, title, red underline).
// Call inside MenuRenderer::render; flags and palette come from the screen
// descriptor (flags byte 1 is the title alignment).
void draw_menu_header(MenuRenderer&,const char* title,int flags,int palette,int x=0,int y=0);
}
