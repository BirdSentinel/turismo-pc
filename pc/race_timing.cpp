#include "race_timing.hpp"
#include "driving_lines.hpp"
#include <algorithm>
#include <cassert>
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/course_data.h"
#include "../src/GTMAIN/track_node.h"
#include "../src/GTMAIN/race_ctrl.h"
#include "../src/GTMAIN/race_setup.h"
int g_gtmain_gap_sector_lap_prio[8]{},g_gtmain_gap_sector_write_cnt[8]{},g_gtmain_gap_sector_read_idx[8]{};
int g_gtmain_gap_sector_times[8][6]{},g_gtmain_gap_sector_car_ids[8][6]{};
unsigned char g_gtmain_lap_record_enable=1,g_gtmain_distance_checkpoint_enable=0,g_gtmain_active_event_kind=0;
int g_gtmain_race_clock_ticks=0,frame_rate_mode=0;
short distance_checkpoint_count=5,distance_checkpoints[5]{50,100,200,400,1000};
TrackNodes* g_gtmain_track_nodes_ptr=nullptr;
CourseData* g_gtmain_course_data_ptr=nullptr;
RaceCtrl g_gtmain_race_ctrl_state{};
RaceSetupBlock g_gtmain_race_setup_block{};
int car_update_lap_and_splits(CarPhys*,int,int);
void car_mark_finished(CarPhys*);
void car_set_notice(int,int,int);
}
namespace {
std::vector<turismo::LapResult>* active_laps=nullptr;
std::span<CarSlot> active_cars;
unsigned active_limit=0;
const turismo::DrivingLines* active_lines=nullptr;
const turismo::RaceLicenseTiming* active_license=nullptr;
std::array<unsigned,5>* active_distances=nullptr;
unsigned active_distance_goal=0;
}
extern "C" {
void record_lap(int car,int lap,int time,int delta){
    assert(active_laps && car>=0 && unsigned(car)<active_cars.size());
    if(unsigned(lap)>(active_limit?active_limit:100))return;
    active_laps->push_back({unsigned(car),unsigned(lap),time,delta});
    if(unsigned(lap)==active_limit){
        if(active_lines){turismo::DrivingLines::Scope scope(*active_lines);car_mark_finished(&active_cars[car].phys);}
        else active_cars[car].phys.finished=1;
        active_cars[car].finish_time=time;
    }
}
void record_distance_checkpoint(int player,int index,int time){
    assert(active_distances && index>=0 && index<5);
    if(player!=0)return;
    (*active_distances)[index]=unsigned(time);
    // Original distance_checkpoint_record: 400 m finishes at index 3,
    // 1000 m at index 4. The finish clock uses the interpolated checkpoint.
    if(unsigned(distance_checkpoints[index])==active_distance_goal){
        auto& car=active_cars[0];car.finish_time=time;
        active_laps->push_back({0,1,time,time});
        if(active_lines){turismo::DrivingLines::Scope scope(*active_lines);car_mark_finished(&car.phys);}
        else car.phys.finished=1;
    }
}
void race_ctrl_record_split_time(unsigned time){assert(active_license);active_license->split(time);}
void race_ctrl_record_lap_time(unsigned time){assert(active_license);active_license->lap(time);}
void race_ctrl_record_target_time(int lap,int time){assert(active_license);active_license->target(lap,time);}
}
namespace turismo {
RaceTiming::RaceTiming(int rate,unsigned limit,bool countdown,const DrivingLines* lines,RaceLicenseTiming license,unsigned distance_goal):rate_(rate),lap_limit_(limit),lines_(lines),license_(std::move(license)),distance_goal_(distance_goal){
    if((rate!=30 && rate!=60)||limit>100)throw std::invalid_argument("Invalid Arcade timing configuration");
    if(license_.mode>4 || (license_.mode && (!license_.split || !license_.lap || !license_.target || (license_.mode==4 && !license_.oval_distance))))throw std::invalid_argument("Incomplete license timing callbacks");
    if(distance_goal && ((distance_goal!=400 && distance_goal!=1000) || license_.mode || limit!=1))throw std::invalid_argument("Invalid distance trial timing");
    if(countdown){seconds_=9;frames_=9*rate;}
}
bool RaceTiming::begin_frame(){if(frames_){--frames_;seconds_=frames_/rate_;}return seconds_!=0;}
void RaceTiming::restore_countdown(unsigned frames){
    if(frames>unsigned(9*rate_))throw std::invalid_argument("Invalid remaining countdown");
    frames_=static_cast<int>(frames);seconds_=frames_/rate_;
}
void RaceTiming::update(const RaceCourseAssets& course,std::span<CarSlot> cars){
    std::vector<int> distances;
    for(auto& slot:cars){auto& car=slot.phys;
        distances.push_back(license_.mode==4?license_.oval_distance(car):course_distance(course,car.course_sector,{car.pos[0]*16,car.pos[2]*16,car.pos[1]*16}));
    }
    update_distances(course,cars,distances);
}
void RaceTiming::update_distances(const RaceCourseAssets& course,std::span<CarSlot> cars,std::span<const int> distances){
    if(cars.size()>6 || cars.size()!=distances.size() || course.lap_length<=0 || course.gap_point_count>7)
        throw std::invalid_argument("Invalid race timing state");
    if(active_laps)throw std::logic_error("Nested race timing update");
    if(license_.mode && cars.size()!=1)throw std::invalid_argument("License timing requires one car");
    if(distance_goal_ && cars.size()!=1)throw std::invalid_argument("Distance timing requires one car");
    const int lap_length=license_.mode==4?0x7c0000:course.lap_length;
    for(unsigned i=0;i<cars.size();++i)if(cars[i].phys.next_gap_point>7 || (distance_goal_ && cars[i].phys.next_checkpoint>5) || distances[i]<0 || distances[i]>lap_length)
        throw std::invalid_argument("Invalid race distance or split index");
    TrackNodes nodes{};nodes.length=course.lap_length;CourseData header{};
    header.gap_point_count=course.gap_point_count;std::copy(course.gap_points.begin(),course.gap_points.end(),header.gap_points);
    g_gtmain_track_nodes_ptr=&nodes;g_gtmain_course_data_ptr=&header;
    g_gtmain_race_clock_ticks=ticks_;frame_rate_mode=rate_==60?1:0;g_gtmain_race_setup_block.gap_record_enable=1;
    for(unsigned i=0;i<8;++i){auto& gap=gaps_[i];g_gtmain_gap_sector_lap_prio[i]=gap.lap_priority;
        g_gtmain_gap_sector_write_cnt[i]=gap.count;g_gtmain_gap_sector_read_idx[i]=gap.read;
        std::copy(gap.times.begin(),gap.times.end(),g_gtmain_gap_sector_times[i]);std::copy(gap.cars.begin(),gap.cars.end(),g_gtmain_gap_sector_car_ids[i]);
    }
    struct Scope {unsigned char event=g_gtmain_active_event_kind,distance=g_gtmain_distance_checkpoint_enable,lap=g_gtmain_lap_record_enable;unsigned short mode=g_gtmain_race_ctrl_state.mode;
        ~Scope(){active_laps=nullptr;active_cars={};active_lines=nullptr;active_license=nullptr;active_distances=nullptr;active_distance_goal=0;g_gtmain_track_nodes_ptr=nullptr;g_gtmain_course_data_ptr=nullptr;g_gtmain_active_event_kind=event;g_gtmain_race_ctrl_state.mode=mode;g_gtmain_distance_checkpoint_enable=distance;g_gtmain_lap_record_enable=lap;}} scope;
    g_gtmain_active_event_kind=license_.mode?4:distance_goal_?5:0;g_gtmain_race_ctrl_state.mode=license_.mode;
    g_gtmain_distance_checkpoint_enable=distance_goal_!=0;g_gtmain_lap_record_enable=distance_goal_?0:1;
    active_distances=distance_goal_?&distance_times_:nullptr;active_distance_goal=distance_goal_;
    active_license=license_.mode?&license_:nullptr;
    active_laps=&laps_;active_cars=cars;active_limit=license_.mode?0:lap_limit_;active_lines=lines_;
    for(unsigned i=0;i<cars.size();++i){auto& car=cars[i].phys;int previous=car.course_dist;car.course_dist=distances[i];
        if(!seconds_){int backwards=car_update_lap_and_splits(&car,previous,i);car.flags_3a=(car.flags_3a&~1)|backwards;
            // Original car_update_progress: hysteresis prevents a stationary
            // or slowly reversing car from flashing the wrong-way banner.
            if(backwards){
                auto squared=[](int speed){return std::uint32_t((std::int64_t(speed)*speed)>>12);};
                int speed_squared=static_cast<int>(squared(car.fwd_speed)+squared(car.side_speed));
                if(speed_squared>0x1ee0){if(!car.collision_flags)car_set_notice(reinterpret_cast<int>(&car),1,0);}
                else if(speed_squared<0xb1d)car_set_notice(reinterpret_cast<int>(&car),0,0);
            }else car_set_notice(reinterpret_cast<int>(&car),0,0);
        }
    }
    for(unsigned i=0;i<8;++i){auto& gap=gaps_[i];gap.lap_priority=g_gtmain_gap_sector_lap_prio[i];gap.count=g_gtmain_gap_sector_write_cnt[i];gap.read=gap.count;
        std::copy_n(g_gtmain_gap_sector_times[i],6,gap.times.begin());std::copy_n(g_gtmain_gap_sector_car_ids[i],6,gap.cars.begin());
    }
    if(!seconds_)ticks_+=rate_==60?50:100;
}
}
