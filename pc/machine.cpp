#include "machine.hpp"
#include "showroom.hpp"
#include "generated/native/gtos_machine_labels.h"
#include "../include/choice.h"
#include <algorithm>
#include <cstdio>
#include <stdexcept>
extern "C" {
extern unsigned char g_gtos_us_selected_language;
extern signed char g_gtos_menu_cmd_maker_p1;
char g_gtos_arcade_car_spec_table[400]{};
signed char g_gtos_menu_cmd_model_p1{},g_gtos_menu_cmd_model_p2{},g_gtos_menu_cmd_setting_p1{},g_gtos_menu_cmd_setting_p2{},g_gtos_menu_cmd_gear_p1{},g_gtos_menu_cmd_gear_p2{};
unsigned char g_gtos_menu_cmd_color_p1{};
signed char g_gtos_car_sel_color_idx[2]{},g_gtos_car_sel_color_count{},g_gtos_car_sel_img_slot{},g_gtos_car_sel_step_p1{};
short g_gtos_car_sel_rot_angle{};
char g_gtos_car_sel_p1_stats[16]{};
Choice g_gtos_handling_choice_p1{},g_gtos_gear_choice_p1{};
const char *k_gtos_str_ps_unit_jp{},*k_gtos_jp_car_class_label{};
char *g_gtos_us_car_stat_labels{},*g_gtos_us_change_color_label{};
}
namespace turismo {
namespace {thread_local MachineRuntime* active=nullptr;}
MachineRuntime::MachineRuntime(PrimitiveRenderer& r,MenuRenderer& d,ArcadeMenuAssets& menu,const std::filesystem::path& data)
    :renderer(r),drawing(d),assets(data,g_gtos_us_selected_language),cars(data) {
    if(active)throw std::logic_error("Nested machine runtime");
    std::copy(assets.raw_specs().begin(),assets.raw_specs().end(),g_gtos_arcade_car_spec_table);
    g_gtos_handling_choice_p1={const_cast<char*>(menu.text(0x1c02)),{const_cast<char*>(menu.text(0x1c1d)),const_cast<char*>(menu.text(0x1c13))},0,0};
    g_gtos_gear_choice_p1={const_cast<char*>(menu.text(0x1c26)),{const_cast<char*>(menu.text(0x1c35)),const_cast<char*>(menu.text(0x1c42))},0,0};
    restore_labels(menu);
    active=this;
}
void MachineRuntime::restore_labels(ArcadeMenuAssets& menu){
    k_gtos_str_ps_unit_jp=menu.text(OFFSET_k_gtos_str_ps_unit_jp);
    k_gtos_jp_car_class_label=menu.text(OFFSET_k_gtos_jp_car_class_label);
    g_gtos_us_car_stat_labels=const_cast<char*>(menu.text(OFFSET_g_gtos_us_car_stat_labels));
    g_gtos_us_change_color_label=const_cast<char*>(menu.text(OFFSET_g_gtos_us_change_color_label));
}
MachineRuntime::~MachineRuntime(){active=nullptr;}
void MachineRuntime::select(unsigned wanted_maker,unsigned wanted_model) {
    if(maker==wanted_maker && model==wanted_model)return;
    auto car=cars.load(wanted_maker,wanted_model);
    car.texture.upload(renderer,21,384,256);selected=std::move(car);maker=wanted_maker;model=wanted_model;
}
}
extern "C" {
// PC assets load synchronously; the original update loop may still call its
// CD scheduling hooks. No emulated CD/DMA state is required once select returns.
void carcade_cancel_all_loads(){}
void carcade_cancel_player_load(int){}
void carcade_queue_player_load(int){}
void carcade_poll_player_load(int){}
void carcade_upload_car_step(int maker,int model,int){turismo::active->select(maker,model);}
void carcade_select_car_slot(int model,int){turismo::active->select(g_gtos_menu_cmd_maker_p1,model);}
void arcade_cursor_anim_tick(){} // Synchronous loading never displays the waiting spinner.
int arcade_car_color_count(int maker,int model){auto* rt=turismo::active;rt->select(maker,model);return static_cast<int>(rt->selected->texture.palettes.size());}
void machine_init_maker_stats(unsigned char* destination,int maker){auto data=turismo::active->assets.initial_stats(maker);std::copy(data.begin(),data.end(),destination);}
void machine_load_image(int maker,int model,int slot){auto* rt=turismo::active;rt->assets.load_banner(rt->renderer,maker,model,slot);}
void machine_bind_banner_slot(void* items,char* stats,int model,int slot) {
    struct Item {int flags;const TextureSprite* sprite;int value;};
    auto* rt=turismo::active;
    static_cast<Item*>(items)[model].sprite=&rt->assets.load_banner(rt->renderer,g_gtos_menu_cmd_maker_p1,model,slot);
    stats[model*4]=0;
}
void format_power(char* text,int power,const char* suffix){std::snprintf(text,16,"%d%s",power*1000/1014,suffix);}
void draw_player_car(int ot,int x,int y,int,int color,int angle,int focal,int flags) {
    auto* rt=turismo::active;
    if(!rt->selected)throw std::logic_error("Missing selected native car");
    turismo::ShowroomOptions view;view.center_x=x;view.center_y=y;view.yaw=angle;view.focal=focal;
    view.clut=0x4018+(color<<8);view.reflection=(flags&1)!=0;view.floor=(flags&2)!=0;view.clear=false;
    rt->drawing.enqueue(ot+1,[rt,view]{turismo::draw_showroom(rt->renderer,rt->selected->model,view);});
}
}

