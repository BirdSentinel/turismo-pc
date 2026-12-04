#include "menu_stack.hpp"
#include <cstddef>
#include <stdexcept>
extern "C" {
MenuContext* g_gtos_active_menu_ctx=nullptr;
char g_gtos_ui_blink_phase[4]{},g_gtos_menu_overlay_active=0;
void menu_draw_frame(void);
int menu_update_frame(void);
int menu_push_screen(int);
int menu_pop_screen(void);
void player_pad_init(PadState*);
extern KeyRepeat g_gtos_key_repeat_default;
}
namespace turismo {
namespace {
thread_local MenuStack* active=nullptr;
struct Scope {
    MenuStack* previous; MenuContext* previous_context;
    Scope(MenuStack& stack):previous(active),previous_context(g_gtos_active_menu_ctx) {
        if(active && active!=&stack) throw std::logic_error("Nested different menu stacks");
        active=&stack; g_gtos_active_menu_ctx=&stack.context;
    }
    ~Scope() {active=previous;g_gtos_active_menu_ctx=previous_context;}
};
static_assert(sizeof(void*)==4 && sizeof(PadState)==74);
static_assert(offsetof(MenuContext,pad)==2 && offsetof(MenuContext,screens)==0xc0);
static_assert(offsetof(MenuContext,depth)==0x100 && offsetof(MenuContext,slide_x)==0x106);
static_assert(offsetof(MenuContext,width)==0x10a && offsetof(MenuContext,use_bmp_header)==0x112);
}
MenuStack::MenuStack() {
    context.width=320; context.height=240; context.step_x=27; context.step_y=12;
    context.use_bmp_header=1;
    g_gtos_key_repeat_default={30,10,0};
    player_pad_init(&context.pad[0]); player_pad_init(&context.pad[1]);
}
void MenuStack::start(GTScreenDescriptor& screen) {
    Scope scope(*this);
    context.depth=0; context.screens[0]=&screen; context.exiting=0; context.slide=0;
    context.leaving=nullptr;
    if(screen.init) screen.init();
}
int MenuStack::update(const std::function<int(MenuContext&)>& poll) {
    if(!context.screens[context.depth]) throw std::logic_error("Menu has no initial screen");
    Scope scope(*this); poll_pads=poll;
    return menu_update_frame();
}
void MenuStack::draw(const std::function<void(GTScreenDescriptor&,int,int,bool)>& callback) {
    Scope scope(*this); draw_screen=callback;
    menu_draw_frame();
}
int MenuStack::push(GTScreenDescriptor& screen) { Scope scope(*this); return menu_push_screen(reinterpret_cast<int>(&screen)); }
int MenuStack::pop() { Scope scope(*this); return menu_pop_screen(); }
}
extern "C" {
int invoke_callback(int callback) { return callback ? reinterpret_cast<int(*)()>(callback)() : 0; }
int menu_poll_pads(void) {
    auto& stack=*turismo::active;
    return stack.poll_pads ? stack.poll_pads(stack.context) : 1;
}
void kanji_cache_disable(void) { g_gtos_menu_overlay_active=0; }
void kanji_cache_init(void) {
    // Text is drawn directly from native font resources; no hardware glyph DMA.
}
void menu_draw_screen(int address,int x,int y,int leaving) {
    auto& context=*reinterpret_cast<MenuContext*>(address);
    auto* screen=leaving ? context.leaving : context.screens[context.depth];
    if(screen && turismo::active->draw_screen) turismo::active->draw_screen(*screen,x,y,leaving!=0);
}
}
