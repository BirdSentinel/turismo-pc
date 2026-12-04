#include "course.hpp"
#include "system_data.hpp"
#include "generated/native/gtos_machine_labels.h"
#include <algorithm>
#include <stdexcept>
extern "C" {
MenuList g_gtos_course_list_normal_west{},g_gtos_course_list_hifi_west{};
unsigned char g_gtos_course_movie_ids_normal_west[8]={0,1,2,3,4,5,6,7};
unsigned char g_gtos_course_movie_ids_hifi_west[4]={3,6,8,0};
TextureSprite g_gtos_arcade_course_sprs[8]{},g_gtos_arcade_bonus_course_sprs[3]{};
const char *g_gtos_course_title_ptrs_normal[8]{},*g_gtos_course_title_ptrs_hifi[3]{};
unsigned char g_gtos_course_select_theme_color{};
signed char g_gtos_menu_cmd_course{},native_course_command{};
char g_gtos_arcade_tt_records[8*180]{},g_gtos_arcade_hifi_records[3*180]{};
char *k_gtos_jp_record_total_label{},*g_gtos_us_no_records_label{};
}
namespace turismo {
namespace {thread_local CourseRuntime* active=nullptr;}
CourseRuntime::CourseRuntime(PrimitiveRenderer& renderer_,ArcadeMenuAssets& menu,const std::filesystem::path& data)
    :renderer(renderer_),assets(renderer_,menu,data),movie(renderer_,data) {
    if(active)throw std::logic_error("Nested course runtime");
    g_gtos_course_list_normal_west=assets.normal;g_gtos_course_list_hifi_west=assets.hifi;
    std::copy(assets.thumbnails.begin(),assets.thumbnails.end(),g_gtos_arcade_course_sprs);
    std::copy(assets.hifi_thumbnails.begin(),assets.hifi_thumbnails.end(),g_gtos_arcade_bonus_course_sprs);
    std::copy(assets.titles.begin(),assets.titles.end(),g_gtos_course_title_ptrs_normal);
    std::copy(assets.hifi_titles.begin(),assets.hifi_titles.end(),g_gtos_course_title_ptrs_hifi);
    k_gtos_jp_record_total_label=const_cast<char*>(menu.text(OFFSET_k_gtos_jp_record_total_label));
    g_gtos_us_no_records_label=const_cast<char*>(menu.text(OFFSET_g_gtos_us_no_records_label));
    car_names=SystemData(data).car_names;
    native_course_command=0;g_gtos_menu_cmd_course=0;
    active=this;
}
CourseRuntime::~CourseRuntime(){active=nullptr;}
}
extern "C" {
void course_load_preview_tim(int entry) {
    auto* rt=turismo::active;
    if(entry<36 || entry>46)throw std::out_of_range("Course preview entry");
    rt->assets.load_preview(rt->renderer,entry-(entry>=44?44:36),entry>=44);
}
void course_movie_init(){auto& rt=*turismo::active;rt.requested_movie=-1;rt.movie_paused=true;rt.movie.reset();}
void course_movie_select(int id){auto& rt=*turismo::active;rt.movie.select(id);rt.requested_movie=id;rt.movie_paused=false;}
void course_movie_pause(){auto& rt=*turismo::active;rt.movie_paused=true;rt.movie.pause();}
void course_movie_stop(){auto& rt=*turismo::active;rt.requested_movie=-1;rt.movie_paused=true;rt.movie.stop();}
void movie_tick_us(){turismo::active->movie.tick();}
int course_movie_shown_buf(){return turismo::active->movie.shown_buffer();}
const char* machine_name(unsigned car) {
    auto& names=turismo::active->car_names;
    if(car>=names.size())throw std::out_of_range("Record car identifier");
    return names[car].c_str();
}
}
