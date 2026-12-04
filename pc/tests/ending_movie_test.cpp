#include "ending_movie.hpp"
#include "title.hpp"
#include "movie_audio.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=SDL_SCANCODE_RETURN;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard injection");}
int main(int argc,char** argv){try{
    check(argc>=3,"Need data and output directory");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;EndingMovieOptions options;options.fast=true;options.max_ticks=argc>3?0:160;
    platform.set_music_volume(79);platform.set_effect_volume(131);
    unsigned ticks=0,previous=0;bool saw_text=false;
    std::unique_ptr<MovieAudio> audio_reference;unsigned audio_ticks=0,audio_remainder=0;
    if(std::filesystem::exists(std::filesystem::path(argv[1])/"STREAM.XA")){
        SystemData system(argv[1]);audio_reference=std::make_unique<MovieAudio>(std::filesystem::path(argv[1])/"STREAM.XA",system.movie_clips.at(9));
        options.observe_audio=[&](unsigned tick,std::span<const std::int16_t> pcm){
            check(tick==16+audio_ticks++,"Ending audio startup delay or cadence");
            audio_remainder+=44100*1001;auto expected=audio_reference->render(audio_remainder/30000);audio_remainder%=30000;
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Ending audio timeline mismatch");
        };
    }
    options.observe=[&](unsigned tick,unsigned frame,const EndingCreditsFrame& credits,const Image& image){
        check(platform.music_volume()==255 && platform.effect_volume()==131,"Original ending CD volume override affected effects or was absent");
        check(tick==++ticks,"Ending update sequence");check(image.width==640 && image.height==480,"Ending native resolution");
        check(frame>=previous && frame<=previous+1,"Ending frame ordering");previous=frame;
        if(tick<=15)check(frame==0,"Ending startup delay");
        if(tick==16)check(frame==1,"Ending first sector availability");
        if(tick==17)check(frame==1,"Ending movie running at credits speed");
        if(tick==18)check(frame==2,"Ending second frame delivery");
        if(tick==120)check(frame==53,"Ending 150-sector/s cadence");
        if(tick==700){
            std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/"ending-playback.bmp");
        }
        for(auto& text:credits.text)if(text.y>0 && text.y<450)saw_text=true;
        if(tick==9174)check(credits.done && credits.fade==297,"Ending natural completion");
    };
    auto action=run_ending_movie(platform,argv[1],options);
    check(action==(argc>3?MovieAction::Finished:MovieAction::TickLimit),"Ending completion action");
    if(argc>3)check(ticks==9174 && saw_text,"Full credits movie integration");
    if(audio_reference)check(audio_ticks==ticks-15,"Ending audio not pumped");
    check(platform.queued_music_frames()==0,"Ending movie audio escaped cleanup");
    check(platform.music_volume()==79 && platform.effect_volume()==131,"Ending did not restore saved BGM volume");
    options.observe_audio={};
    options.observe={};options.max_ticks=120;
    options.before_tick=[](unsigned tick){if(tick==1)key(true);if(tick==3)key(false);if(tick==4)key(true);};
    unsigned skip_ticks=0;options.observe=[&](unsigned tick,unsigned,const EndingCreditsFrame&,const Image&){skip_ticks=tick;};
    check(run_ending_movie(platform,argv[1],options)==MovieAction::Skipped && skip_ticks==103,"Ending held Start suppression/fade");
    check(platform.music_volume()==79,"Skipped ending did not restore volume");
    key(false);platform.poll();
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.name="Ending movie test controller";
    desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open controller");platform.poll();
    options.before_tick=[&](unsigned tick){if(tick==2){check(SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_START,true),"Controller Start");SDL_UpdateJoysticks();}};
    check(run_ending_movie(platform,argv[1],options)==MovieAction::Skipped && skip_ticks==101,"Controller cannot skip ending");
    SDL_CloseJoystick(joystick);SDL_DetachVirtualJoystick(id);platform.poll();
    options.before_tick={};options.observe={};options.fast=false;options.max_ticks=4;
    auto start=SDL_GetTicksNS();check(run_ending_movie(platform,argv[1],options)==MovieAction::TickLimit,"Timed ending tick limit");
    check(SDL_GetTicksNS()-start>=90000000,"Ending ignored real-time cadence");
    options.fast=true;options.max_ticks=120;
    options.before_tick=[](unsigned){throw std::runtime_error("injected ending failure");};
    bool caught=false;try{run_ending_movie(platform,argv[1],options);}catch(const std::runtime_error& e){caught=std::string(e.what())=="injected ending failure";}
    check(caught && platform.music_volume()==79 && platform.queued_music_frames()==0,"Exceptional ending retained gain/audio");
    TitleAssets title(argv[1]);TitleOptions title_options;title_options.fast=true;title_options.max_frames=2;
    check(run_title(platform,title,title_options)==TitleAction::FrameLimit,"Menu rendering did not recover after ending");
    options.before_tick=[](unsigned tick){if(tick==2){SDL_Event e{};e.type=SDL_EVENT_QUIT;SDL_PushEvent(&e);}};
    check(run_ending_movie(platform,argv[1],options)==MovieAction::Closed,"Ending window close");
    check(platform.music_volume()==79,"Closed ending retained gain");
    check(platform.queued_audio_frames()==0,"Ending queued audio cleanup");
    std::cout<<"PASS: ending movie, sector timing, credits, keyboard/controller fade, real-time cadence, menu return and window close; "<<ticks<<" initial updates\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
