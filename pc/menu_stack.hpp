#pragma once
#include "../include/menu_context.h"
#include <functional>

namespace turismo {
// Owns actual original 32-bit menu context storage. Native callbacks replace
// frame-loop hardware services; all screen-stack/slide decisions remain C.
class MenuStack {
public:
    MenuStack();
    void start(GTScreenDescriptor& screen);
    int update(const std::function<int(MenuContext&)>& poll);
    void draw(const std::function<void(GTScreenDescriptor&,int,int,bool)>& callback);
    int push(GTScreenDescriptor& screen);
    int pop();
    bool exiting() const { return context.exiting!=0; }
    MenuContext context{};
    std::function<int(MenuContext&)> poll_pads;
    std::function<void(GTScreenDescriptor&,int,int,bool)> draw_screen;
};
}
