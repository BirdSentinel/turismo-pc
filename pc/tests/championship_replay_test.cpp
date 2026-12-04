#include "race.hpp"
#include "replay_file.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Replay input");}
std::vector<int> snapshot(std::span<const CarSlot> cars){std::vector<int> out;
    for(auto& slot:cars){auto& c=slot.phys;out.push_back(slot.car_index);out.insert(out.end(),std::begin(c.pos),std::end(c.pos));out.insert(out.end(),std::begin(c.axis_x),std::end(c.axis_x));out.insert(out.end(),std::begin(c.axis_y),std::end(c.axis_y));
        out.insert(out.end(),{c.fwd_speed,c.rpm,c.lap,c.course_sector,c.course_dist,c.finished,int(slot.finish_time),int(c.travel)});}return out;}
extern "C" unsigned calc_edc(const unsigned char*,unsigned);
int main(int argc,char** argv){try{
    check(argc==2,"Need data");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};auto car=db.settings("tspnn",0);car[91]=8;unsigned total=0;
    for(unsigned scenario=0;scenario<6;++scenario){
        ChampionshipRace event{scenario==2?21u:0u,scenario==1?1u:0u,scenario==0?ChampionshipPhase::Qualifying:ChampionshipPhase::Final,scenario==1?2u:5u};event.entrant_slots={0,5,3,1,4,2};
        bool practice=scenario>=3;PracticeTiming timing{scenario==3?270u:scenario==4?17u:0u};auto initial_countdown=timing.countdown_frames;
        if(practice)event.phase=ChampionshipPhase::Pit;
        auto request=resolve_championship_race(system,db,car,event);RaceOptions live;live.fast=true;live.max_frames=350;live.garage_settings=car;live.championship=event;live.opponent_seed=0x12345678;
        if(practice)live.practice_timing=&timing;
        std::optional<RaceReplay> saved;std::vector<std::vector<int>> frames;
        live.recorded=[&](RaceReplay value){check(!saved,"Duplicate recording");saved=std::move(value);};
        live.before_frame=[](unsigned f){key(SDL_SCANCODE_X,true);key(SDL_SCANCODE_RETURN,f==310 || f==320);};
        live.observe_cars=[&](unsigned f,std::span<const CarSlot> cars){check(cars.size()==(scenario && !practice?6:1),"Wrong replay field");if(f<310 || f>320)frames.push_back(snapshot(cars));};
        check(run_race(platform,argv[1],request,live)==RaceAction::FrameLimit && saved && saved->championship,"Missing championship recording");
        key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_RETURN,false);platform.poll();
        auto bytes=pack_replay_file(*saved,system);auto restored=unpack_replay_file(bytes,system);
        check(bytes[8]==(practice?7:5) && restored.garage_settings==car && restored.championship->entrant_slots==event.entrant_slots && restored.championship->player_grid==event.player_grid && restored.championship->phase==event.phase && pack_replay_file(restored,system)==bytes,"Championship replay metadata round trip");
        check(restored.practice_countdown==(practice?std::optional<unsigned>(initial_countdown):std::nullopt),"Practice starting countdown not preserved");
        if(practice){
            check(timing.countdown_frames==0,"Live practice countdown not retained");
            auto invalid=restored;invalid.practice_countdown=271;bool rejected=false;try{pack_replay_file(invalid,system);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid practice countdown accepted");
            invalid.practice_countdown.reset();rejected=false;try{pack_replay_file(invalid,system);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Missing practice countdown accepted");
        }
        for(unsigned size=0;size<bytes.size();++size){bool rejected=false;try{unpack_replay_file(std::span(bytes).first(size),system);}catch(const std::exception&){rejected=true;}check(rejected,"Truncated championship replay accepted");}
        for(unsigned at:{164u,168u,172u,176u,180u,184u,200u}){auto corrupt=bytes;for(unsigned i=0;i<4;++i)corrupt[at+i]=255;
            auto crc=calc_edc(corrupt.data(),unsigned(corrupt.size())-4);for(unsigned i=0;i<4;++i)corrupt[corrupt.size()-4+i]=std::uint8_t(crc>>(i*8));bool rejected=false;
            try{unpack_replay_file(corrupt,system);}catch(const std::exception&){rejected=true;}check(rejected,"Invalid championship replay metadata accepted");}
        RaceOptions replay;replay.fast=true;replay.max_frames=400;replay.replay=&restored;unsigned played=0;
        replay.recorded=[](RaceReplay){throw std::runtime_error("Playback replaced recording");};
        replay.championship_completed=[](const ChampionshipRaceResult&){throw std::runtime_error("Playback awarded championship");};
        replay.garage_dirt_updated=[](unsigned){throw std::runtime_error("Playback committed dirt");};
        replay.observe_cars=[&](unsigned,std::span<const CarSlot> cars){check(played<frames.size() && snapshot(cars)==frames[played],"Championship replay physics diverged");++played;};
        check(run_race(platform,argv[1],restored.request,replay)==RaceAction::Back && played==frames.size(),"Championship replay end marker mismatch");total+=played;
        replay.championship=event;bool rejected=false;try{run_race(platform,argv[1],request,replay);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Replay event override accepted");
    }
    std::cout<<"PASS: "<<total<<" exact championship replay frames, qualifying and six-car finals, reordered entrants/grid, garage dirt, pause omission and validated format 5\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
