#pragma once
// Unlocked frame rate (PC extension): the game logic keeps its original fixed
// tick, and frames drawn between two ticks blend the previous and current
// tick's render state. Nothing here feeds back into the simulation.
#include "race_car_pose.hpp"
#include "course_renderer.hpp"
#include <cstdint>
namespace turismo {
// Q12 rotation matrices blended through quaternions (shortest arc). t is
// clamped to [0,1]; 0 and 1 return the inputs unchanged.
FixedMatrix interpolate_rotation(const FixedMatrix& from,const FixedMatrix& to,double t);
// Angle between two Q12 rotations in radians.
double rotation_difference(const FixedMatrix& a,const FixedMatrix& b);
LongVector interpolate_position(const LongVector& from,const LongVector& to,double t);
// Angles with 4096 units per turn, along the shorter way round.
int interpolate_angle(int from,int to,double t);
// Car body, shadow and wheel placement. Everything else comes from `to`.
RaceCarPose interpolate_pose(const RaceCarPose& from,const RaceCarPose& to,double t);
// Steering and wheel spin for the wheel meshes (a copy of `to` otherwise).
CarPhys interpolate_wheels(const CarPhys& from,const CarPhys& to,double t);
// Camera position/rotation/focal. Returns `to` unchanged for a cut: a large
// turn, a zoom jump, a mirror change, or a jump much larger than the
// followed car's own movement (replay camera switch, chase/in-car toggle).
CourseView interpolate_view(const CourseView& from,const CourseView& to,const LongVector& target_from,const LongVector& target_to,double t);
// Fixed-step clock for one screen loop. Each due tick runs the game logic;
// alpha() places the frame being drawn between the last two ticks.
class FixedTickClock {
public:
    explicit FixedTickClock(int rate_hz);
    // Number of logic ticks to run now (0 when the frame comes early). After
    // a long stall it runs at most a few and drops the rest, so the game
    // slows down instead of fast-forwarding.
    unsigned due();
    double alpha() const;
    std::uint64_t tick_ns() const{return tick_ns_;}
    // Sleeps until the next tick (locked) or for an optional frame cap.
    void wait_frame(int fps_limit);
    void reset();
private:
    std::uint64_t tick_ns_,next_tick_=0,last_frame_=0;
};
}
