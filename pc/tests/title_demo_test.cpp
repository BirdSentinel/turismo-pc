#include "title_demo.hpp"
#include "title.hpp"
#include "race_music.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" int g_gtos_title_idle_demo_timer;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
void key(bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=SDL_SCANCODE_RETURN;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard injection failed");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;TitleAssets assets(argv[1]);TitleOptions title;title.fast=true;title.max_frames=3;
    title.before_frame=[](unsigned frame){if(frame==1)g_gtos_title_idle_demo_timer=1;};
    check(run_title(platform,assets,title)==TitleAction::Demo,"Original title idle did not launch demo");
    Bytes state(46048);state[GameOptions::state_offset]=214;state[GameOptions::state_offset+21]=1;
    for(unsigned base:{0x6cc0u,0x6cd0u}){state[base+1]=10;for(unsigned i=0;i<10;++i)state[base+2+i]=static_cast<std::uint8_t>(i);}
    const auto initial=state;GameOptions settings(state);unsigned cycle=0;std::vector<std::string> selected;
    TitleDemoOptions demo;demo.fast=true;demo.max_frames=3;
    demo.music_state=state;
    demo.selected=[&](std::string_view name){selected.emplace_back(name);};
    demo.before_frame=[](unsigned frame){if(frame==1)key(false);if(frame==2)key(true);};
    for(unsigned i=1;i<=4;++i){
        check(run_title_demo(platform,argv[1],cycle,settings,demo)==RaceAction::Back,"Start did not leave original demo");
        check(cycle==i && selected.back()=="Demo "+std::to_string(i),"Original demo cycle changed");
        check(platform.queued_audio_frames()==0,"Demo left audio queued");
        check(platform.queued_music_frames()==0 && state[0x6cd0]==i && state[0x6cc0]==0,"Demo music cleanup/replay shuffle advancement");
    }
    check(run_title_demo(platform,argv[1],cycle,settings,demo)==RaceAction::Back && cycle==0 && selected.size()==4,"Missing Demo 5 must reset without playback");
    check(run_title_demo(platform,argv[1],cycle,settings,demo)==RaceAction::Back && cycle==1 && selected.size()==5,"Demo cycle did not restart");
    title.max_frames=1;title.before_frame=[](unsigned){key(false);};
    check(run_title(platform,assets,title)==TitleAction::FrameLimit,"Title did not reenter after demo");
    auto expected_state=initial;expected_state[0x6cd0]=5;
    check(state==expected_state,"Attract playback changed unrelated game state");
    for(unsigned start_cycle:{0u,2u}){
        cycle=start_cycle;demo.max_frames=260;demo.before_frame=[](unsigned){key(false);};
        RaceMusic reference(argv[1]);reference.request(10,false);unsigned frames=0;
        const unsigned song=state[0x6cd0]+1;
        demo.observe_music=[&](unsigned frame,std::span<const std::int16_t> pcm){
            if(frame==241)reference.request(song,true);auto expected=reference.render(1470);
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Attract music differs from selected replay song/cadence");++frames;
        };
        check(run_title_demo(platform,argv[1],cycle,settings,demo)==RaceAction::FrameLimit && frames==260,"Attract music did not reach racing phase");
        expected_state[0x6cd0]=static_cast<std::uint8_t>(song);
        check(state==expected_state && platform.queued_music_frames()==0,"Long attract playback changed unrelated state/retained music");
    }
    demo.observe_music={};
    demo.before_frame=[](unsigned frame){if(frame==1){SDL_Event event{};event.type=SDL_EVENT_QUIT;check(SDL_PushEvent(&event),"Quit injection failed");}};
    check(run_title_demo(platform,argv[1],cycle,settings,demo)==RaceAction::Closed,"Demo lost window-close request");
    std::cout<<"PASS: original title idle, all four demos, Start exit, missing-demo reset, title reentry, state isolation and close\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
