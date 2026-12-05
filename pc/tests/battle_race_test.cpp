#include "battle_race.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" {extern short native_ai_lap_limit;}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
bool mirror_frame(const Image& image,unsigned player){
    for(unsigned y=0;y<32;++y)for(unsigned x=0;x<110;++x)
        if(x<2 || x>=108 || y<2 || y>=30)
            if((image.pixels[(player*120+14+y)*320+105+x]&0xffffffu)!=0)return false;
    return true;
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");Platform platform;SystemData system(argv[1]);
    std::array<ArcadeRaceSelection,2> selections;for(auto& p:selections)p.mode=2;selections[1].maker=1;selections[1].model=1;
    for(unsigned course=0;course<8;++course){for(auto& p:selections)p.course=course;
        auto requests=resolve_battle_race(system,selections);auto base=system.course_codes[requests[0].menu_course_id];
        // PC: the full single-player course; the original "2p_" variant only
        // for the disc's recorded Battle demos (original_course).
        check(requests[0].course_code==base && requests[0].course_id==requests[1].course_id,"Two-player races use the single-player course");
        auto name="2p_"+base;bool exists=std::find(system.course_codes.begin(),system.course_codes.end(),name)!=system.course_codes.end();
        auto original=resolve_battle_race(system,selections,true);
        check(original[0].course_code==(exists?name:base) && original[0].course_id==original[1].course_id,"Original two-player course variant/fallback");
        BattleRace race(argv[1],selections);check(race.cars()[0].phys.idx==0 && race.cars()[1].phys.idx==1,"Independent physics slots");
        DrivingLines lines(race.course());
        for(unsigned i=0;i<2;++i)check(race.cars()[i].phys.f69f==(lines.size(4)?i+3:0),"Independent player pit stalls missing");
        check(race.cars()[0].car_index==requests[0].car_id && race.cars()[1].car_index==requests[1].car_id,"Selected battle car identifiers");
        check(race.poses()[0].position!=race.poses()[1].position,"Distinct starting grid positions");
        std::array<turismo::PadState,2> pads{};pads[0].buttons=Cross;auto initial=race.poses();
        for(unsigned f=0;f<20;++f)race.step(pads);
        check(race.poses()[0].position==initial[0].position && race.poses()[1].position==initial[1].position,"Countdown moved battle cars");
        std::cout<<requests[0].course_code<<" grid verified\n";
    }
    for(auto& p:selections)p.course=0;BattleRace race(argv[1],selections);auto initial=race.poses();
    std::array<turismo::PadState,2> pads{};pads[0].buttons=Cross;
    std::filesystem::create_directories(argv[2]);
    for(unsigned f=1;f<=420;++f){if(f==321){pads[0].buttons=Square;pads[1].buttons=Cross;}
        if(f==350)pads[1].buttons|=Right;if(f==380)pads[1].buttons&=~Right;
        if(f==360)pads[1].buttons|=R2;if(f==361)pads[1].buttons&=~R2;race.step(pads);
        if(f==361)check(race.camera(0).selected()==0 && race.camera(1).selected()==1,"Independent player camera cycling");
        if(f==310){check(std::abs(race.cars()[0].phys.fwd_speed)>0,"Player one throttle ignored");
            check(std::abs(race.cars()[1].phys.fwd_speed)<100,"Player one input drove player two");}
        if(f==1 || f==310 || f==420){auto image=race.render();check(image.width==320 && image.height==240,"Native split dimensions");
            if(f==310)check(mirror_frame(image,0) && mirror_frame(image,1),"Both forward bumper views need their own mirror");
            if(f==420)check(mirror_frame(image,0) && !mirror_frame(image,1),"Camera switch did not independently hide second mirror");
            check(!std::equal(image.pixels.begin(),image.pixels.begin()+320*120,image.pixels.begin()+320*120),"Identical player camera halves");
            platform.present(image);platform.save_frame(std::filesystem::path(argv[2])/("battle-race-"+std::to_string(f)+".bmp"));}
    }
    check(race.poses()[0].position!=initial[0].position && race.poses()[1].position!=initial[1].position,"Both players did not move");
    pads[0].buttons|=L2;race.step(pads);auto rear_look=race.render();
    check(!race.camera(0).forward_bumper() && !mirror_frame(rear_look,0),"Looking back retained forward mirror");
    platform.present(rear_look);platform.save_frame(std::filesystem::path(argv[2])/"battle-rear-look.bmp");
    std::array<std::vector<int>,3> chase,positions;
    for(unsigned option=0;option<3;++option){BattleRace configured(argv[1],selections,2,false,1,214,option);
        std::array<turismo::PadState,2> driving{};for(auto& pad:driving)pad.buttons=Cross;
        for(unsigned frame=0;frame<420;++frame){if(frame==300)for(auto& pad:driving)pad.buttons|=Right;configured.step(driving);
            for(const auto& car:configured.cars()){chase[option].push_back(car.phys.f28);for(auto p:car.phys.pos)positions[option].push_back(p);}
        }
    }
    check(chase[0]!=chase[1] && chase[1]==chase[2],"Battle ignored original Chase View mapping");
    check(positions[0]==positions[1] && positions[1]==positions[2],"Chase View altered driving physics");
    for(unsigned handicap=0;handicap<3;++handicap)for(unsigned tire=0;tire<3;++tire){
        BattleRace tuned(argv[1],selections,2,false,0,214,1,handicap,tire);
        const int cold=tire==1?-50000:tire==2?-30000:0;
        for(const auto& car:tuned.cars())for(const auto& wheel:car.phys.w)
            check(wheel.temperature==cold && wheel.grip==(tire?3687:4096),"Battle grid ignored tire option");
        std::array<turismo::PadState,2> driving{};driving[0].buttons=Cross;unsigned boosted=0,heated=0;
        for(unsigned frame=0;frame<600;++frame){tuned.step(driving);
            for(const auto& car:tuned.cars()){if(car.phys.mass>5120)++boosted;
                for(const auto& wheel:car.phys.w){if(wheel.temperature>cold)++heated;
                    if(!tire)check(wheel.temperature==0 && wheel.grip==4096,"Disabled tires changed grip");}}
        }
        check(bool(boosted)==bool(handicap),"Live Battle did not apply selected handicap");
        check(bool(heated)==bool(tire),"Live Battle did not apply selected tire heating");
    }
    auto invalid=selections;invalid[1].course=1;bool rejected=false;try{resolve_battle_race(system,invalid);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected,"Different battle courses accepted");
    BattleRace unlimited(argv[1],selections,0);unlimited.step({});auto unlimited_image=unlimited.render();
    check(unlimited_image.width==320 && !unlimited.finish().active(),"Original unlimited-lap battle mode");
    // Exercise the post-finish/pit autopilot branch with an unlimited event;
    // its original AI global must receive the configured limit, not two.
    auto& unlimited_cars=const_cast<std::array<CarSlot,2>&>(unlimited.cars());
    unlimited_cars[0].phys.drive_mode=1;unlimited.step({});
    check(native_ai_lap_limit==0,"Unlimited Battle retained a two-lap AI limit");
    BattleRace service(argv[1],selections,30,false,0,214,1,0,1);
    for(unsigned frame=0;frame<241;++frame)service.step({});
    auto& service_cars=const_cast<std::array<CarSlot,2>&>(service.cars());
    for(auto& slot:service_cars){slot.phys.drive_mode=3;slot.phys.timer_0c=31;
        for(auto& wheel:slot.phys.w)wheel.temperature=12345;}
    service.step({});
    for(const auto& slot:service.cars()){
        check(slot.phys.timer_0c==30,"Battle service timer did not advance");
        for(const auto& wheel:slot.phys.w)check(wheel.temperature==-50000,"Battle did not replace player tires during service");
    }
    auto serviced=service.render();
    check(serviced.pixels[74*320+17]==0xff0000ffu && serviced.pixels[206*320+17]==0xff0000ffu,"Battle service did not display cold tires in both viewports");
    platform.present(serviced);platform.save_frame(std::filesystem::path(argv[2])/"battle-service-tires.bmp");
    std::cout<<"PASS: eight original battle course grids, independent two-player physics/controls, shared timing and two 320x120 camera views\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
