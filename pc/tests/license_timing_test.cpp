#include "license_control.hpp"
#include "race_car_assets.hpp"
#include "race_car_setup.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};RaceCars models(argv[1],system);unsigned cases=0;
    for(auto exam:{std::pair{0u,0u},std::pair{0u,2u},std::pair{0u,7u},std::pair{1u,6u}})for(unsigned rate:{30u,60u}){
        auto d=license_definition(system,db,exam.first,exam.second);RaceCourseAssets course(argv[1],d.course_id);
        auto model=models.load(d.car_id,system.course_car_banks.at(d.course_id));CarSlot placed;place_race_car(placed,course,model.model,db.specification(d.car),0,0,0,rate,0);
        DrivingLines lines(course);lines.set_car_line(placed.phys,lines.pick(6));for(auto& wheel:placed.phys.w)wheel.surface=0;
        course.lap_length=100000;const int length=d.mode==4?0x7c0000:course.lap_length;
        course.gap_point_count=2;course.gap_points={length/4,length*3/4,length};
        auto car=placed;LicenseControl control(d,course,car.phys);car.phys.lap=1;car.phys.course_dist=0;car.phys.lap_start_time=0;
        RaceTiming timing(rate,d.laps,false,&lines,control.timing_hooks());
        auto step=[&](int distance){timing.begin_frame();timing.update_distances(course,std::span(&car,1),std::span(&distance,1));};
        for(unsigned f=0;f<rate;++f)step(0);
        check(timing.clock_ticks()==3000 && control.state().time==0x157529ff,"License clock before split");
        step(length/4-1000);auto ticks=timing.clock_ticks();step(length/4+1000);
        if(d.mode==2){check(control.state().time==(ticks+(rate==60?25:50))/3,"Interpolated split not delivered to license");
            check(control.update(car.phys,timing.clock_ticks(),rate)==1 && !car.phys.finished,"Split license finish must belong to license control");}
        else{
            unsigned laps=d.mode==4?5:1;
            for(unsigned lap=1;lap<=laps;++lap){if(lap>1){step(length/4-1000);step(length/4+1000);}
                step(length*3/4-1000);step(length*3/4+1000);step(length-1000);step(1000);
                check(car.phys.lap==lap+1 && !car.phys.finished,"Generic race finish interrupted license lap progression");
                if(d.mode==3 || (d.mode==4 && lap==5)){
                    check(control.state().time==unsigned(timing.laps().back().race_ms),"Lap/oval target time not delivered");
                    check(control.update(car.phys,timing.clock_ticks(),rate)==1,"License target not finished after timing crossing");
                }else if(d.mode==4){check(control.state().time==0x157529ff && control.update(car.phys,timing.clock_ticks(),rate)==0,"Oval license ended before five laps");}
            }
            if(d.mode==1)check(control.state().time==0x157529ff,"Stop test consumed a split or lap result");
        }
        auto saved=control.state().time;CarSlot regular{};regular.phys.lap=1;RaceTiming ordinary(rate,1,false);
        for(int distance:{1000,30000,80000,99000,1000})ordinary.update_distances(course,std::span(&regular,1),std::span(&distance,1));
        check(regular.phys.finished && control.state().time==saved,"License timing leaked into ordinary race");
        if(d.mode==4){auto oval_car=placed;LicenseControl oval(d,course,oval_car.phys);RaceTiming oval_timing(rate,5,false,nullptr,oval.timing_hooks());
            oval_timing.update(course,std::span(&oval_car,1));check(oval_car.phys.course_dist==oval.oval_distance(oval_car.phys),"Live timing bypassed oval distance callback");}
        ++cases;
    }
    bool rejected=false;try{RaceLicenseTiming incomplete;incomplete.mode=2;RaceTiming bad(30,1,false,nullptr,incomplete);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Incomplete license callbacks accepted");
    std::cout<<"PASS: "<<cases<<" original split/lap/oval timing flows at 30/60 Hz and ordinary race isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
