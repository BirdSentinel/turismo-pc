#include "frame_interpolation.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <array>
#include <cmath>
namespace turismo {
namespace {
using Quaternion=std::array<double,4>; // w,x,y,z
// Q12 matrix to a unit quaternion. The rows are re-orthonormalised first:
// fixed-point matrices are only approximately orthogonal.
Quaternion to_quaternion(const FixedMatrix& m){
    double r[9];for(unsigned i=0;i<9;++i)r[i]=m[i]/4096.0;
    const double trace=r[0]+r[4]+r[8];Quaternion q{};
    if(trace>0){double s=std::sqrt(trace+1.0)*2;q={0.25*s,(r[7]-r[5])/s,(r[2]-r[6])/s,(r[3]-r[1])/s};}
    else if(r[0]>r[4] && r[0]>r[8]){double s=std::sqrt(1.0+r[0]-r[4]-r[8])*2;q={(r[7]-r[5])/s,0.25*s,(r[1]+r[3])/s,(r[2]+r[6])/s};}
    else if(r[4]>r[8]){double s=std::sqrt(1.0+r[4]-r[0]-r[8])*2;q={(r[2]-r[6])/s,(r[1]+r[3])/s,0.25*s,(r[5]+r[7])/s};}
    else{double s=std::sqrt(1.0+r[8]-r[0]-r[4])*2;q={(r[3]-r[1])/s,(r[2]+r[6])/s,(r[5]+r[7])/s,0.25*s};}
    double length=std::sqrt(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3]);
    if(length<=0)return {1,0,0,0};
    for(auto& v:q)v/=length;return q;
}
std::int16_t q12(double v){return static_cast<std::int16_t>(std::clamp<long>(std::lround(v*4096.0),-32768,32767));}
FixedMatrix to_matrix(const Quaternion& q){
    const double w=q[0],x=q[1],y=q[2],z=q[3];
    return {q12(1-2*(y*y+z*z)),q12(2*(x*y-z*w)),q12(2*(x*z+y*w)),
            q12(2*(x*y+z*w)),q12(1-2*(x*x+z*z)),q12(2*(y*z-x*w)),
            q12(2*(x*z-y*w)),q12(2*(y*z+x*w)),q12(1-2*(x*x+y*y))};
}
double clamp_t(double t){return std::isfinite(t)?std::clamp(t,0.0,1.0):1.0;}
std::int32_t lerp_int(std::int32_t a,std::int32_t b,double t){
    // Difference with 32-bit wrap-around, as the renderer subtracts positions.
    const auto delta=static_cast<std::int32_t>(std::uint32_t(b)-std::uint32_t(a));
    return static_cast<std::int32_t>(std::uint32_t(a)+std::uint32_t(static_cast<std::int32_t>(std::llround(delta*t))));
}
double length(const LongVector& a,const LongVector& b){
    double sum=0;for(unsigned i=0;i<3;++i){double d=static_cast<std::int32_t>(std::uint32_t(b[i])-std::uint32_t(a[i]));sum+=d*d;}
    return std::sqrt(sum);
}
}
double rotation_difference(const FixedMatrix& a,const FixedMatrix& b){
    auto p=to_quaternion(a),q=to_quaternion(b);
    double dot=std::abs(p[0]*q[0]+p[1]*q[1]+p[2]*q[2]+p[3]*q[3]);
    return 2*std::acos(std::min(1.0,dot));
}
FixedMatrix interpolate_rotation(const FixedMatrix& from,const FixedMatrix& to,double t){
    t=clamp_t(t);
    if(t<=0 || from==to)return from;
    if(t>=1)return to;
    // Only proper rotations blend; a mirrored basis switches at the midpoint.
    auto determinant=[](const FixedMatrix& m){return double(m[0])*(double(m[4])*m[8]-double(m[5])*m[7])-double(m[1])*(double(m[3])*m[8]-double(m[5])*m[6])+double(m[2])*(double(m[3])*m[7]-double(m[4])*m[6]);};
    if(determinant(from)<=0 || determinant(to)<=0)return t<0.5?from:to;
    auto a=to_quaternion(from),b=to_quaternion(to);
    double dot=a[0]*b[0]+a[1]*b[1]+a[2]*b[2]+a[3]*b[3];
    if(dot<0){for(auto& v:b)v=-v;dot=-dot;}
    Quaternion q;
    if(dot>0.9995){for(unsigned i=0;i<4;++i)q[i]=a[i]+(b[i]-a[i])*t;}
    else{const double theta=std::acos(dot),s=std::sin(theta);
        const double wa=std::sin((1-t)*theta)/s,wb=std::sin(t*theta)/s;
        for(unsigned i=0;i<4;++i)q[i]=a[i]*wa+b[i]*wb;}
    double n=std::sqrt(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3]);for(auto& v:q)v/=n;
    return to_matrix(q);
}
LongVector interpolate_position(const LongVector& from,const LongVector& to,double t){
    t=clamp_t(t);if(t<=0)return from;if(t>=1)return to;
    LongVector out;for(unsigned i=0;i<3;++i)out[i]=lerp_int(from[i],to[i],t);return out;
}
int interpolate_angle(int from,int to,double t){
    t=clamp_t(t);if(t<=0)return from;if(t>=1)return to;
    int delta=((to-from)%4096+4096+2048)%4096-2048;
    return (from+static_cast<int>(std::lround(delta*t))+4096*8)%4096;
}
RaceCarPose interpolate_pose(const RaceCarPose& from,const RaceCarPose& to,double t){
    t=clamp_t(t);if(t>=1)return to;
    auto out=to;
    out.position=interpolate_position(from.position,to.position,t);
    out.ground_position=interpolate_position(from.ground_position,to.ground_position,t);
    out.rotation=interpolate_rotation(from.rotation,to.rotation,t);
    out.ground_rotation=interpolate_rotation(from.ground_rotation,to.ground_rotation,t);
    for(unsigned i=0;i<4;++i)out.wheels[i]=interpolate_position(from.wheels[i],to.wheels[i],t);
    return out;
}
CarPhys interpolate_wheels(const CarPhys& from,const CarPhys& to,double t){
    t=clamp_t(t);auto out=to;if(t>=1)return out;
    out.steer_angle=static_cast<short>(std::lround(from.steer_angle+(to.steer_angle-from.steer_angle)*t));
    for(unsigned i=0;i<4;++i)out.w[i].spin_angle=static_cast<short>(interpolate_angle(from.w[i].spin_angle&4095,to.w[i].spin_angle&4095,t));
    return out;
}
CourseView interpolate_view(const CourseView& from,const CourseView& to,const LongVector& target_from,const LongVector& target_to,double t){
    t=clamp_t(t);if(t>=1)return to;
    if(from.mirrored!=to.mirrored)return to;
    if(from.focal<=0 || to.focal<=0 || std::max(from.focal,to.focal)>std::min(from.focal,to.focal)*3/2)return to;
    // More than ~50 degrees in one tick: a view change, not a camera turn.
    if(rotation_difference(from.rotation,to.rotation)>0.87)return to;
    // A camera that follows its car moves about as far as the car; a fixed
    // course camera does not move. A jump of more than half its distance to
    // the car beyond the car's own movement is a cut to another camera.
    const double camera_move=length(from.position,to.position),car_move=length(target_from,target_to);
    const double reach=std::max(length(from.position,target_from),length(to.position,target_to));
    if(camera_move>car_move+reach*0.5+256)return to;
    auto out=to;
    out.position=interpolate_position(from.position,to.position,t);
    out.rotation=interpolate_rotation(from.rotation,to.rotation,t);
    out.focal=static_cast<int>(std::lround(from.focal+(to.focal-from.focal)*t));
    return out;
}
FixedTickClock::FixedTickClock(int rate_hz):tick_ns_(1000000000ull/std::uint64_t(std::max(rate_hz,1))){reset();}
void FixedTickClock::reset(){next_tick_=last_frame_=SDL_GetTicksNS();}
unsigned FixedTickClock::due(){
    const auto now=SDL_GetTicksNS();
    if(now<next_tick_)return 0;
    auto count=(now-next_tick_)/tick_ns_+1;
    // A stall (window drag, loading) keeps at most four ticks.
    constexpr std::uint64_t maximum=4;
    if(count>maximum){next_tick_=now-(maximum-1)*tick_ns_;count=maximum;}
    next_tick_+=count*tick_ns_;
    return unsigned(count);
}
double FixedTickClock::alpha() const{
    // The newest tick is shown at next_tick_-tick_ns_ + tick_ns_: frames
    // trail the logic by one tick, blending previous -> current.
    const auto now=SDL_GetTicksNS();
    const auto start=next_tick_-tick_ns_;
    if(now<=start)return 0.0;
    return std::clamp(double(now-start)/double(tick_ns_),0.0,1.0);
}
void FixedTickClock::wait_frame(int fps_limit){
    auto now=SDL_GetTicksNS();
    if(fps_limit>0){const std::uint64_t frame=1000000000ull/std::uint64_t(fps_limit);
        if(now<last_frame_+frame){SDL_DelayNS(last_frame_+frame-now);now=SDL_GetTicksNS();}
    }
    last_frame_=now;
}
}
