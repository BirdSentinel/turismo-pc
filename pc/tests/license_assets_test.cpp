#include "license_catalog.hpp"
#include "race_car_assets.hpp"
#include "race_car_setup.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};RaceCars models(argv[1],system);
    for(unsigned group=0;group<3;++group)for(unsigned test=0;test<8;++test){auto d=license_definition(system,db,group,test);
        std::cout<<group<<":"<<test<<" "<<system.course_codes[d.course_id]<<std::endl;
        RaceCourseAssets course(argv[1],d.course_id);auto model=models.load(d.car_id,system.course_car_banks.at(d.course_id));
        check(!course.blocks.empty() && !model.model.lods.empty() && course.lap_length>0,"License course/car geometry missing");
        if(d.mode==1)check(course.gap_points[0]<course.gap_points[1],"License stop zone has reversed limits");
        for(unsigned gear:{0u,1u}){CarSlot car;place_race_car(car,course,model.model,db.specification(d.car),0,gear,0,30,0);
            check(car.driver==1 && car.phys.state==0 && !car.phys.finished && car.phys.course_sector<course.blocks.size(),"License car placement failed");}
    }
    std::cout<<"PASS: all 24 license course/model combinations and 48 native AT/MT placements\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
