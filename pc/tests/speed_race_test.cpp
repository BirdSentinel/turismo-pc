#include "race.hpp"
#include "race_hud.hpp"
#include "replay_file.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
extern "C" unsigned calc_edc(const unsigned char*,unsigned);
std::vector<int> snapshot(const CarSlot& slot){const auto& c=slot.phys;std::vector<int> out;
    out.insert(out.end(),std::begin(c.pos),std::end(c.pos));out.insert(out.end(),std::begin(c.axis_x),std::end(c.axis_x));out.insert(out.end(),std::begin(c.axis_y),std::end(c.axis_y));
    out.insert(out.end(),{c.fwd_speed,c.speedometer,c.rpm,c.lap,c.course_sector,c.course_dist,c.finished,int(slot.finish_time),int(c.travel)});return out;}
void gas(bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=SDL_SCANCODE_X;event.key.down=down;check(SDL_PushEvent(&event),"Speed test input");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");std::filesystem::create_directories(argv[2]);for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};auto car=db.settings("tspnn",0);
    for(unsigned kind=0;kind<3;++kind){auto request=resolve_speed_test(system,db,car,kind);
        check(request.course_code==(kind==2?"maxspeed":"TC_lisence"),"Wrong original speed-test track");
        RaceOptions options;options.fast=true;options.max_frames=kind==2?350:2000;options.garage_settings=car;options.speed_test=kind;
        options.speed_test_best_time=16000;
        std::optional<SpeedTestResult> result;unsigned last=0,finished=0,maximum=0;
        std::optional<RaceReplay> saved;std::vector<std::vector<int>> frames;
        options.recorded=[&](RaceReplay value){check(!saved,"Duplicate speed recording");saved=std::move(value);};
        options.before_frame=[](unsigned){gas(true);};
        options.observe=[&](unsigned frame,const CarSlot& slot,const Image& image){last=frame;check(image.width==320 && image.height==240,"Speed-test resolution");
            frames.push_back(snapshot(slot));
            if(slot.phys.finished && !finished)finished=frame;
            if(frame==1 || (finished && frame==finished+1) || (kind==2 && frame==350))platform.save_frame(std::filesystem::path(argv[2])/("speed-"+std::to_string(kind)+"-"+std::to_string(frame)+".bmp"));
            if(!finished)maximum=std::max(maximum,unsigned(std::max<int>(0,slot.phys.speedometer)));};
        options.speed_test_completed=[&](const SpeedTestResult& value){check(!result,"Duplicate speed result");result=value;};
        auto action=run_race(platform,argv[1],request,options);gas(false);platform.poll();
        if(kind<2){check(action==RaceAction::Back && result && finished && last==finished+90,"Sprint finish or three-second hold failed");
            check(result->kind==kind && result->time_ms==result->checkpoints[kind?4:3] && result->time_ms>5000 && result->time_ms<60000 && result->max_speed==maximum,"Sprint timing/maximum-speed result mismatch");
            for(unsigned i=1;i<(kind?5u:4u);++i)check(result->checkpoints[i]>result->checkpoints[i-1],"Sprint split times unordered");
            std::cout<<"kind "<<kind<<" completed in "<<result->time_ms<<" ms at frame "<<finished<<std::endl;
        }else check(action==RaceAction::FrameLimit && !result && maximum>0,"Maximum-speed runtime failed or premature result");
        check(platform.queued_audio_frames()==0,"Speed-test audio retained");
        check(saved.has_value(),"Missing speed-test recording");
        auto path=std::filesystem::path(argv[2])/("speed-"+std::to_string(kind)+".gtr");write_replay_file(path,*saved,system);
        auto restored=read_replay_file(path,system);auto bytes=pack_replay_file(restored,system);
        check(bytes[8]==6 && restored.speed_test==kind && restored.speed_test_best_time==16000 && restored.garage_settings==car && restored.total_ms==(result?result->time_ms:0) && bytes==pack_replay_file(*saved,system),"Speed replay metadata round trip");
        for(unsigned size=0;size<bytes.size();++size){bool rejected=false;try{unpack_replay_file(std::span(bytes).first(size),system);}catch(const std::exception&){rejected=true;}check(rejected,"Truncated speed replay accepted");}
        for(unsigned at:{164u,168u}){auto corrupt=bytes;for(unsigned i=0;i<4;++i)corrupt[at+i]=255;
            auto crc=calc_edc(corrupt.data(),unsigned(corrupt.size())-4);for(unsigned i=0;i<4;++i)corrupt[corrupt.size()-4+i]=std::uint8_t(crc>>(i*8));bool rejected=false;
            try{unpack_replay_file(corrupt,system);}catch(const std::exception&){rejected=true;}check(rejected,"Invalid speed metadata accepted");}
        RaceOptions replay;replay.fast=true;replay.max_frames=last+10;replay.replay=&restored;unsigned played=0;
        replay.recorded=[](RaceReplay){throw std::runtime_error("Playback replaced recording");};
        replay.speed_test_completed=[](const SpeedTestResult&){throw std::runtime_error("Playback awarded speed record");};
        replay.garage_dirt_updated=[](unsigned){throw std::runtime_error("Playback committed dirt");};
        replay.observe=[&](unsigned,const CarSlot& slot,const Image&){check(played<frames.size() && snapshot(slot)==frames[played],"Speed replay physics diverged");++played;};
        check(run_race(platform,argv[1],restored.request,replay)==RaceAction::Back && played==frames.size(),"Speed replay end marker mismatch");
        replay.speed_test=kind;bool rejected=false;try{run_race(platform,argv[1],request,replay);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Speed replay event override accepted");
        std::cout<<"kind "<<kind<<" replay matched "<<played<<" frames"<<std::endl;
    }
    // Isolated maximum-speed finish layout, including absence of lap/record HUD.
    {PrimitiveRenderer renderer;RaceHud hud(renderer,argv[1]);RaceTiming timing(30,1,false);CarSlot slot{};slot.phys.finished=1;slot.finish_time=90000;
        hud.draw_speed_test(slot,timing,2,152,0,7);auto image=renderer.read_display(0,0,320,240);
        unsigned banner=0,peak=0;for(unsigned y=0;y<240;++y)for(unsigned x=0;x<320;++x)if(image.pixels[y*320+x]&0xffffff){
            if(y>=68 && y<100)++banner;if(x>=16 && y>=200)++peak;check(y>=68,"Maximum speed unexpectedly drew lap or best-record fields");}
        check(banner>100 && peak>100,"Missing max-speed goal/current peak");platform.present(image);platform.save_frame(std::filesystem::path(argv[2])/"max-speed-finish-layout.bmp");}
    std::cout<<"PASS: naturally driven 400/1000 m, original checkpoints, native 320x240 garage races, finish hold and max-speed track startup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
