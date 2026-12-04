#include "opening_movie.hpp"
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
    Platform platform;OpeningMovieOptions options;options.fast=true;unsigned images=0;
    std::unique_ptr<MovieAudio> reference;unsigned remainder=0,audio_ticks=0;
    if(std::filesystem::exists(std::filesystem::path(argv[1])/"STREAM.XA")){
        SystemData system(argv[1]);reference=std::make_unique<MovieAudio>(std::filesystem::path(argv[1])/"STREAM.XA",system.movie_clips.at(10));
        options.observe_audio=[&](unsigned tick,std::span<const std::int16_t> pcm){
            check(tick==++audio_ticks,"Opening audio tick skipped");remainder+=44100*1001;
            auto expected=reference->render(remainder/60000);remainder%=60000;
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Opening audio timeline mismatch");
        };
    }
    options.observe=[&](unsigned tick,unsigned frame,const Image& image){
        check(tick==frame*2 && frame==++images,"Opening cadence/frame order");
        check(image.width==320 && image.height==240,"Opening display size");
        check(std::all_of(image.pixels.begin(),image.pixels.begin()+24*320,[](auto p){return p==0xff000000;}) &&
              std::all_of(image.pixels.end()-24*320,image.pixels.end(),[](auto p){return p==0xff000000;}),"Opening letterbox overwritten");
        if(frame==2600){std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/"opening-playback.bmp");}
    };
    options.max_ticks=argc>3?0:8;
    auto action=run_opening_movie(platform,argv[1],options);
    check(action==(argc>3?MovieAction::Finished:MovieAction::TickLimit) && images==(argc>3?5217u:4u),"Opening completion/frame limit");
    check(platform.queued_audio_frames()==0,"Opening retained queued audio");
    check(platform.queued_music_frames()==0,"Opening retained movie audio");
    if(reference)check(audio_ticks>=images*2,"Opening audio not pumped");
    options.observe_audio={};
    options.observe={};options.fast=false;options.max_ticks=6;
    auto started=SDL_GetTicksNS();
    check(run_opening_movie(platform,argv[1],options)==MovieAction::TickLimit,"Timed opening did not reach tick limit");
    check(SDL_GetTicksNS()-started>=80000000,"Opening ignored real-time VSync pacing");
    options.fast=true;
    options.observe={};options.max_ticks=8;
    options.before_tick=[](unsigned tick){if(tick==1)key(true);if(tick==3)key(false);if(tick==4)key(true);};
    check(run_opening_movie(platform,argv[1],options)==MovieAction::Skipped,"Opening held-button suppression or Start skip");
    key(false);platform.poll();
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.name="Opening movie test controller";
    desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open controller");platform.poll();
    options.before_tick=[&](unsigned tick){if(tick==2){check(SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_START,true),"Controller Start");SDL_UpdateJoysticks();}};
    check(run_opening_movie(platform,argv[1],options)==MovieAction::Skipped,"Controller cannot skip opening");
    SDL_CloseJoystick(joystick);SDL_DetachVirtualJoystick(id);platform.poll();
    TitleAssets title(argv[1]);TitleOptions title_options;title_options.fast=true;title_options.max_frames=2;
    check(run_title(platform,title,title_options)==TitleAction::FrameLimit,"Title did not resume after opening");
    options.before_tick=[](unsigned tick){if(tick==1){SDL_Event event{};event.type=SDL_EVENT_QUIT;check(SDL_PushEvent(&event),"Quit injection");}};
    check(run_opening_movie(platform,argv[1],options)==MovieAction::Closed,"Opening ignored window close");
    std::cout<<"PASS: "<<images<<" displayed opening frames, original cadence/letterbox, keyboard/controller Start, title return and close\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
