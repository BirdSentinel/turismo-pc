#include "championship_table.hpp"
#include <cstdarg>
#include <cstdio>
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/car_physics.h"
signed char native_champ_table_g_gtmain_champ_place_points[20]={9,6,4,3,2,1};
int native_champ_table_g_gtmain_champ_standings_head=0;
void native_champ_table_draw_championship_standings(int,int,int,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
}
namespace {thread_local turismo::MenuRenderer* drawing=nullptr;thread_local const turismo::SystemData* names=nullptr;}
extern "C" {
int native_champ_table_car_name_by_index(int id){return reinterpret_cast<int>(names->car_names.at(id).c_str());}
void native_champ_table_font_set_face(int face){bmp_font_select(face);}
void native_champ_table_font_set_tint(unsigned tint){bmp_font_set_color(tint);}
int native_champ_table_font_string_width(int face,const char* text){return drawing->font.width(face,text);}
int native_champ_table_font_print_string(int ot,int x,int y,const char* text){return bmp_font_draw_string(ot,x,y,text);}
void native_champ_table_crt_sprintf_gtos_alias(char* out,const char* format,...){va_list args;va_start(args,format);std::vsnprintf(out,64,format,args);va_end(args);}
}
namespace turismo {
ChampionshipTable::ChampionshipTable(const SystemData& system,std::array<unsigned,6> cars,std::array<std::uint16_t,6> points,std::array<unsigned,6> order)
    :system_(system),cars_(cars),order_(order),previous_(points),standings_(championship_standings(points,order)){
    for(auto car:cars)if(car>=system.car_names.size())throw std::invalid_argument("Invalid standings car");
}
void ChampionshipTable::draw(MenuRenderer& renderer,unsigned rows,bool totals)const{
    if(rows>6)throw std::invalid_argument("Invalid standings reveal count");
    if(drawing)throw std::logic_error("Nested championship table drawing");
    std::array<::CarSlot,6> slots{};
    for(unsigned i=0;i<6;++i){auto& car=slots[i];car.driver=i==0?1:0;car.car_index=cars_[i];car.champ_points=totals?standings_.points[i]:previous_[i];car.race_place=static_cast<unsigned short>(std::find(order_.begin(),order_.end(),i)-order_.begin());}
    // snapshot_race_standings keeps finish order for the points-addition page;
    // only the subsequent sort_championship_standings page uses total points.
    const auto& display_order=totals?standings_.order:order_;
    for(unsigned i=0;i<5;++i)slots[display_order[i]].next=&slots[display_order[i+1]];
    drawing=&renderer;names=&system_;native_champ_table_g_gtmain_champ_standings_head=reinterpret_cast<int>(&slots[display_order[0]]);
    struct Reset {~Reset(){drawing=nullptr;names=nullptr;native_champ_table_g_gtmain_champ_standings_head=0;}} reset;
    renderer.render([&]{font_set_code(0);native_champ_table_draw_championship_standings(32,64,rows,totals);});
}
}
