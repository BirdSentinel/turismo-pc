#include "race.hpp"
#include "championship.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" int g_gtmain_ai_handicap_global_scale;
extern "C" short native_ai_lap_limit;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=SDL_SCANCODE_X;event.key.down=down;check(SDL_PushEvent(&event),"Input injection");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};auto car=db.settings("tspnn",0);auto unchanged=car;
    std::filesystem::create_directories(argv[2]);unsigned frames=0;
    for(unsigned series:{0u,3u,21u}){
        ChampionshipRace event{series,0};auto request=resolve_championship_race(system,db,car,event);
        auto stage=championship_stage(championship_definition(system,series),0,ChampionshipPhase::Final);
        auto expected=select_championship_opponents(system,series,request.car_id,request.selection.color,12345);
        RaceOptions options;options.garage_settings=car;options.championship=event;options.fast=true;options.max_frames=340;options.opponent_seed=12345;
        std::array<std::array<int,3>,6> origins{};std::uint64_t audio=0;
        options.before_frame=[](unsigned f){if(f==1)key(true);};
        options.championship_completed=[](const ChampionshipRaceResult&){throw std::runtime_error("Incomplete championship awarded results");};
        options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){for(auto sample:pcm)audio+=std::abs(int(sample));};
        options.observe_cars=[&](unsigned frame,std::span<const CarSlot> cars){check(cars.size()==6 && g_gtmain_ai_handicap_global_scale==4096,"Wrong Simulation field/scale");
            check(native_ai_lap_limit==stage.laps,"AI received wrong championship lap limit");
            for(unsigned i=0;i<6;++i){check(cars[i].car_index==(i?expected[i-1].car_id:request.car_id),"Wrong championship model");
                if(frame==1)std::copy_n(cars[i].phys.pos,3,origins[i].begin());
                if(frame==340){std::int64_t distance=0;for(unsigned axis=0;axis<3;++axis)distance+=std::abs(std::int64_t(cars[i].phys.pos[axis])-origins[i][axis]);check(distance>1000,"Championship car did not drive");}}
        };
        options.observe=[&](unsigned frame,const CarSlot&,const Image& image){++frames;check(image.width==320 && image.height==240,"Championship native resolution");if(frame==340)platform.save_frame(std::filesystem::path(argv[2])/("championship-"+std::to_string(series)+".bmp"));};
        check(run_race(platform,argv[1],request,options)==RaceAction::FrameLimit && audio>0,"Championship loop/audio failed");key(false);platform.poll();
        check(car==unchanged && platform.queued_audio_frames()==0,"Championship altered garage or retained audio");
        auto wrong=request;wrong.course_id^=1;bool rejected=false;try{run_race(platform,argv[1],wrong,options);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Wrong championship course accepted");
    }
    std::cout<<"PASS: "<<frames<<" live championship frames, 18 moving garage/AI cars, original seeded models, Simulation scale, 320x240 rendering/audio and cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
