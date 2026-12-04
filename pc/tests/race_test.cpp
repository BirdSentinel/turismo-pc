#include "race.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard injection failed");}
int main(int argc,char** argv){try{
    check(argc>=2,"Need data path");
    // Keep this scripted keyboard run independent of connected physical pads.
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    SystemData system(argv[1]);auto request=resolve_race(system,{});Platform platform;
    RaceOptions options;options.fast=true;options.max_frames=400;options.opponent_seed=0x12345678;
    Bytes music_state(0x6ce0,0);
    for(unsigned base:{0x6cc0u,0x6cd0u}){music_state[base+1]=10;for(unsigned i=0;i<10;++i)music_state[base+2+i]=static_cast<std::uint8_t>(i);}
    options.music_state=music_state;
    RaceMusic music_reference(argv[1]);music_reference.request(10,false);unsigned music_frames=0;
    options.observe_music=[&](unsigned frame,std::span<const std::int16_t> pcm){
        if(frame==241)music_reference.request(1,true);
        auto expected=frame>=370 && frame<380?std::vector<std::int16_t>(2940):music_reference.render(1470);
        check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Race countdown/loop/pause music timeline mismatch");
        check(music_state[0x6cc0]==1 && music_state[0x6cd0]==0,"Race consumed wrong shuffle or selected repeatedly");
        ++music_frames;
    };
    options.arcade_completed=[](const ArcadeRaceResult&){throw std::runtime_error("Incomplete race published a result");};
    std::array<int,3> origin{},paused{};std::vector<std::uint32_t> first;
    std::array<std::array<int,3>,6> origins{},pause_positions{};
    unsigned audio_frames=0,pause_tail_frames=0;std::uint64_t audio_energy=0;
    MenuAudio pause_reference(InstrumentSoundBank(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(0)),0x1999);
    options.observe_camera=[&](unsigned frame,const CourseView& view,unsigned selected,bool in_car){
        check(view.focal==214 && view.center_y==104,"Race original camera projection missing");
        if(frame==320)check(selected==1 && !in_car,"SDL camera switch to near chase failed");
        if(frame==340)check(selected==2 && !in_car,"SDL camera switch to far chase failed");
        if(frame==360)check(selected==0 && in_car,"SDL camera switch to bumper failed");
    };
    options.observe_audio=[&](unsigned frame,std::span<const std::int16_t> pcm){
        check(pcm.size()==2940,"30 Hz audio frame size");
        if(frame>=370 && frame<380){if(frame==370)pause_reference.play(2);auto expected=pause_reference.race_frame(30);
            // stop_car_sounds releases voices; their tails and shared reverb
            // survive the pause instead of being replaced by menu-only PCM.
            if(!std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()))++pause_tail_frames;}
        ++audio_frames;for(auto value:pcm)audio_energy+=std::abs(int(value));
    };
    options.observe_cars=[&](unsigned frame,std::span<const CarSlot> cars){
        check(cars.size()==6,"Arcade single race requires six cars");
        for(unsigned i=0;i<cars.size();++i){auto& car=cars[i].phys;
            if(i)check(car.state==2 && car.idx==i,"Original AI slot mode/index");
            if(frame==1)std::copy_n(car.pos,3,origins[i].begin());
            if(frame==240)check(std::equal(origins[i].begin(),origins[i].end(),car.pos),"Countdown moves opponent");
            if(frame==370)std::copy_n(car.pos,3,pause_positions[i].begin());
            if(frame>370 && frame<380)check(std::equal(pause_positions[i].begin(),pause_positions[i].end(),car.pos),"Pause moves opponent");
            if(frame==400)check(std::abs(std::int64_t(car.pos[0])-origins[i][0])+std::abs(std::int64_t(car.pos[1])-origins[i][1])>10000,"Race entrant failed to drive");
        }
    };
    options.before_frame=[](unsigned frame){
        if(frame==1)key(SDL_SCANCODE_X,true);
        if(frame==320 || frame==340 || frame==360)key(SDL_SCANCODE_3,true);
        if(frame==321 || frame==341 || frame==361)key(SDL_SCANCODE_3,false);
        if(frame==390)key(SDL_SCANCODE_1,true);
        if(frame==391)key(SDL_SCANCODE_1,false);
        if(frame==370 || frame==380)key(SDL_SCANCODE_RETURN,true);
        if(frame==371 || frame==381)key(SDL_SCANCODE_RETURN,false);
    };
    options.observe=[&](unsigned frame,const CarSlot& slot,const Image& image){
        auto& car=slot.phys;check(image.width==320 && image.height==240,"Native race resolution");
        if(argc>2 && (frame==320 || frame==340 || frame==360 || frame==390))platform.save_frame(std::filesystem::path(argv[2])/("camera-"+std::to_string(frame)+".bmp"));
        if(frame==1){std::copy_n(car.pos,3,origin.begin());first=image.pixels;
            if(argc>2){std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/"grid-lineup.bmp");}
        }
        if(frame==240)check(car.pos[0]==origin[0] && car.pos[1]==origin[1],"Countdown moves player");
        if(frame==370)std::copy_n(car.pos,3,paused.begin());
        if(frame>370 && frame<380)check(std::equal(paused.begin(),paused.end(),car.pos),"Pause moves player");
        if(frame==400){
            check(std::abs(std::int64_t(car.pos[0])-origin[0])+std::abs(std::int64_t(car.pos[1])-origin[1])>10000,"SDL input does not drive race car");
            check(first!=image.pixels,"Moving camera/frame did not change");
            if(argc>2){std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/"driving.bmp");}
        }
        if(frame==370 && argc>2)platform.save_frame(std::filesystem::path(argv[2])/"pause.bmp");
    };
    check(run_race(platform,argv[1],request,options)==RaceAction::FrameLimit,"Race frame limit");
    check(audio_frames==400 && audio_energy>0,"Live race audio missing");
    check(pause_tail_frames>0,"Race pause cut off released voices/shared reverb");
    check(music_frames==400 && platform.queued_music_frames()==0,"Race music pump/cleanup missing");
    options.observe_music={};
    check(platform.queued_audio_frames()==0,"Race exit retained queued audio");
    key(SDL_SCANCODE_X,false);options={};options.fast=true;options.max_frames=3;
    options.before_frame=[](unsigned frame){if(frame==2)key(SDL_SCANCODE_BACKSPACE,true);};
    check(run_race(platform,argv[1],request,options)==RaceAction::Back,"Return to Arcade");
    key(SDL_SCANCODE_BACKSPACE,false);options={};options.fast=true;options.max_frames=8;
    options.before_frame=[](unsigned frame){
        if(frame==2)key(SDL_SCANCODE_RETURN,true);if(frame==3)key(SDL_SCANCODE_RETURN,false);
        if(frame==4)key(SDL_SCANCODE_DOWN,true);if(frame==5)key(SDL_SCANCODE_DOWN,false);
        if(frame==6)key(SDL_SCANCODE_X,true);
    };
    check(run_race(platform,argv[1],request,options)==RaceAction::Back,"Pause menu Exit failed");
    check(platform.queued_audio_frames()==0,"Pause Exit retained audio");key(SDL_SCANCODE_X,false);
    std::cout<<"PASS: six rendered native race cars with SDL player input, original AI, countdown, pause/resume and return.\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
