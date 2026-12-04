#include "battle_drawing.hpp"
#include "showroom.hpp"
#include "generated/native/gtos_machine_labels.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
extern "C" {
char *native_battle_draw_g_gtos_2p_maker_menu_p1{},*native_battle_draw_g_gtos_2p_maker_menu_p2{};
MenuList *native_battle_draw_g_gtos_2p_car_list_p1{},*native_battle_draw_g_gtos_2p_car_list_p2{};
char *native_battle_draw_g_gtos_handling_choice_p1{},*native_battle_draw_g_gtos_handling_choice_p2{};
char *native_battle_draw_g_gtos_gear_choice_p1{},*native_battle_draw_g_gtos_gear_choice_p2{};
char *native_battle_draw_g_gtos_car_sel_p1_stats{},*native_battle_draw_g_gtos_car_sel_p2_stats{};
char native_battle_draw_g_gtos_us_versus_player_labels[2][16]{};
signed char native_battle_draw_g_gtos_car_sel_color_idx[2]{};
short native_battle_draw_g_gtos_car_sel_rot_angle[2]{};
signed char native_battle_draw_g_gtos_car_sel_step_p1{},native_battle_draw_g_gtos_car_sel_step_p2{};
TextureSprite* native_battle_draw_g_gtos_arcade_maker_sprites_us{};
unsigned char native_battle_draw_g_gtos_us_selected_language{};
extern signed char native_battle_g_gtos_menu_cmd_maker_p1[2],native_battle_g_gtos_car_sel_step_p1[2];
extern char g_gtos_arcade_car_spec_table[400];
extern const char *k_gtos_str_ps_unit_jp,*k_gtos_jp_car_class_label;
extern char* g_gtos_us_car_stat_labels;
extern signed char g_gtos_ui_pulse_frame;
int native_battle_battle_2p_select_draw(int,int,int,int,int);
}
namespace {thread_local turismo::BattleDrawing* active=nullptr;}
extern "C" void native_battle_draw_player_car(int ot,int x,int y,int player,int color,int angle,int focal,int flags){
    active->preview(ot,x,y,player,color,angle,focal,flags);
}
namespace turismo {
BattleDrawing::BattleDrawing(MenuRenderer& drawing,ArcadeMenuAssets& menu,const std::filesystem::path& data,unsigned language)
    :drawing_(drawing),menu_(menu),assets_(data,language),cars_(data),language_(language){}
void BattleDrawing::bind(BattleSelection& selection){
    const unsigned maker_map[]={0,1,2,3,4,5,6,7,10,9};
    for(unsigned i=0;i<2;++i){auto& p=selection.player(i);
        for(unsigned j=0;j<10;++j)p.maker_items[j]={3,96,&menu_.logos[maker_map[j]]};
        if(language_==0)p.maker_items[1].flags=8;
        p.handling={const_cast<char*>(menu_.text(0x1c02)),{const_cast<char*>(menu_.text(0x1c1d)),const_cast<char*>(menu_.text(0x1c13))},0,0};
        p.gear={const_cast<char*>(menu_.text(0x1c26)),{const_cast<char*>(menu_.text(0x1c35)),const_cast<char*>(menu_.text(0x1c42))},0,0};
    }
}
void BattleDrawing::apply(BattleSelection& selection,const BattleSelectionStep& step){
    for(const auto& request:step.banners){auto& p=selection.player(request.player);
        if(request.initialize_stats || makers_[request.player]!=request.maker){auto stats=assets_.initial_stats(request.maker);std::copy(stats.begin(),stats.end(),p.stats.begin());}
        p.car_items.at(request.model).sprite=const_cast<TextureSprite*>(&assets_.load_banner(drawing_.renderer,request.maker,request.model,request.slot));
        if(makers_[request.player]!=request.maker || models_[request.player]!=request.model){
            previews_[request.player]=cars_.load(request.maker,request.model);makers_[request.player]=request.maker;models_[request.player]=request.model;
        }
    }
}
void BattleDrawing::preview(int ot,int x,int y,unsigned player,unsigned color,int angle,int focal,int flags){
    if(player>1 || !previews_[player])throw std::logic_error("Missing two-player car preview");
    auto& asset=*previews_[player];ShowroomOptions view;view.center_x=x;view.center_y=y;view.yaw=angle;view.focal=focal;
    view.reflection=(flags&1)!=0;view.floor=(flags&2)!=0;view.clear=false;
    drawing_.enqueue(ot+1,[this,&asset,color,view]{
        asset.texture.upload_color(drawing_.renderer,view.texture_page,view.clut,color);
        draw_showroom(drawing_.renderer,asset.model,view);
    });
}
void BattleDrawing::draw(BattleSelection& selection,unsigned frame){
    if(active)throw std::logic_error("Nested two-player drawing");active=this;
    struct Cleanup {~Cleanup(){active=nullptr;}} cleanup;
    auto& first=selection.player(0);auto& second=selection.player(1);
    native_battle_draw_g_gtos_2p_maker_menu_p1=reinterpret_cast<char*>(&first.makers);native_battle_draw_g_gtos_2p_maker_menu_p2=reinterpret_cast<char*>(&second.makers);
    native_battle_draw_g_gtos_2p_car_list_p1=&first.cars;native_battle_draw_g_gtos_2p_car_list_p2=&second.cars;
    native_battle_draw_g_gtos_handling_choice_p1=reinterpret_cast<char*>(&first.handling);native_battle_draw_g_gtos_handling_choice_p2=reinterpret_cast<char*>(&second.handling);
    native_battle_draw_g_gtos_gear_choice_p1=reinterpret_cast<char*>(&first.gear);native_battle_draw_g_gtos_gear_choice_p2=reinterpret_cast<char*>(&second.gear);
    native_battle_draw_g_gtos_car_sel_p1_stats=first.stats.data();native_battle_draw_g_gtos_car_sel_p2_stats=second.stats.data();
    native_battle_draw_g_gtos_car_sel_step_p1=static_cast<signed char>(first.step);native_battle_draw_g_gtos_car_sel_step_p2=static_cast<signed char>(second.step);
    for(unsigned i=0;i<2;++i){const auto& p=selection.player(i);native_battle_draw_g_gtos_car_sel_color_idx[i]=static_cast<signed char>(p.color);
        native_battle_draw_g_gtos_car_sel_rot_angle[i]=p.angle;native_battle_g_gtos_car_sel_step_p1[i]=static_cast<signed char>(p.step);
        native_battle_g_gtos_menu_cmd_maker_p1[i]=static_cast<signed char>(p.selection.maker);
        auto label=menu_.text(OFFSET_g_gtos_us_versus_player_labels+i*16);
        if(std::strlen(label)>15)throw std::runtime_error("Invalid two-player label");std::strcpy(native_battle_draw_g_gtos_us_versus_player_labels[i],label);
    }
    native_battle_draw_g_gtos_arcade_maker_sprites_us=menu_.logos.data()+1;native_battle_draw_g_gtos_us_selected_language=static_cast<unsigned char>(language_);
    std::copy(assets_.raw_specs().begin(),assets_.raw_specs().end(),g_gtos_arcade_car_spec_table);
    k_gtos_str_ps_unit_jp=menu_.text(OFFSET_k_gtos_str_ps_unit_jp);k_gtos_jp_car_class_label=menu_.text(OFFSET_k_gtos_jp_car_class_label);
    g_gtos_us_car_stat_labels=const_cast<char*>(menu_.text(OFFSET_g_gtos_us_car_stat_labels));g_gtos_ui_pulse_frame=frame%17;
    drawing_.render([&]{native_battle_battle_2p_select_draw(32,0,0,0,255);});
    for(unsigned i=0;i<2;++i)selection.player(i).angle=native_battle_draw_g_gtos_car_sel_rot_angle[i];
}
}
