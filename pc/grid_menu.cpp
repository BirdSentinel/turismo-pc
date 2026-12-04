#include "grid_menu.hpp"
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/menu.h"
#include "../src/GTMAIN/race_entry.h"
#include "../include/menu_input.h"
ScrollMenuScreen native_grid_g_gtmain_race_grid_menu_screen{};
RaceEntry native_grid_g_gtmain_race_entries[6]{};
short native_grid_g_gtmain_quick_menu_car_yaw=0;
signed char native_grid_g_gtmain_quick_menu_show_car_flag=0;
signed char* native_grid_g_gtmain_menu_runner_ptr=nullptr;
int native_grid_race_grid_update(void);
int native_grid_race_grid_draw(int,int,int,int,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
extern signed char g_gtos_ui_pulse_frame;
}
namespace {
thread_local turismo::GridStep* active=nullptr;
thread_local const turismo::SystemData* names=nullptr;
thread_local const std::function<void(int,int,int,int,int,unsigned)>* preview=nullptr;
}
extern "C" {
void native_grid_menu_bgm_poll(){}
void native_grid_spin_quick_menu_car(){auto& yaw=native_grid_g_gtmain_quick_menu_car_yaw;yaw=(yaw+10)&4095;}
void native_grid_menu_play_sfx_gtmain(int id){active->sounds.push_back(id);}
int native_grid_car_name_by_index(int id){return reinterpret_cast<int>(names->car_names.at(id).c_str());}
void native_grid_draw_car_preview(int ot,int x,int y,int yaw,int focal,int car,int,int){(*preview)(ot,x,y,yaw,focal,car);}
}
namespace turismo {
GridMenu::GridMenu(std::array<OpponentEntry,6> entries):entries_(entries){
    unsigned slots=0;for(auto entry:entries){if(entry.grid_slot>=6 || entry.car_id>=344 || (slots&(1u<<entry.grid_slot)))
        throw std::invalid_argument("Invalid starting grid");slots|=1u<<entry.grid_slot;}
    for(auto& item:items_){item.flags=8;item.data=const_cast<char*>("");}
    menu_={6,0,6,7,items_.data(),1,16,8,1,0};
}
GridStep GridMenu::update(std::uint16_t pressed,std::uint16_t repeated){
    if(active)throw std::logic_error("Nested grid input");GridStep step;InputState input{};input.active=1;input.pressed=pressed;input.repeated=repeated;
    active=&step;native_grid_g_gtmain_menu_runner_ptr=reinterpret_cast<signed char*>(&input);
    native_grid_g_gtmain_race_grid_menu_screen.menu=menu_;native_grid_g_gtmain_quick_menu_car_yaw=yaw_;
    struct Reset {~Reset(){active=nullptr;native_grid_g_gtmain_menu_runner_ptr=nullptr;}} reset;
    step.back=native_grid_race_grid_update()!=0;menu_=native_grid_g_gtmain_race_grid_menu_screen.menu;
    yaw_=native_grid_g_gtmain_quick_menu_car_yaw;show_=native_grid_g_gtmain_quick_menu_show_car_flag;return step;
}
void GridMenu::draw(MenuRenderer& drawing,const SystemData& system,unsigned frame,const std::function<void(int,int,int,int,int,unsigned)>& render_car){
    if(preview || !render_car)throw std::logic_error("Invalid/nested grid rendering");
    native_grid_g_gtmain_race_grid_menu_screen.menu=menu_;native_grid_g_gtmain_quick_menu_car_yaw=yaw_;native_grid_g_gtmain_quick_menu_show_car_flag=show_;
    for(unsigned i=0;i<6;++i){auto& entry=native_grid_g_gtmain_race_entries[i];entry.id=static_cast<short>(entries_[i].car_id);
        entry.color=static_cast<unsigned char>(entries_[i].color);entry.grid_slot=static_cast<signed char>(entries_[i].grid_slot);}
    names=&system;preview=&render_car;g_gtos_ui_pulse_frame=frame%16;
    struct Reset {~Reset(){names=nullptr;preview=nullptr;native_grid_g_gtmain_race_grid_menu_screen.menu.items=nullptr;}} reset;
    drawing.render([&]{bmp_font_select(3);font_set_code(0);bmp_font_set_color(0x808080);
        const char* title="Starting Line-up";bmp_font_draw_string(16,(320-drawing.font.width(3,title))/2,17,title);
        native_grid_race_grid_draw(32,0,0,0,255);});
    menu_.scroll_direction=native_grid_g_gtmain_race_grid_menu_screen.menu.scroll_direction;
    menu_.scroll_timer=native_grid_g_gtmain_race_grid_menu_screen.menu.scroll_timer;
}
}
