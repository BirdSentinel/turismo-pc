#include "race.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Replay key");}
std::vector<int> snapshot(const CarSlot& slot){const auto& c=slot.phys;std::vector<int> out;
    out.insert(out.end(),std::begin(c.pos),std::end(c.pos));out.insert(out.end(),std::begin(c.axis_x),std::end(c.axis_x));out.insert(out.end(),std::begin(c.axis_y),std::end(c.axis_y));
    out.insert(out.end(),{c.fwd_speed,c.rpm,c.lap,c.course_sector,c.course_dist,c.finished,int(slot.finish_time)});return out;
}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};unsigned total=0;
    for(unsigned scenario=0;scenario<5;++scenario){
        unsigned group=scenario==3?1:0,test=scenario==1?2:scenario==2?7:scenario==3?6:0;
        auto request=resolve_license_race(system,db,group,test);RaceOptions live;live.fast=true;live.max_frames=350;live.license=LicenseRace{group,test};live.license_briefing=scenario==4;
        std::optional<RaceReplay> saved;std::vector<std::vector<int>> frames;
        live.recorded=[&](RaceReplay value){check(!saved,"Duplicate license recording");saved=std::move(value);};
        live.before_frame=[&](unsigned f){key(SDL_SCANCODE_RIGHT,scenario==4 && f==2);key(SDL_SCANCODE_X,scenario==4?f>=10:true);key(SDL_SCANCODE_RETURN,f==310 || f==320);};
        live.observe=[&](unsigned f,const CarSlot& car,const Image&){if((scenario!=4 || f>10) && (f<310 || f>320))frames.push_back(snapshot(car));};
        check(run_race(platform,argv[1],request,live)==RaceAction::FrameLimit && saved && saved->license,"License recording missing");
        check(saved->license->group==group && saved->license->test==test && saved->request.selection.gear==(scenario==4?1:0),"License metadata/briefing transmission lost");
        key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_RIGHT,false);key(SDL_SCANCODE_RETURN,false);platform.poll();
        RaceOptions replay;replay.fast=true;replay.max_frames=400;replay.replay=&*saved;unsigned played=0;
        replay.recorded=[](RaceReplay){throw std::runtime_error("Playback replaced recording");};
        replay.observe=[&](unsigned,const CarSlot& car,const Image&){check(played<frames.size() && snapshot(car)==frames[played],"License replay physics diverged");++played;};
        check(run_race(platform,argv[1],saved->request,replay)==RaceAction::Back && played==frames.size(),"License replay end marker mismatch");total+=played;
        replay.license=LicenseRace{group,test};bool rejected=false;try{run_race(platform,argv[1],saved->request,replay);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Replay exam override accepted");
        check(platform.queued_audio_frames()==0,"License replay audio retained");
    }
    std::cout<<"PASS: "<<total<<" exact license replay frames across four exam modes, pause omission and MT briefing metadata\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
