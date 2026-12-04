#include "pit_entries.hpp"
#include "generated/native/pit_labels.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <stdexcept>
extern "C" {
#include "../include/menu_input.h"
#include "../src/GTMAIN/race_entry.h"
RaceEntry native_pit_details_g_gtmain_race_entries[6]{};
char native_pit_details_g_gtmain_car_specs[6*386]{};
unsigned short native_pit_details_g_gtmain_champ_points[6]{};
char native_pit_details_k_gtmain_podium_rank_color_table[4][4]={{2,2,3,3},{6,6,3,3},{0,4,0,4},{6,6,6,6}};
char native_pit_details_blink_phase[1]{};
int native_pit_details_g_gtmain_pit_menu_status=0,native_pit_details_g_gtmain_menu_runner_ptr=0;
unsigned char native_pit_details_g_gtmain_us_language_index=0;
char* native_pit_details_g_gtmain_loc_string_block=nullptr;
char* native_pit_details_k_gtmain_drivetrain_label_table[5]{};
int native_pit_details_tune_details_draw(int,int,int,int,int),native_pit_details_tune_details_input();
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
}
namespace {
thread_local turismo::PitEntriesStep* input_step=nullptr;
thread_local const turismo::SystemData* names=nullptr;
thread_local const std::array<turismo::PitEntry,6>* entries=nullptr;
thread_local turismo::MenuRenderer* drawing=nullptr;
}
extern "C" {
void native_pit_details_menu_bgm_poll(){}
void native_pit_details_menu_play_sfx_gtmain(int sound){input_step->sounds.push_back(sound);}
int native_pit_details_car_name_by_index(int id){return reinterpret_cast<int>(names->car_names.at(id).c_str());}
int native_pit_details_car_measure_dyno(void* spec,void*,void*){
    auto offset=static_cast<char*>(spec)-native_pit_details_g_gtmain_car_specs;
    return entries->at(offset/386).peak_power;
}
int native_pit_details_crt_sprintf_gtos_alias(char* out,const char* format,int value){return std::snprintf(out,32,format,value);}
int native_pit_details_crt_strlen(char* text){return static_cast<int>(std::strlen(text));}
void native_pit_details_draw_text_fixed_pitch(int ot,int x,int y,char* text,int pitch,int face){
    for(;*text;++text,x+=pitch){char glyph[]={*text,0};int width=drawing->font.width(face,glyph);
        bmp_font_draw_string(ot,x+((pitch-width)>>1),y,glyph);}
}
}
namespace turismo {
PitEntries::PitEntries(const std::filesystem::path& data,const SystemData& system,std::array<PitEntry,6> entries,bool final)
    :system_(system),entries_(std::move(entries)),final_(final),messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)),labels_(Archive(read_file(data/"PITMENU.DAT")).extract(24)){
    unsigned mask=0;for(auto& entry:entries_){auto slot=entry.entrant.grid_slot;
        if(slot>=6 || (mask&(1u<<slot)) || entry.entrant.car_id>=system.car_names.size() || entry.specification[138]>=5)
            throw std::invalid_argument("Invalid pit entry list");mask|=1u<<slot;}
}
PitEntriesStep PitEntries::update(std::uint16_t pressed){
    if(input_step)throw std::logic_error("Nested pit entry input");PitEntriesStep result;InputState input{};input.active=1;input.pressed=pressed;
    input_step=&result;native_pit_details_g_gtmain_menu_runner_ptr=reinterpret_cast<int>(&input);
    struct Reset {~Reset(){input_step=nullptr;native_pit_details_g_gtmain_menu_runner_ptr=0;}} reset;
    result.back=native_pit_details_tune_details_input()!=0;return result;
}
void PitEntries::draw(MenuRenderer& renderer,unsigned frame){
    if(drawing)throw std::logic_error("Nested pit entry drawing");drawing=&renderer;names=&system_;entries=&entries_;
    struct Reset {~Reset(){drawing=nullptr;names=nullptr;entries=nullptr;native_pit_details_g_gtmain_loc_string_block=nullptr;
        for(auto& text:native_pit_details_k_gtmain_drivetrain_label_table)text=nullptr;}} reset;
    native_pit_details_g_gtmain_loc_string_block=reinterpret_cast<char*>(messages_.data());
    constexpr unsigned offsets[]={0x34,0x3a,0x40,0x44,0x4b};
    for(unsigned i=0;i<5;++i)native_pit_details_k_gtmain_drivetrain_label_table[i]=
        reinterpret_cast<char*>(messages_.data()+pit_offset_g_gtmain_str_start_qualify_prompt+0x3b+offsets[i]);
    for(unsigned i=0;i<6;++i){auto& source=entries_[i];auto& dest=native_pit_details_g_gtmain_race_entries[i];
        dest.id=source.entrant.car_id;dest.grid_slot=source.entrant.grid_slot;
        std::memcpy(native_pit_details_g_gtmain_car_specs+i*386,source.specification.data(),386);
        native_pit_details_g_gtmain_champ_points[i]=source.points;}
    native_pit_details_blink_phase[0]=frame%17;native_pit_details_g_gtmain_pit_menu_status=final_;
    renderer.render([&]{font_set_code(0);bmp_font_select(3);bmp_font_set_color(0x808080);
        auto title=reinterpret_cast<const char*>(labels_.data()+(final_?0x12:0));
        bmp_font_draw_string(16,(320-renderer.font.width(3,title))/2,17,title);
        native_pit_details_tune_details_draw(32,0,0,0,255);});
}
}
