#include "simulation_list.hpp"
#include <algorithm>
#include <stdexcept>
namespace {
struct ListData {int head,stride,count;};
struct ListWidget {int type;short x,y,w,h;int draw;ListData* list;short selected,scroll;};
struct ListEvent {unsigned type;int ot,hi,buttons;};
turismo::SimulationListResult result;
}
extern "C" {
extern int simulation_list_g_gtmenu_scroll_list_primary;
extern short simulation_list_g_gtmenu_scroll_list_input_mode;
void simulation_list_scroll_list_event_gtmenu(ListEvent*);
void simulation_list_draw_menu_page(int){}
int simulation_list_menu_play_sfx_gtmenu(int sound){result.sound=sound;return 0;}
int simulation_list_scroll_list_deactivate(){result.action=turismo::SimulationListAction::Leave;return 0;}
void simulation_list_car_list_select_item(int){result.action=turismo::SimulationListAction::Confirm;}
char* simulation_list_get_back_page(){static char back[]="back";return back;}
int simulation_list_on_menu_page_enter(char*){return 0;}
void simulation_list_load_menu_page(char*){result.action=turismo::SimulationListAction::Back;}
}
namespace turismo {
void SimulationList::reset(SimulationNavRect box,unsigned count,int selected){
    if(count>32767 || box.h<30 || box.w==0)throw std::invalid_argument("Invalid Simulation list dimensions/count");
    box_=box;count_=count;selected_=count?std::clamp(selected,0,int(count)-1):0;scroll_y_=box.y;active_=count!=0;ensure_visible();
}
bool SimulationList::activate(){active_=count_!=0;return active_;}
void SimulationList::ensure_visible(){
    int bottom=scroll_y_+int(selected_)*30+30;
    if(bottom>int(box_.y)+box_.h)scroll_y_-=bottom-(int(box_.y)+box_.h);
    else if(bottom-30<box_.y)scroll_y_+=box_.y-(bottom-30);
}
SimulationListResult SimulationList::input(unsigned buttons){
    if(!active_)return {};
    ListData data{0,0,int(count_)};ListWidget widget{3,short(box_.x),short(box_.y),short(box_.w),short(box_.h),0,&data,short(selected_),short(scroll_y_)};
    static_assert(sizeof(void*)==4,"Original list event adapter uses Win32 pointers");
    simulation_list_g_gtmenu_scroll_list_primary=int(reinterpret_cast<std::uintptr_t>(&widget));simulation_list_g_gtmenu_scroll_list_input_mode=2;
    result={};ListEvent event{0x18,0,0,int(buttons)};simulation_list_scroll_list_event_gtmenu(&event);
    simulation_list_g_gtmenu_scroll_list_primary=0;selected_=widget.selected;ensure_visible();
    if(result.action!=SimulationListAction::None)active_=false;return result;
}
}
