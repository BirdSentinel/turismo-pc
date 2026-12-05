#include "race_finish.hpp"
#include "race_hud.hpp"
#include "championship_table.hpp"
#include "race_car_setup.hpp"
#include "race_car_assets.hpp"
#include "ai_controls.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc>=2,"Need data path");SystemData system(argv[1]);
    for(int rate:{30,60}){
        for(unsigned mode:{1u,2u}){CarSlot car{};car.finish_time=12000;
            RaceFinish finish(rate,false,false,mode);finish.start(std::span(&car,1));
            check(finish.phase()==(mode==1?6:7) && finish.timer()==3*rate,"Speed-test finish phase/delay");
            check(finish.music_revision()==0,"Speed test invented finish fanfare");
            for(int i=0;i<3*rate;++i){finish.update(std::span(&car,1),true);check(!finish.complete(),"Speed-test delay skipped or ended early");}
            finish.update(std::span(&car,1));check(finish.complete(),"Speed-test exit missing");}
        std::array<CarSlot,3> cars{};
        for(unsigned i=0;i<3;++i){cars[i].entry=short(i);cars[i].phys.rank=static_cast<signed char>(3-i);cars[i].finish_time=0xffffffffu;cars[i].car_index=system.car_index("tspnn");}
        cars[0].driver=1;cars[0].finish_time=120000;cars[1].finish_time=118000;
        RaceFinish finish(rate);finish.start(cars);
        check(finish.requested_music()==13 && !finish.music_loop() && finish.music_revision()==1,"Loser finish fanfare request");
        check(finish.phase()==7 && finish.timer()==8*rate,"US finish starts with eight seconds");
        check(finish.order()[0]==1 && finish.order()[1]==0 && finish.order()[2]==2 && cars[0].race_place==1,"Finish-time sorting and unfinished sentinel");
        for(int i=1;i<8*rate;++i){finish.update(cars,true);check(finish.phase()==7 && !finish.complete(),"Finish delay ended early");}
        finish.update(cars);check(finish.phase()==8 && finish.timer()==0 && finish.requested_music()==16,"Original result reveal transition");
        check(finish.music_loop() && finish.music_revision()==2,"Results track did not preserve original looping request");
        cars[2].finish_time=119000;finish.sort(cars);check(finish.order()[1]==2 && cars[0].race_place==2,"Late finisher order");
        for(int i=0;i<55;++i){finish.update(cars,true);check(!finish.complete(),"Reveal accepted confirmation too early");}
        finish.update(cars);check(finish.phase()==9,"Original 56-frame reveal");
        {   // arcade_draw phase 9: generated standings, banner and footer bar.
            PrimitiveRenderer renderer;MenuRenderer drawing(renderer,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));ChampionshipResultText text(argv[1]);
            const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
            const std::uint32_t backdrop[]={0x60404040,0,320|(240<<16)};renderer.submit(backdrop);
            draw_race_result_page(drawing,cars,finish.order(),system,text,finish.phase(),finish.timer());
            auto image=renderer.read_display(0,0,320,240);auto pixel=[&](int x,int y){return image.pixels.at(std::size_t(y)*image.width+x)&0xffffffu;};
            check(pixel(2,30)==0 && pixel(2,230)==0 && pixel(2,216)==0 && pixel(2,215)==pixel(2,100) && pixel(2,2)!=pixel(2,100) && pixel(2,2)!=0,"Result banner/footer bar layout");
            if(argc>2 && rate==30){Platform platform;platform.present(image);
                std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/"results.bmp");}
        }
        finish.update(cars,true);check(finish.complete(),"Confirm does not exit results");
        RaceFinish timeout(rate);timeout.start(cars);
        for(int i=0;i<8*rate+56+15*rate-1;++i)timeout.update(cars);
        check(!timeout.complete(),"Automatic result timeout early");timeout.update(cars);check(timeout.complete(),"Automatic result timeout");
        RaceFinish trial(rate,true);trial.start(cars);check(trial.phase()==6,"Time attack finish phase");
        for(int i=0;i<8*rate;++i)trial.update(cars);check(trial.complete(),"Time attack eight-second exit");
        RaceFinish battle(rate,false,true);battle.start(cars);check(battle.phase()==6 && battle.timer()==8*rate,"Battle original finish phase");
        for(int i=0;i<rate;++i)battle.update(cars);
        battle.start(cars);check(battle.timer()==8*rate,"Second battle finish did not restart original timer");
        check(battle.music_revision()==2 && !battle.music_loop(),"Repeated battle finish did not restart fanfare");
        for(int i=1;i<8*rate;++i){battle.update(cars,true);check(!battle.complete(),"Battle finish accepted confirm or ended early");}
        battle.update(cars);check(battle.complete(),"Battle eight-second automatic exit");
    }
    CarDatabase database(argv[1]);auto request=resolve_race(system,{});RaceCourseAssets course(argv[1],request.course_id);DrivingLines lines(course);
    RaceCars models(argv[1],system);auto model=models.load(request.car_id,system.course_car_banks[request.course_id]);
    CarSlot car{};place_race_car(car,course,model.model,load_race_car_specification(database,request).specification,0,0,0,30);
    check(car.finish_time==0xffffffffu && car.driver==1,"Unfinished player metadata");
    lines.set_car_line(car.phys,lines.pick(6));RaceTiming timing(30,2,false,&lines);
    car.phys.lap=2;car.phys.course_dist=course.lap_length-1000;int distance=1000;
    timing.update_distances(course,std::span(&car,1),std::span(&distance,1));
    check(car.phys.finished && car.phys.drive_mode==1 && car.phys.ai_pace_scale==2048,"Original finish autopilot and corner-speed reduction");
    apply_ai_input(car.phys,lines,0,0,10000,2);
    std::cout<<"PASS: US finish phases at 30/60 Hz, reveal/confirmation/timeout, finish-time ordering and native finish autopilot\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
