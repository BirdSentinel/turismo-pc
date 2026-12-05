#include "championship_table.hpp"
#include "formats.hpp"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/car_physics.h"
signed char native_champ_table_g_gtmain_champ_place_points[20]={9,6,4,3,2,1};
int native_champ_table_g_gtmain_champ_standings_head=0;
void native_champ_table_draw_championship_standings(int,int,int,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
void* add_rect_f4(int,const short*,unsigned);
// championship_result_draw unit state (generated champ_result_*.c).
short native_champ_result_g_gtmain_finish_phase_timer=0;
char* native_champ_result_g_gtmain_loc_string_block=nullptr;
short native_champ_result_g_gtmain_footer_choice_index=0,native_champ_result_g_gtmain_footer_choice_blink=0;
// Race caption table: 8-byte entries {short x, ..., const char* text}.
char native_champ_result_g_gtmain_race_caption_labels[16*8]{};
int native_champ_result_g_gtmain_race_caption_text_base[32]{};
extern short native_champ_finish_k_gtmain_footer_backdrop_rect[];
void native_champ_result_championship_result_draw(void*,int,int);
void native_champ_result_draw_caption(int,int,int,int);
void native_champ_result_draw_choice_box(unsigned*,unsigned,const char*,short*,int);
}
namespace {thread_local turismo::MenuRenderer* drawing=nullptr;thread_local const turismo::SystemData* names=nullptr;thread_local int mono_spacing=0;
// PC widescreen/portrait placement only: the PS1 head-inserts each group into
// the HUD ordering table, so the anchor job queued after a group runs first.
void anchor(int ot,turismo::ScreenAnchor h,turismo::VerticalAnchor v){
    auto* renderer=&drawing->renderer;drawing->enqueue(ot,[renderer,h,v]{renderer->set_anchor(h);renderer->set_vertical_anchor(v);});}
}
extern "C" {
int native_champ_table_car_name_by_index(int id){return reinterpret_cast<int>(names->car_names.at(id).c_str());}
void native_champ_table_font_set_face(int face){bmp_font_select(face);}
void native_champ_table_font_set_tint(unsigned tint){bmp_font_set_color(tint);}
int native_champ_table_font_string_width(int face,const char* text){return drawing->font.width(face,text);}
int native_champ_table_font_print_string(int ot,int x,int y,const char* text){return bmp_font_draw_string(ot,x,y,text);}
void native_champ_table_crt_sprintf_gtos_alias(char* out,const char* format,...){va_list args;va_start(args,format);std::vsnprintf(out,64,format,args);va_end(args);}
// race_standings_draw.c (generated): mono digits/times use font_set_spacing_us.
void native_champ_result_draw_race_standings(int,int,int);
void native_champ_result_font_set_spacing_us(int spacing){mono_spacing=spacing;}
int native_champ_result_font_draw_mono_string(int ot,int x,int y,const char* text){
    auto* rt=drawing;auto font=rt->selected_font,rgb=rt->rgb;auto spacing=mono_spacing;std::string copy(text);
    rt->enqueue(ot,[rt,font,rgb,spacing,x,y,copy=std::move(copy)]{rt->font.draw_mono(font,x,y,copy,rgb,spacing);});return 0;}
char* native_champ_result_crt_strcpy(char* out,char* text){return std::strcpy(out,text);}
void native_champ_result_race_standings_anchored(int ot,int y,int rows){
    native_champ_result_draw_race_standings(ot,y,rows);anchor(ot,turismo::ScreenAnchor::Center,turismo::VerticalAnchor::Middle);}
void native_champ_result_standings_anchored(int ot,int y,int rows,int totals){
    native_champ_table_draw_championship_standings(ot,y,rows,totals);anchor(ot,turismo::ScreenAnchor::Center,turismo::VerticalAnchor::Middle);}
void native_champ_result_banner_caption(int ot,int y,int color,int index){
    native_champ_result_draw_caption(ot,y,color,index);anchor(ot,turismo::ScreenAnchor::Center,turismo::VerticalAnchor::Top);}
int native_champ_result_banner_rect(int ot,int rect,unsigned color){
    add_rect_f4(ot,reinterpret_cast<const short*>(rect),color);anchor(ot,turismo::ScreenAnchor::Stretch,turismo::VerticalAnchor::Top);return 0;}
void native_champ_result_choice_box_anchored(unsigned* ot,unsigned fill,const char* label,short* box,int left){
    native_champ_result_draw_choice_box(ot,fill,label,box,left);anchor(reinterpret_cast<int>(ot),turismo::ScreenAnchor::Center,turismo::VerticalAnchor::Bottom);}
// choice_box_input.c draw_choice_footer_bar: k_gtmain_footer_backdrop_rect, black.
void native_champ_result_draw_choice_footer_bar(int ot){
    add_rect_f4(ot,native_champ_finish_k_gtmain_footer_backdrop_rect,0);anchor(ot,turismo::ScreenAnchor::Stretch,turismo::VerticalAnchor::Bottom);}
// arcade_draw unit state (generated champ_result_arcade_draw.c). The adapter
// only runs it for finish phases 8/9; its in-race HUD branch is RaceHud.
int native_arcade_result_g_gtmain_ot_cur_prio2_hud=0,native_arcade_result_g_gtmain_finish_phase_timer=0,native_arcade_result_g_gtmain_active_stage_phase=0;
short native_arcade_result_g_gtmain_finish_phase=0;
char* native_champ_result_g_gtmain_eu_hud_locale_text_bank=nullptr;
extern int native_champ_result_g_gtmain_race_order_list_head;
int native_arcade_result_arcade_draw(void);
static void arcade_hud_branch(){std::fputs("arcade_draw HUD branch reached outside finish phases 8/9\n",stderr);std::abort();}
void native_arcade_result_draw_lap_time_banner(){arcade_hud_branch();}
void native_arcade_result_draw_race_times(int){arcade_hud_branch();}
int native_arcade_result_draw_race_hud(int){arcade_hud_branch();return 0;}
void native_arcade_result_draw_championship_start_caption(int,int,int,int){arcade_hud_branch();}
}
namespace turismo {
namespace {const char* checked(const Bytes& bank,unsigned at){
    if(at>=bank.size() || std::find(bank.begin()+at,bank.end(),0)==bank.end())
        throw std::runtime_error("Invalid championship result label +"+std::to_string(at)+" (bank size "+std::to_string(bank.size())+")");
    return reinterpret_cast<const char*>(bank.data()+at);}}
ChampionshipResultText::ChampionshipResultText(const std::filesystem::path& data){
    Archive archive(read_file(data/"MESSAGES.DAT"));hud_=archive.extract(0);locale_=archive.extract(6);
    // US RAM: load_msg_dat puts bank 6 at g_gtmain_loc_string_block and the
    // HUD bank 0 at +0x14f0, so the US REPLAY/NEXT operands (+0x16ed/+0x1689)
    // are HUD-bank 0x1fd/0x199. Rebuild that contiguous layout.
    constexpr std::size_t hud_offset=0x14f0;
    if(locale_.size()>hud_offset)throw std::runtime_error("US locale bank overlaps the HUD bank");
    locale_.resize(hud_offset);locale_.insert(locale_.end(),hud_.begin(),hud_.end());
    checked(hud_,0x205);checked(hud_,0x20f);checked(locale_,0x16ed);checked(locale_,0x1689);
}
ChampionshipTable::ChampionshipTable(const SystemData& system,std::array<unsigned,6> cars,std::array<std::uint16_t,6> points,std::array<unsigned,6> order)
    :system_(system),cars_(cars),order_(order),previous_(points),standings_(championship_standings(points,order)){
    for(auto car:cars)if(car>=system.car_names.size())throw std::invalid_argument("Invalid standings car");
}
void ChampionshipTable::render(MenuRenderer& renderer,bool totals,const std::function<void()>& callback)const{
    if(drawing)throw std::logic_error("Nested championship table drawing");
    std::array<::CarSlot,6> slots{};
    for(unsigned i=0;i<6;++i){auto& car=slots[i];car.driver=i==0?1:0;car.car_index=cars_[i];car.champ_points=totals?standings_.points[i]:previous_[i];car.race_place=static_cast<unsigned short>(std::find(order_.begin(),order_.end(),i)-order_.begin());}
    // snapshot_race_standings keeps finish order for the points-addition page;
    // only the subsequent sort_championship_standings page uses total points.
    const auto& display_order=totals?standings_.order:order_;
    for(unsigned i=0;i<5;++i)slots[display_order[i]].next=&slots[display_order[i+1]];
    drawing=&renderer;names=&system_;native_champ_table_g_gtmain_champ_standings_head=reinterpret_cast<int>(&slots[display_order[0]]);
    struct Reset {~Reset(){drawing=nullptr;names=nullptr;native_champ_table_g_gtmain_champ_standings_head=0;native_champ_result_g_gtmain_loc_string_block=nullptr;}} reset;
    renderer.render([&]{font_set_code(0);callback();});
}
void ChampionshipTable::draw(MenuRenderer& renderer,unsigned rows,bool totals)const{
    if(rows>6)throw std::invalid_argument("Invalid standings reveal count");
    render(renderer,totals,[&]{native_champ_table_draw_championship_standings(32,64,rows,totals);});
}
void ChampionshipTable::draw_result(MenuRenderer& renderer,const ChampionshipFinishSequence& sequence,ChampionshipResultText& text)const{
    // championship_draw: phase 11 -> page 1, 12 -> page 2, 13 -> page 2 + prompt.
    const auto phase=sequence.phase();
    if(phase<11 || phase>13)throw std::logic_error("Championship result page outside phases 11..13");
    const bool totals=phase!=11;
    render(renderer,totals,[&]{
        native_champ_result_g_gtmain_finish_phase_timer=static_cast<short>(sequence.timer());
        native_champ_result_g_gtmain_footer_choice_index=static_cast<short>(sequence.selection());
        native_champ_result_g_gtmain_footer_choice_blink=static_cast<short>(sequence.blink());
        native_champ_result_g_gtmain_loc_string_block=text.locale();
        // center_race_labels: caption 15 centred with face 3.
        *reinterpret_cast<short*>(native_champ_result_g_gtmain_race_caption_labels+15*8)=static_cast<short>((320-renderer.font.width(3,text.banner()))/2);
        native_champ_result_g_gtmain_race_caption_text_base[15*2]=reinterpret_cast<int>(text.banner());
        native_champ_result_championship_result_draw(reinterpret_cast<void*>(std::intptr_t(32)),totals?2:1,phase==13);
    });
}
}
namespace turismo {
void draw_race_result_page(MenuRenderer& renderer,std::span<const ::CarSlot> cars,std::span<const unsigned> order,const SystemData& system,ChampionshipResultText& text,int phase,int timer){
    // arcade_draw finish phases 8/9: draw_race_standings (y 0x44, one row per
    // eight frames), draw_result_banner (caption 15, shade 0x70) and the black
    // draw_choice_footer_bar backdrop.
    if(phase!=8 && phase!=9)throw std::logic_error("Race result page outside finish phases 8/9");
    if(order.empty() || order.size()>6 || order.size()>cars.size())throw std::invalid_argument("Invalid race result order");
    if(drawing)throw std::logic_error("Nested race result drawing");
    // The original walks the live race_next list; a private copy keeps the
    // draw free of game-state writes (unlocked-frame-rate redraws).
    std::array<::CarSlot,6> slots{};
    for(std::size_t i=0;i<order.size();++i){
        if(order[i]>=cars.size())throw std::invalid_argument("Invalid race result car");
        const auto& car=cars[order[i]];auto& slot=slots[i];
        if(car.car_index<0 || std::size_t(car.car_index)>=system.car_names.size())throw std::invalid_argument("Invalid race result car name");
        slot.driver=car.driver;slot.car_index=car.car_index;slot.finish_time=car.finish_time;
        slot.race_next=i+1<order.size()?&slots[i+1]:nullptr;
    }
    drawing=&renderer;names=&system;
    struct Reset {~Reset(){drawing=nullptr;names=nullptr;native_champ_result_g_gtmain_race_order_list_head=0;native_champ_result_g_gtmain_eu_hud_locale_text_bank=nullptr;}} reset;
    renderer.render([&]{font_set_code(0);
        native_champ_result_g_gtmain_race_order_list_head=reinterpret_cast<int>(&slots[0]);
        native_champ_result_g_gtmain_eu_hud_locale_text_bank=text.hud();
        // center_race_labels: caption 15 centred with face 3.
        *reinterpret_cast<short*>(native_champ_result_g_gtmain_race_caption_labels+15*8)=static_cast<short>((320-renderer.font.width(3,text.banner()))/2);
        native_champ_result_g_gtmain_race_caption_text_base[15*2]=reinterpret_cast<int>(text.banner());
        native_arcade_result_g_gtmain_ot_cur_prio2_hud=32;
        native_arcade_result_g_gtmain_finish_phase=static_cast<short>(phase);
        native_arcade_result_g_gtmain_finish_phase_timer=timer;
        native_arcade_result_arcade_draw();
    });
}
}
