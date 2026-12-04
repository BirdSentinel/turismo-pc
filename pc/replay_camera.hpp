#pragma once
#include "course_camera_path.hpp"
#include "course_renderer.hpp"
namespace turismo {
class ReplayViewControls {
public:
    explicit ReplayViewControls(bool initial_hud=false):state_(initial_hud?1:0){}
    void update(std::uint16_t pressed){if(pressed&0xf000)state_=(state_+1)%3;}
    bool car_view()const{return state_==2;}
    bool show_hud()const{return state_!=0;}
private:
    unsigned state_=0; // original US: course/no HUD -> course/HUD -> car/HUD
};
unsigned cycle_replay_car(unsigned current,std::span<const signed char> ranks,std::uint16_t pressed);
FixedMatrix camera_direction_rotation(const LongVector&);
class ReplayCamera {
public:
    void update(const RaceCourseAssets&,const LongVector& position,const ShortVector& angles,int heading_delta,int lap,int distance,const CarModelLod&,unsigned car_sector);
    const CourseView& view() const{return view_;}
    bool in_car() const{return in_car_;}
    int event_type() const{return type_;}
private:
    CourseView view_;
    bool in_car_=false;
    int type_=-1;
    void preset(unsigned,const LongVector&,const ShortVector&,int heading_delta,int focal);
};
}
