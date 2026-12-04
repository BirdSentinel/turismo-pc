#include "champion_screen.hpp"
#include "xa_player.hpp"
#include "menu_audio.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void input(SDL_Joystick* joystick,bool down){if(joystick){check(SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_SOUTH,down),"Set button");SDL_UpdateJoysticks();}
    else {SDL_Event e{};e.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;e.key.scancode=SDL_SCANCODE_X;e.key.down=down;check(SDL_PushEvent(&e),"Inject key");}}
void run(Platform& platform,const char* data,const char* captures,SDL_Joystick* joystick){
    for(bool awarded:{false,true}){ChampionMenu menu(awarded);ChampionScreenOptions options;options.fast=true;options.max_frames=160;
        input(joystick,true);platform.poll();unsigned frames=0,audio_frames=0;std::uint64_t energy=0;
        options.before_frame=[&](unsigned f){if(f==140)input(joystick,false);if(f==142)input(joystick,true);};
        options.observe=[&](unsigned f,const ChampionState& state,const Image& image){frames=f;
            check(image.width==320 && image.height==240 && state.phase==std::min(f,90u),"Champion phase/resolution");
            if(f==120){check(state.pose.remaining==0 && state.pose.position[2]==0,"Champion trophy entrance");
                if(!joystick && awarded)platform.save_frame(std::filesystem::path(captures)/"champion-live.bmp");}};
        options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){++audio_frames;for(auto sample:pcm)energy+=std::abs(int(sample));};
        auto result=run_champion_screen(platform,data,menu,options);
        check(result.status==PrizeScreenStatus::Destination && result.destination==(awarded?PrizeDestination::CarAward:PrizeDestination::Exit),"Champion destination");
        check(frames==142 && audio_frames==frames && energy>0 && platform.queued_audio_frames()==0,"Champion held-confirm/audio lifecycle");
        input(joystick,false);platform.poll();
    }
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");std::filesystem::create_directories(argv[2]);
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;run(platform,argv[1],argv[2],nullptr);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Champion controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");platform.poll();auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open controller");
    run(platform,argv[1],argv[2],joystick);SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(id),"Detach controller");platform.poll();
    ChampionMenu menu(false);for(unsigned f=0;f<90;++f)check(menu.update(0x4000).destination==PrizeDestination::None,"Champion accepted early confirmation");
    check(menu.update(0x10).destination==PrizeDestination::None,"Champion accepted directional input");
    check(menu.update(0x4000).destination==PrizeDestination::Exit,"Champion prompt failed");
    for(unsigned flags:{0u,1u,2u,3u}){PrizeMenu prize(true,0,100,10100,flags);PrizeScreenOptions credit_options;credit_options.fast=true;credit_options.max_frames=250;
        SystemData system(argv[1]);XaMusicPlayer reference(std::filesystem::path(argv[1])/"MUSIC.XA",system.music_tracks);reference.play(flags&1?19:20,true);
        MenuAudio effects(InstrumentSoundBank(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(0)),0x1999);
        unsigned effect_frames=0;std::uint64_t effect_energy=0;
        auto play_sound=[&](unsigned id){effects.play(id);};
        auto observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){
            auto expected=effects.frame();
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Reward effects/reverb reset across screen transition");
            ++effect_frames;for(auto sample:pcm)effect_energy+=std::abs(int(sample));
        };
        unsigned music_frames=0;
        auto observe_music=[&](unsigned,std::span<const std::int16_t> pcm){
            auto expected=reference.render(static_cast<unsigned>(pcm.size()/2));
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Reward music restarted or lost samples across screen transition");++music_frames;
        };
        credit_options.observe_music=observe_music;credit_options.observe_audio=observe_audio;credit_options.play_sound=play_sound;
        bool skip=false;unsigned credits_seen=0,champion_seen=0;
        credit_options.before_frame=[&](unsigned){
            SDL_Event e{};e.key.scancode=SDL_SCANCODE_V;
            if(prize.state().phase==130 && !skip){e.type=SDL_EVENT_KEY_DOWN;e.key.down=true;SDL_PushEvent(&e);skip=true;}
            else if(skip){e.type=SDL_EVENT_KEY_UP;e.key.down=false;SDL_PushEvent(&e);}
            if(prize.state().phase==170)input(nullptr,true);
        };
        credit_options.observe=[&](unsigned,const PrizeState&,const Image&){++credits_seen;};
        ChampionScreenOptions champion_options;champion_options.fast=true;champion_options.max_frames=150;
        champion_options.observe_music=observe_music;champion_options.observe_audio=observe_audio;champion_options.play_sound=play_sound;
        champion_options.before_frame=[](unsigned f){if(f==140)input(nullptr,false);if(f==142)input(nullptr,true);};
        champion_options.observe=[&](unsigned,const ChampionState&,const Image&){++champion_seen;};
        CarAwardScreenOptions car_options;car_options.fast=true;car_options.max_frames=80;unsigned car_seen=0;
        car_options.observe_music=observe_music;car_options.observe_audio=observe_audio;car_options.play_sound=play_sound;
        car_options.before_frame=[](unsigned f){if(f==70)input(nullptr,false);if(f==72)input(nullptr,true);};
        car_options.observe=[&](unsigned,unsigned,const Image&){++car_seen;};
        auto result=run_championship_reward_screens(platform,argv[1],prize,credit_options,champion_options,car_options);
        check(result.status==PrizeScreenStatus::Destination && result.destination==PrizeDestination::Exit && car_seen==((flags&2)?72u:0u),"Full credit/champion/car-award handoff");
        check(credits_seen>170 && champion_seen==((flags&1)?142u:0u) && platform.queued_audio_frames()==0,"Credit-to-champion held input/audio leak");
        check(effect_frames==credits_seen+champion_seen+car_seen && effect_energy>0,"Reward effects frame count/energy");
        check(music_frames==credits_seen+champion_seen+car_seen && platform.queued_music_frames()==0,"Reward music frame count/cleanup");input(nullptr,false);platform.poll();
    }
    ChampionMenu closing(false);ChampionScreenOptions options;options.fast=true;options.max_frames=2;
    check(run_champion_screen(platform,argv[1],closing,options).status==PrizeScreenStatus::FrameLimit,"Champion frame limit");
    options.before_frame=[](unsigned f){if(f==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_champion_screen(platform,argv[1],closing,options).status==PrizeScreenStatus::Closed && platform.queued_audio_frames()==0,"Champion close cleanup");
    std::cout<<"PASS: original congratulations animation/text, trophy, keyboard/gamepad input gating, car-award/exit routing and sound cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
