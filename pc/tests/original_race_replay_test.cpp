#include "original_race_replay.hpp"
#include "replay_input.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2 || argc==3,"Need data [full recording name]");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    OriginalReplayArchive archive(read_file(std::filesystem::path(argv[1])/"REPLAY.DAT"));Platform platform;
    unsigned played=0;
    for(auto name:{"Demo 1","Demo 2","Demo 4"}){
        const auto& original=*archive.find(name);auto setup=resolve_original_race_replay(system,db,original);
        if(argc==3 && std::string(argv[2])!=name)continue;
        for(unsigned i=0;i<5;++i){const auto& entry=setup.opponents[i];
            check((entry.car_id|(entry.color<<9))==original.session.opponents[i] && entry.grid_slot==i,"Recorded opponent field changed");}
        auto& replay=setup.replay;RaceOptions options;options.fast=true;options.replay=&replay;options.replay_opponents=setup.opponents;
        const auto input_frames=ReplayInput(replay.input).frames();
        options.max_frames=argc==3?input_frames+100:310;
        unsigned observed=0,finish_time=0;
        options.observe_cars=[&](unsigned frame,std::span<const CarSlot> cars){
            check(cars.size()==6 && cars[0].car_index==original.car_id,"Original player/field count changed");
            for(unsigned i=1;i<6;++i)check(cars[i].car_index==setup.opponents[i-1].car_id,"Runtime generated a different opponent");
            if(frame==1){check(cars[0].phys.rank==6,"Recorded player grid changed");for(unsigned i=1;i<6;++i)check(cars[i].phys.rank==i,"Recorded opponent grid changed");}
            if(cars[0].phys.finished)finish_time=cars[0].finish_time;
            if(argc==3 && (frame%300==0 || frame==input_frames-1)){
                const auto& car=cars[0].phys;
                std::cout<<"frame "<<frame<<" lap "<<car.lap<<" distance "<<car.course_dist<<" speed "<<car.fwd_speed<<" impact "<<car.impact<<" sector "<<car.course_sector<<" rank "<<int(car.rank)<<std::endl;
            }
            ++observed;
        };
        options.observe=[&](unsigned frame,const CarSlot&,const Image&){if(frame==310 || (argc==3 && frame==input_frames-1)){
            auto directory=std::filesystem::path(argv[1]).parent_path()/"pc/test-output/original-demo";
            std::filesystem::create_directories(directory);platform.save_frame(directory/(std::string(name)+"-"+std::to_string(frame)+".bmp"));
        }};
        options.arcade_completed=[](const ArcadeRaceResult&){throw std::runtime_error("Original replay wrote Arcade progress");};
        options.championship_completed=[](const ChampionshipRaceResult&){throw std::runtime_error("Original replay wrote championship progress");};
        // Only the callback appropriate to the selected event may be supplied.
        if(replay.championship)options.arcade_completed={};else options.championship_completed={};
        auto action=run_race(platform,argv[1],replay.request,options);++played;
        std::cout<<name<<": frames "<<observed<<", stored time "<<original.time_ms<<", native finish "<<finish_time<<std::endl;
        if(argc==3)check(action==RaceAction::Back && finish_time==original.time_ms,"Original demo did not reproduce its recorded finish");
        else check(action==RaceAction::FrameLimit && observed==310,"Original demo initial driving failed");
        check(platform.queued_audio_frames()==0,"Original replay left audio queued");
    }
    check(played>0,"Unknown original six-car recording");
    auto reject=[&](OriginalReplay source){bool failed=false;try{resolve_original_race_replay(system,db,source);}catch(const std::exception&){failed=true;}check(failed,"Malformed original session accepted");};
    auto source=*archive.find("Demo 1");source.session.car_spec_mode=3;reject(source);
    source=*archive.find("Demo 1");source.session.opponents[0]=511;reject(source);
    source=*archive.find("Demo 2");source.session.lap_limit=3;reject(source);
    reject(*archive.find("Demo 3"));
    std::cout<<"PASS: original six-car configuration, recorded fields, grid, native driving and progression isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
