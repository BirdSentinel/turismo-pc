#include "result_menu.hpp"
#include "xa_player.hpp"
#include "menu_audio.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=SDL_SCANCODE_X;event.key.down=down;check(SDL_PushEvent(&event),"Result key injection");}
void run(Platform& platform,const std::filesystem::path& data,int mode,SDL_Joystick* joystick){
    SystemData system(data);ArcadeRaceSelection selection;selection.mode=mode;auto request=resolve_race(system,selection);
    ResultSummary summary{mode!=0?3u:0u,mode==6?-1:0,{61000,59500},120500,59500};
    ResultMenuOptions options;options.fast=true;options.max_frames=160;
    unsigned frames=0,audio_frames=0;std::uint64_t energy=0;
    InstrumentSoundBank bank(Archive(read_file(data/"SOUND.DAT")).extract(0));
    MenuAudio effects(bank,0x1999),dry(bank);unsigned wet_frames=0,routed_sounds=0;
    options.play_sound=[&](unsigned id){effects.play(id);dry.play(id);if(bank.instruments.at(id).reverb&1)++routed_sounds;};
    XaMusicPlayer reference(data/"MUSIC.XA",system.music_tracks);reference.play(mode==0?16:18,true);unsigned remainder=0,music_frames=0;
    options.observe_music=[&](unsigned,std::span<const std::int16_t> pcm){
        remainder+=44100*1001;auto expected=reference.render(remainder/60000);remainder%=60000;
        check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Result/name-entry music continuity or original song mismatch");++music_frames;
    };
    unsigned names=0;options.name_entered=[&](std::string_view name){check(name.empty(),"Unexpected initial name");++names;};
    options.before_frame=[&](unsigned frame){
        if(mode!=0 && frame==155){
            if(joystick){SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_START,true);SDL_UpdateJoysticks();}
            else {SDL_Event event{};event.type=SDL_EVENT_KEY_DOWN;event.key.scancode=SDL_SCANCODE_RETURN;event.key.down=true;SDL_PushEvent(&event);}}
        if(frame==1 || frame==145 || frame==150){bool down=frame!=145;
            if(joystick){check(SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_SOUTH,down),"Virtual result confirm");SDL_UpdateJoysticks();}
            else key(down);
        }
    };
    options.observe=[&](unsigned frame,const ResultMenu& state,const Image& image){frames=frame;
        check(image.width==320 && image.height==240,"Results native resolution");
        if(frame==140)check(state.timer==127 && state.laps_shown==2,"Results reveal completion");};
    options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){++audio_frames;
        auto expected=effects.frame(),dry_pcm=dry.frame();
        check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Result/name-entry effect/reverb continuity mismatch");
        if(expected!=dry_pcm)++wet_frames;
        check(pcm.size()==1470 || pcm.size()==1472,"Result menu audio refresh");for(auto sample:pcm)energy+=std::abs(int(sample));};
    auto action=run_result_menu(platform,data,request,summary,options);
    std::cout<<"mode "<<mode<<" controller "<<(joystick!=nullptr)<<" action "<<int(action)<<" names "<<names<<" frames "<<frames<<std::endl;
    check(action==ResultMenuAction::Exit && names==(mode!=0?1u:0u),"Incorrect post-race destination/name callback");
    check(frames==(mode!=0?155u:150u) && audio_frames==frames && energy>0,"Result input edges/audio/frame lifecycle");
    if(!routed_sounds)check(wet_frames==0,"Dry result effects gained reverb");
    std::cout<<"Original routed sounds "<<routed_sounds<<", wet frames "<<wet_frames<<std::endl;
    check(platform.queued_audio_frames()==0,"Result exit retained queued audio");
    check(music_frames==frames && platform.queued_music_frames()==0,"Results music pump/cleanup");
    if(joystick){SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_SOUTH,false);SDL_UpdateJoysticks();}else key(false);
    platform.poll();
    if(mode!=0){if(joystick){SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_START,false);SDL_UpdateJoysticks();}
        else {SDL_Event event{};event.type=SDL_EVENT_KEY_UP;event.key.scancode=SDL_SCANCODE_RETURN;event.key.down=false;SDL_PushEvent(&event);}platform.poll();}
}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");
    // Keep an attached physical controller from taking the synthetic pad's slot.
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;
    run(platform,argv[1],0,nullptr);run(platform,argv[1],1,nullptr);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Turismo result controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach result controller");platform.poll();auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open result controller");
    run(platform,argv[1],6,joystick);SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(id),"Detach result controller");platform.poll();
    SystemData system(argv[1]);auto request=resolve_race(system,{});ResultMenuOptions options;options.fast=true;
    options.before_frame=[](unsigned frame){if(frame==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_result_menu(platform,argv[1],request,{0,0,{1000,1000},2000,1000},options)==ResultMenuAction::Closed,"Result window close");
    check(platform.queued_audio_frames()==0,"Closed results retained audio");
    std::cout<<"PASS: native result menu lifecycle for Single Race, Time Attack and Hi-Fi, keyboard/virtual controller edges, menu audio and window close\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
