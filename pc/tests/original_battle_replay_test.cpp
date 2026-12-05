#include "original_race_replay.hpp"
#include "replay_input.hpp"
#include <cstring>
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" void decode_car_controls(void*,PlayerPad*,int,InputStream*);
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void verify_controls(const Bytes& bytes){
    alignas(InputStream) std::array<unsigned char,0x2018> storage{};
    std::copy(bytes.begin(),bytes.end(),storage.begin());
    auto* original=reinterpret_cast<InputStream*>(storage.data());
    original->remaining=original->length;original->repeat=-1;original->ended=0;original->offset=0;
    original->flags=original->pad_flags=original->buttons=original->steer=original->pedals=0;
    ReplayInput playback(bytes);PlayerPad pad{},reference{};unsigned frames=0;
    while(playback.play(pad)){
        DrivingInput expected{};decode_car_controls(&expected,&reference,2,original);
        auto actual=decode_replay_pad(pad);
        check(std::memcmp(&actual,&expected,sizeof(actual))==0,"Original mode-2 controls differ from native replay decoding");++frames;
    }
    check(frames+1==playback.frames(),"Control comparison duration");
}
int main(int argc,char** argv){try{
    check(argc==2 || (argc==3 && (std::string(argv[2])=="full" || std::string(argv[2])=="physics")) ||
        (argc==5 && std::string(argv[2])=="physics"),"Need data [full|physics [handicap tires]]");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    OriginalReplayArchive archive(read_file(std::filesystem::path(argv[1])/"REPLAY.DAT"));const auto& source=*archive.find("Demo 3");
    // Demo 3 was recorded with the original default handicap (1), tires off.
    // These global options are outside the replay's copied session block.
    auto replay=resolve_original_battle_replay(system,db,source,argc==5?std::stoul(argv[3]):1,argc==5?std::stoul(argv[4]):0);
    for(const auto& input:replay.inputs)verify_controls(input);
    check(replay.inputs[0]==source.input && replay.inputs[1]==*source.second_input,"Original Battle input streams changed");
    for(unsigned handicap=0;handicap<3;++handicap)for(unsigned tires=0;tires<3;++tires){auto configured=resolve_original_battle_replay(system,db,source,handicap,tires);
        check(configured.handicap==handicap && configured.tire_damage==tires && configured.inputs==replay.inputs,"Current global Battle options not retained");}
    if(argc>=3 && std::string(argv[2])=="physics"){
        std::cout<<"Battle handicap "<<replay.handicap<<" tires "<<replay.tire_damage<<std::endl;
        check(replay.original_course,"Original Battle demos keep their recorded 2p_ course");
        BattleRace race(argv[1],replay.players,replay.laps,true,0,214,1,replay.handicap,replay.tire_damage,replay.original_course);
        std::array<ReplayInput,2> streams{ReplayInput(replay.inputs[0]),ReplayInput(replay.inputs[1])};
        std::array<PlayerPad,2> pads{};unsigned frame=0;
        while(streams[0].play(pads[0])){
            check(streams[1].play(pads[1]),"Second player stream ended early");race.step_recorded(pads);++frame;
            if(frame%300==0 || frame+1==streams[0].frames())for(unsigned i=0;i<2;++i){const auto& c=race.cars()[i];
                std::cout<<"frame "<<frame<<" player "<<i<<" lap "<<int(c.phys.lap)<<" distance "<<c.phys.course_dist
                    <<" speed "<<c.phys.fwd_speed<<" sector "<<c.phys.course_sector<<" finish "<<c.finish_time<<std::endl;
            }
        }
        check(race.cars()[0].phys.finished && race.cars()[0].finish_time==source.time_ms,"Original Battle physics did not reproduce primary finish");
        std::cout<<"PASS: complete original Battle physics and original mode-2 input decoding\n";return 0;
    }
    Platform platform;BattleOptions options;options.fast=true;options.replay=&replay;options.laps=replay.laps;
    options.max_frames=argc==3?ReplayInput(replay.inputs[0]).frames()+100:310;
    unsigned frames=0;std::array<unsigned,2> finishes{};
    options.observe=[&](unsigned,const BattleRace& race,const Image& image,bool paused){
        check(!paused && image.width==320 && image.height==240,"Original Battle presentation changed");
        for(unsigned i=0;i<2;++i){const auto& car=race.cars()[i];
            check(car.car_index==source.session.player_ids[i] && race.requests()[i].course_id==source.course,"Original Battle identity/course changed");
            if(car.phys.finished)finishes[i]=car.finish_time;
        }++frames;
    };
    options.completed=[](const std::array<CarSlot,2>&){throw std::runtime_error("Original Battle playback changed progression");};
    auto action=run_battle_race(platform,argv[1],replay.players,options);
    std::cout<<"Demo 3: frames "<<frames<<", stored time "<<source.time_ms<<", native finishes "<<finishes[0]<<' '<<finishes[1]<<std::endl;
    if(argc==3)check(action==RaceAction::Back && finishes[0]==source.time_ms,"Original Battle did not reproduce primary finish");
    else check(action==RaceAction::FrameLimit && frames==310,"Original Battle initial playback failed");
    check(platform.queued_audio_frames()==0,"Original Battle audio not cleared");
    auto invalid=source;invalid.second_input.reset();bool rejected=false;
    try{resolve_original_battle_replay(system,db,invalid,0,0);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Missing second recording accepted");
    std::cout<<"PASS: two original players/streams, physical specifications, global options and split-screen playback\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
