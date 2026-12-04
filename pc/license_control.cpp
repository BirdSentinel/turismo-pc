#include "license_control.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
namespace {thread_local const turismo::RaceCourseAssets* active_course=nullptr;}
extern "C" {
RaceCtrl native_license_g_gtmain_race_ctrl_state{};
int native_license_g_gtmain_race_clock_ticks=0,native_license_frame_rate_mode=0;
int* native_license_g_gtmain_track_nodes_ptr=nullptr;
int native_license_g_gtmain_oval_frame_origin[3]{};
unsigned short native_license_g_gtmain_oval_frame_axis_x[4]{},native_license_g_gtmain_oval_frame_axis_y[4]{};
int native_license_race_ctrl_init(int,CarPhys*,int,int);
int native_license_race_ctrl_check_car(CarPhys*);
void native_license_race_ctrl_record_split_time(unsigned);
void native_license_race_ctrl_record_lap_time(unsigned);
void native_license_race_ctrl_record_target_time(int,int);
int native_license_oval_track_distance(const int*);
int native_license_course_distance(int sector,int* position){return turismo::course_distance(*active_course,sector,{position[0],position[1],position[2]});}
}
namespace turismo {
void LicenseControl::load() const{
    native_license_g_gtmain_race_ctrl_state=state_;
    std::copy(origin_.begin(),origin_.end(),native_license_g_gtmain_oval_frame_origin);
    std::copy(axis_x_.begin(),axis_x_.end(),native_license_g_gtmain_oval_frame_axis_x);
    std::copy(axis_y_.begin(),axis_y_.end(),native_license_g_gtmain_oval_frame_axis_y);
}
void LicenseControl::save(){state_=native_license_g_gtmain_race_ctrl_state;}
RaceLicenseTiming LicenseControl::timing_hooks(){return {state_.mode,
    [this](unsigned time){record_split(time);},[this](unsigned time){record_lap(time);},
    [this](unsigned lap,unsigned time){record_target(lap,time);},[this](const CarPhys& car){return oval_distance(car);}};}
LicenseControl::LicenseControl(const LicenseDefinition& test,const RaceCourseAssets& course,CarPhys& car):course_(course),lines_(course){
    if(test.mode<1 || test.mode>4)throw std::invalid_argument("Invalid license control mode");
    std::copy_n(car.pos,3,origin_.begin());std::copy_n(car.axis_x,3,axis_x_.begin());std::copy_n(car.axis_y,3,axis_y_.begin());
    // A-7 initializes a hidden second car (state 4) at opponent grid slot 1.
    // Its null model means car_grid_place applies no front-overhang offset.
    if(test.mode==4){origin_[0]=course.grid_positions[1][0]>>4;origin_[1]=course.grid_positions[1][2]>>4;}
    int target=0,limit=0;
    switch(test.mode){case 1:target=course.gap_points[0];limit=course.gap_points[1];break;case 3:target=test.laps;limit=150;break;case 4:target=5;break;}
    load();native_license_race_ctrl_init(test.mode,&car,target,limit);save();
}
int LicenseControl::update(CarPhys& car,unsigned ticks,unsigned rate){
    if((rate!=30 && rate!=60) || ticks>unsigned(std::numeric_limits<int>::max()) || car.edge_side>1 || car.course_sector>=course_.blocks.size())throw std::invalid_argument("Invalid license frame state");
    if(outcome_)return outcome_;
    load();native_license_g_gtmain_race_clock_ticks=ticks;native_license_frame_rate_mode=rate==60?1:0;
    int length=course_.lap_length;native_license_g_gtmain_track_nodes_ptr=&length;active_course=&course_;
    struct Cleanup {~Cleanup(){native_license_g_gtmain_track_nodes_ptr=nullptr;active_course=nullptr;}} cleanup;
    DrivingLines::Scope scope(lines_);outcome_=native_license_race_ctrl_check_car(&car);save();return outcome_;
}
void LicenseControl::record_split(unsigned time){load();native_license_race_ctrl_record_split_time(time);save();}
void LicenseControl::record_lap(unsigned time){load();native_license_race_ctrl_record_lap_time(time);save();}
void LicenseControl::record_target(unsigned lap,unsigned time){
    if(lap>unsigned(std::numeric_limits<int>::max()) || time>unsigned(std::numeric_limits<int>::max()))throw std::invalid_argument("Invalid license target time");
    load();native_license_race_ctrl_record_target_time(lap,time);save();
}
int LicenseControl::oval_distance(const CarPhys& car)const{
    if(state_.mode!=4)throw std::logic_error("Oval distance requires license mode 4");load();return native_license_oval_track_distance(car.pos);
}
}
