#pragma once
#include "simulation_resources.hpp"
namespace turismo {
struct SimulationNavRect {std::uint16_t x,y,w,h;};
// Original directional selection, nearest snapping and cursor glide. Callers
// supply enabled areas; dynamic widgets can supply their own rectangles.
class SimulationNavigation {
public:
    void set_rectangles(std::span<const SimulationNavRect>);
    void set_areas(std::span<const SimulationArea>);
    int nearest(int x,int y);
    int point(int x,int y);
    int navigate(unsigned direction); // Original numeric keypad directions 1..9.
    void tick();
    int x()const{return x_;} int y()const{return y_;}
    int target_x()const{return tx_;} int target_y()const{return ty_;}
    int focused()const{return focused_;}
    bool gliding()const{return gliding_!=0;}
    std::span<const SimulationNavRect> rectangles()const{return rectangles_;}
    static bool contains(const SimulationArea&,int x,int y);
private:
    std::vector<SimulationNavRect> rectangles_;
    int x_=0,y_=0,tx_=0,ty_=0,focused_=-1,gliding_=0;
    void bind();void capture();
};
}
