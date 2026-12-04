#include "simulation_navigation.hpp"
#include <bit>
#include <stdexcept>
extern "C" {
int simulation_cursor_cur_x,simulation_cursor_cur_y,simulation_cursor_target_x,simulation_cursor_target_y;
int simulation_cursor_focused_idx,simulation_nav_rect_count;
extern int simulation_cursor_gliding;
turismo::SimulationNavRect* simulation_nav_rects;
int simulation_cursor_clz(unsigned value){return std::countl_zero(value);}
int simulation_cursor_navigate_dir_gtmenu(int);
int simulation_cursor_hit_test_rects(int,int);
int simulation_cursor_snap_nearest_rect(int,int);
void simulation_cursor_update_glide();
}
namespace turismo {
void SimulationNavigation::bind(){
    simulation_nav_rects=rectangles_.data();simulation_nav_rect_count=static_cast<int>(rectangles_.size());
    simulation_cursor_cur_x=x_;simulation_cursor_cur_y=y_;simulation_cursor_target_x=tx_;simulation_cursor_target_y=ty_;
    simulation_cursor_focused_idx=focused_;simulation_cursor_gliding=gliding_;
}
void SimulationNavigation::capture(){
    x_=simulation_cursor_cur_x;y_=simulation_cursor_cur_y;tx_=simulation_cursor_target_x;ty_=simulation_cursor_target_y;
    focused_=simulation_cursor_focused_idx;gliding_=simulation_cursor_gliding;
    simulation_nav_rects=nullptr;simulation_nav_rect_count=0;
}
void SimulationNavigation::set_rectangles(std::span<const SimulationNavRect> rects){
    rectangles_.assign(rects.begin(),rects.end());focused_=-1;gliding_=0;tx_=x_;ty_=y_;
}
void SimulationNavigation::set_areas(std::span<const SimulationArea> areas){
    std::vector<SimulationNavRect> rects;
    for(const auto& area:areas){auto c=area.coordinates;SimulationNavRect r;
        if(area.shape==1)r={std::uint16_t(c[0]),std::uint16_t(c[1]),std::uint16_t(c[2]-c[0]),std::uint16_t(c[3]-c[1])};
        else if(area.shape==2)r={std::uint16_t(c[2]-c[0]),std::uint16_t(c[3]-c[0]),std::uint16_t(2*c[0]),std::uint16_t(2*c[0])};
        else throw std::invalid_argument("Unsupported Simulation navigation shape");
        rects.push_back(r);
    }
    set_rectangles(rects);
}
int SimulationNavigation::nearest(int x,int y){bind();auto result=simulation_cursor_snap_nearest_rect(x,y);capture();return result;}
int SimulationNavigation::point(int x,int y){bind();auto result=simulation_cursor_hit_test_rects(x,y);capture();return result;}
int SimulationNavigation::navigate(unsigned direction){
    if(direction>9)throw std::invalid_argument("Invalid Simulation navigation direction");
    bind();auto result=simulation_cursor_navigate_dir_gtmenu(direction);capture();return result;
}
void SimulationNavigation::tick(){bind();simulation_cursor_update_glide();capture();}
bool SimulationNavigation::contains(const SimulationArea& area,int x,int y){
    auto c=area.coordinates;
    if(area.shape==1)return x>=std::uint16_t(c[0]) && y>=std::uint16_t(c[1]) && x<std::uint16_t(c[2]) && y<std::uint16_t(c[3]);
    if(area.shape==2){auto dx=std::int16_t(x-std::uint16_t(c[2])),dy=std::int16_t(y-std::uint16_t(c[3]));auto radius=std::uint16_t(c[0]);return std::int64_t(dx)*dx+std::int64_t(dy)*dy<=std::int64_t(radius)*radius;}
    return false;
}
}
