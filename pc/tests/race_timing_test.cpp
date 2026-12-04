#include "race_timing.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");RaceCourseAssets course(argv[1],0);
    course.lap_length=100000;course.gap_point_count=2;course.gap_points={25000,75000,100000};
    for(int rate:{30,60}){
        // Original progress-notice thresholds, speed signs, side slip,
        // collision suppression, countdown and timed-notice priority.
        for(int speed:{0,3413,3414,5690,5691,-5691})for(int side:{0,4050,-4050})
        for(unsigned initial:{0u,1u,11u})for(unsigned timer:{0u,15u})for(unsigned collision:{0u,1u}){
            CarSlot subject{};auto& c=subject.phys;c.lap=1;c.course_dist=50000;
            c.fwd_speed=speed;c.side_speed=side;c.f7ac=initial;c.timer_7ad=timer;c.collision_flags=collision;
            RaceTiming notice(rate,2,false);int distance=49900;
            notice.update_distances(course,std::span(&subject,1),std::span(&distance,1));
            auto magnitude=(std::int64_t(speed)*speed>>12)+(std::int64_t(side)*side>>12);
            unsigned expected=initial;
            if(!timer){if(magnitude>7904 && !collision)expected=1;else if(magnitude<2845)expected=0;}
            check(c.f7ac==expected && c.timer_7ad==timer && (c.flags_3a&1),"Wrong-way threshold or priority mismatch");
            distance=50000;notice.update_distances(course,std::span(&subject,1),std::span(&distance,1));
            check(c.f7ac==(timer?initial:0) && !(c.flags_3a&1),"Forward driving did not clear untimed notice");
        }
        {CarSlot held{};held.phys.course_dist=50000;held.phys.fwd_speed=10000;
            RaceTiming notice(rate,2,true);int distance=49900;
            notice.update_distances(course,std::span(&held,1),std::span(&distance,1));
            check(!held.phys.f7ac,"Countdown raised a wrong-way notice");}
        for(unsigned goal:{400u,1000u}){
            auto straight=course;straight.lap_length=2000<<16;straight.gap_point_count=0;
            RaceTiming sprint(rate,1,false,nullptr,{},goal);CarSlot runner{};runner.phys.lap=1;
            runner.phys.course_dist=49<<16;runner.phys.flags_3a=2;int blocked=51<<16;
            sprint.update_distances(straight,std::span(&runner,1),std::span(&blocked,1));
            check(runner.phys.next_checkpoint==0 && sprint.distance_times()[0]==0,"Behind-start-line crossing recorded a sprint split");runner.phys.flags_3a=0;
            constexpr unsigned checkpoints[]={50,100,200,400,1000};unsigned expected_finish=0;
            for(unsigned index=0;index<(goal==400?4u:5u);++index){
                runner.phys.course_dist=int(checkpoints[index]<<16)-65536;
                int ahead=int(checkpoints[index]<<16)+65536;
                auto expected=(sprint.clock_ticks()+(rate==60?25u:50u))/3;
                sprint.update_distances(straight,std::span(&runner,1),std::span(&ahead,1));
                check(sprint.distance_times()[index]==expected && runner.phys.next_checkpoint==index+1,"Distance subframe crossing or index incorrect");
                if(checkpoints[index]<goal)check(!runner.phys.finished && sprint.laps().empty(),"Sprint finished at an intermediate split");
                else expected_finish=expected;
            }
            check(runner.phys.finished && runner.finish_time==expected_finish && sprint.laps().size()==1 && sprint.laps()[0].race_ms==int(expected_finish),"Sprint did not finish at its exact distance");
            auto times=sprint.distance_times();auto finish=runner.finish_time;
            int reverse=runner.phys.course_dist-65536;sprint.update_distances(straight,std::span(&runner,1),std::span(&reverse,1));
            int forward=reverse+65536;sprint.update_distances(straight,std::span(&runner,1),std::span(&forward,1));
            check(sprint.distance_times()==times && runner.finish_time==finish && sprint.laps().size()==1,"Reverse/forward duplicated sprint result");
            RaceTiming ordinary(rate,1,false);CarSlot normal{};normal.phys.lap=1;normal.phys.course_dist=49<<16;int distance=51<<16;
            ordinary.update_distances(straight,std::span(&normal,1),std::span(&distance,1));check(normal.phys.next_checkpoint==0,"Distance timing leaked into normal race");
            RaceTiming held(rate,1,true,nullptr,{},goal);CarSlot waiting{};waiting.phys.course_dist=49<<16;held.update_distances(straight,std::span(&waiting,1),std::span(&distance,1));check(waiting.phys.next_checkpoint==0,"Countdown recorded a distance split");
            for(unsigned invalid:{1u,399u,401u,999u}){bool rejected=false;try{RaceTiming bad(rate,1,false,nullptr,{},invalid);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid sprint goal accepted");}
        }
        CarSlot car{};car.phys.lap=1;RaceTiming timing(rate,2,false);
        auto step=[&](int distance){timing.begin_frame();timing.update_distances(course,std::span(&car,1),std::span(&distance,1));};
        for(int i=0;i<rate;++i)step(0);
        check(timing.elapsed_ms()==1000,"US original clock tick conversion");
        step(20000);step(30000);
        check(car.phys.next_gap_point==1 && timing.gaps()[0].count==1,"First split crossed");
        step(70000);step(80000);step(99000);step(1000);
        check(car.phys.lap==2 && car.phys.next_gap_point==0 && timing.laps().size()==1,"Original lap crossing");
        auto result=timing.laps().back();int crossing_ms=(rate*100*(rate==60?1:2)/2 + 5*(rate==60?50:100)+(rate==60?25:50))/3;
        check(result.race_ms==crossing_ms && result.lap_ms==crossing_ms,"Subframe lap crossing time");
        // Back across the finish, then forward again: no extra completed lap.
        step(99000);check(car.phys.flags_3a&2,"Reverse finish crossing flag");
        step(1000);check(!(car.phys.flags_3a&2) && timing.laps().size()==1 && car.phys.lap==2,"Reverse/forward cannot award lap");
        step(30000);step(70000);step(80000);step(99000);step(1000);
        check(timing.laps().size()==2 && car.phys.finished && car.finish_time==timing.laps().back().race_ms,"Finish at two laps");
        auto finish=car.finish_time;step(30000);step(70000);step(99000);step(1000);
        check(timing.laps().size()==2 && car.finish_time==finish,"No laps recorded after finish");
        CarSlot practice_car{};practice_car.phys.lap=1;RaceTiming practice(rate,0,false);
        for(unsigned lap=0;lap<5;++lap)for(int distance:{1000,30000,80000,99000,1000}){
            practice.begin_frame();practice.update_distances(course,std::span(&practice_car,1),std::span(&distance,1));}
        check(practice.laps().size()==5 && practice_car.phys.lap==6 && !practice_car.phys.finished && practice_car.finish_time==0,"Unlimited practice must not finish or award a result");
        CarSlot grid{};grid.phys.course_dist=99000;RaceTiming start(rate,2,false);int dist=1000;
        start.update_distances(course,std::span(&grid,1),std::span(&dist,1));
        check(grid.phys.lap==1 && start.laps().empty(),"Initial grid crossing starts first lap");
        RaceTiming countdown(rate,2);CarSlot stationary{};dist=0;
        for(int i=0;i<rate*8;++i){check(countdown.begin_frame(),"Original US countdown ended early");countdown.update_distances(course,std::span(&stationary,1),std::span(&dist,1));}
        check(countdown.elapsed_ms()==0 && countdown.countdown_seconds()==1,"Countdown holds clock");
        check(!countdown.begin_frame(),"Original countdown floor boundary");
        countdown.update_distances(course,std::span(&stationary,1),std::span(&dist,1));
        check(countdown.elapsed_ms()==(rate==60?16:33),"Clock starts on countdown transition");
        RaceTiming resumed(rate,0);resumed.restore_countdown(countdown.countdown_frames());
        check(resumed.countdown_seconds()==0 && resumed.elapsed_ms()==0,"Practice resume preserves GO tail and resets clock");
        for(unsigned remaining:{0u,1u,unsigned(rate),unsigned(rate*9)}){
            resumed.restore_countdown(remaining);check(resumed.countdown_frames()==remaining && resumed.countdown_seconds()==remaining/rate,"Practice countdown restoration");}
        bool rejected=false;try{resumed.restore_countdown(9*rate+1);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid countdown accepted");
    }
    std::cout<<"PASS: original lap/split C, interpolated timing, reverse-line protection, initial lap, finish and US 30/60 Hz clock/countdown.\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
