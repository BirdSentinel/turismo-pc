#pragma once
#include "course_renderer.hpp"
namespace turismo {
struct RearMirrorView {
    CourseView camera;
    static constexpr int x=105,y=14,width=110,height=32;
    // Z reflection reverses triangle winding, unlike a 180-degree camera turn.
    static constexpr bool flip_cull=true;
};
RearMirrorView rear_mirror_view(const CourseView& active_camera);
class CarOrbitCamera {
public:
    void update(const LongVector& position);
    const CourseView& view()const{return view_;}
private:
    std::uint16_t yaw_=0;
    CourseView view_;
};
class DriverCamera {
public:
    explicit DriverCamera(unsigned preset=0,unsigned focal=214,bool introduction=true);
    void update(const LongVector& position,const ShortVector& angles,int heading_delta,int countdown_frames,int countdown_seconds,unsigned rate,bool look_back,bool cycle);
    const CourseView& view() const{return view_;}
    unsigned selected() const{return selected_;}
    bool in_car() const{return in_car_;}
    bool forward_bumper() const{return in_car_ && !look_back_;}
    bool introduction() const{return intro_;}
private:
    unsigned preset_,selected_,focal_;
    bool intro_=true,in_car_=false,look_back_=false;
    CourseView view_;
};
}
