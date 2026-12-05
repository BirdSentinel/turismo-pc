#include "options_screen.hpp"
#include "render_settings.hpp"
#include "race.hpp"
#include "save_game.hpp"
#include "title.hpp"
#include "menu_audio.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Options key input");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;Bytes state(46048);auto at=GameOptions::state_offset;
    state[at]=214;state[at+15]=state[at+16]=255;state[at+19]=state[at+30]=1;
    TitleAssets title(argv[1]);TitleOptions title_options;title_options.fast=true;title_options.max_frames=10;
    MenuAudio shared_audio(title.sounds,10922),reference_audio(title.sounds,10922);unsigned audio_frames=0;std::uint64_t audio_energy=0;
    auto sound=[&](unsigned id){reference_audio.play(id);};
    auto verify_audio=[&](unsigned,std::span<const std::int16_t> pcm){auto expected=reference_audio.frame();check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Title/options sample phase or reverb tail changed");++audio_frames;for(auto value:pcm)audio_energy+=std::abs(int(value));};
    title_options.audio=&shared_audio;title_options.play_sound=sound;title_options.observe_audio=verify_audio;
    title_options.before_frame=[](unsigned f){if(f==2 || f==3)key(SDL_SCANCODE_RIGHT,f==2);if(f==4 || f==5)key(SDL_SCANCODE_DOWN,f==4);if(f==6)key(SDL_SCANCODE_RETURN,true);};
    check(run_title(platform,title,title_options)==TitleAction::Options,"Title did not select Options");key(SDL_SCANCODE_RETURN,false);platform.poll();
    GameOptions settings(state);OptionsScreenOptions options;options.fast=true;options.max_frames=50;unsigned changed=0;
    options.audio=&shared_audio;options.play_sound=sound;options.observe_audio=verify_audio;
    options.changed=[&](const GameOptions& value){++changed;value.commit(state);platform.set_effect_volume(value.effect_volume());};
    SDL_Scancode previous=SDL_SCANCODE_UNKNOWN;
    options.before_frame=[&](unsigned f){if(previous!=SDL_SCANCODE_UNKNOWN){key(previous,false);previous=SDL_SCANCODE_UNKNOWN;}
        SDL_Scancode code=SDL_SCANCODE_UNKNOWN;
        if(f==2 || f==20)code=SDL_SCANCODE_X;
        if(f==4 || f==18 || f==22 || f==28 || f==32)code=SDL_SCANCODE_RIGHT;
        if(f==6 || f==8 || f==10 || f==12 || f==24 || f==26 || f==30)code=SDL_SCANCODE_DOWN;
        if(f==14)code=SDL_SCANCODE_LEFT;
        if(f==16 || f==34 || f==36)code=SDL_SCANCODE_V;
        if(code!=SDL_SCANCODE_UNKNOWN){key(code,true);previous=code;}
    };
    std::filesystem::create_directories(argv[2]);
    options.observe=[&](unsigned f,unsigned page,unsigned row,bool editing,const Image& image){check(image.width==320 && image.height==240,"Options native resolution");
        if(f==15){check(page==0 && row==4 && editing,"General option navigation");platform.save_frame(std::filesystem::path(argv[2])/"options-general.bmp");}
        if(f==32){check(page==1 && row==3 && editing,"View option navigation");platform.save_frame(std::filesystem::path(argv[2])/"options-view.bmp");}};
    check(run_options_screen(platform,argv[1],settings,options)==OptionsAction::Back,"Options exit");
    check(changed==5 && settings.battle_laps()==3 && settings.effect_volume()==239 && settings.camera_preset()==1 && !settings.map_visible() && settings.view_focal()==154,"Options did not edit selected values");
    check(platform.effect_volume()==239,"Live SDL effect gain");
    key(SDL_SCANCODE_V,false);platform.poll();title_options.before_frame={};title_options.max_frames=2;
    check(run_title(platform,title,title_options)==TitleAction::FrameLimit,"Shared audio return to title");
    check(audio_frames>40 && audio_energy>0,"Title/options/title audio coverage");
    shared_audio.clear();platform.clear_audio();check(platform.queued_audio_frames()==0,"Owner audio cleanup");
    title_options.audio=nullptr;title_options.play_sound={};title_options.observe_audio={};
    options.audio=nullptr;options.play_sound={};options.observe_audio={};
    key(SDL_SCANCODE_V,false);platform.poll();auto save=pack_game_save(state);Bytes loaded(46048);unpack_game_save(loaded,save);
    check(GameOptions(loaded).view_focal()==154 && GameOptions(loaded).battle_laps()==3,"Options save roundtrip");
    SystemData system(argv[1]);auto request=resolve_race(system,{});RaceOptions race;race.fast=true;race.max_frames=1;race.opponent_seed=7;
    race.camera_preset=settings.camera_preset();race.camera_focal=settings.view_focal();race.show_map=settings.map_visible();
    Image no_map,with_map;race.observe=[&](unsigned,const CarSlot&,const Image& image){no_map=image;};
    race.observe_camera=[](unsigned,const CourseView&,unsigned preset,bool){check(preset==1,"Saved camera preset ignored");};
    check(run_race(platform,argv[1],request,race)==RaceAction::FrameLimit,"Options race handoff");
    race.show_map=true;race.observe=[&](unsigned,const CarSlot&,const Image& image){with_map=image;};run_race(platform,argv[1],request,race);
    {   // Race pause menu shows the PC Options row before Exit.
        RaceOptions paused=race;paused.max_frames=8;Image pause_frame;
        paused.before_frame=[&](unsigned f){if(f==2 || f==3)key(SDL_SCANCODE_RETURN,f==2);if(f==4 || f==5)key(SDL_SCANCODE_DOWN,f==4);};
        paused.observe=[&](unsigned f,const CarSlot&,const Image& image){if(f==7)pause_frame=image;};
        check(run_race(platform,argv[1],request,paused)==RaceAction::FrameLimit && !pause_frame.pixels.empty(),"Pause Options race");
        platform.save_frame(std::filesystem::path(argv[2])/"race-pause-options.bmp");
    }
    bool changed_map=false;for(unsigned y=160;y<240;++y)for(unsigned x=0;x<96;++x)changed_map|=no_map.pixels[y*320+x]!=with_map.pixels[y*320+x];
    check(changed_map,"Map visibility setting has no rendered effect");
    title_options.before_frame={};title_options.max_frames=2;
    check(run_title(platform,title,title_options)==TitleAction::FrameLimit,"Return to title after Options");
    previous=SDL_SCANCODE_UNKNOWN;options.max_frames=40;
    options.before_frame=[&](unsigned f){if(previous!=SDL_SCANCODE_UNKNOWN){key(previous,false);previous=SDL_SCANCODE_UNKNOWN;}
        SDL_Scancode code=SDL_SCANCODE_UNKNOWN;
        if(f==2)code=SDL_SCANCODE_LEFT; // wraps to Controller Configuration (last page)
        if(f==6 || f==14)code=SDL_SCANCODE_X;
        if(f==8 || f==10 || f==12)code=SDL_SCANCODE_DOWN;
        if(f==16)code=SDL_SCANCODE_C;
        if(f==18 || f==20)code=SDL_SCANCODE_V;
        if(code!=SDL_SCANCODE_UNKNOWN){key(code,true);previous=code;}};
    options.observe=[&](unsigned f,unsigned page,unsigned row,bool editing,const Image&){if(f==17){check(page==2 && row==3 && editing,"Controller page navigation");platform.save_frame(std::filesystem::path(argv[2])/"options-controller.bmp");}};
    check(run_options_screen(platform,argv[1],settings,options)==OptionsAction::Back,"Controller page exit");
    check(settings.controllers.profile(0)[4]==13 && settings.controllers.profile(0)[9]==14,"Controller page did not swap accelerator/handbrake");
    check(GameOptions(state).controllers.profile(0)[4]==13 && GameOptions(state).controllers.profile(1)[4]==14,"Controller page save state/player independence");
    key(SDL_SCANCODE_V,false);platform.poll();
    {   // Configuration 3 (graphics): RIGHT twice from Configuration 1, edit rows with LEFT/RIGHT.
        previous=SDL_SCANCODE_UNKNOWN;options.max_frames=40;
        options.before_frame=[&](unsigned f){if(previous!=SDL_SCANCODE_UNKNOWN){key(previous,false);previous=SDL_SCANCODE_UNKNOWN;}
            SDL_Scancode code=SDL_SCANCODE_UNKNOWN;
            if(f==2 || f==4 || f==10 || f==16)code=SDL_SCANCODE_RIGHT;
            if(f==6)code=SDL_SCANCODE_X;
            if(f==8 || f==12 || f==14 || f==18 || f==20 || f==22)code=SDL_SCANCODE_DOWN;
            if(f==24)code=SDL_SCANCODE_LEFT;
            if(f==26 || f==28)code=SDL_SCANCODE_V;
            if(code!=SDL_SCANCODE_UNKNOWN){key(code,true);previous=code;}};
        options.observe=[&](unsigned f,unsigned page,unsigned row,bool editing,const Image&){
            if(f==5)check(page==3 && !editing,"Configuration 3 follows Configuration 2");
            if(f==25){check(page==3 && row==6 && editing,"Configuration 3 navigation");platform.save_frame(std::filesystem::path(argv[2])/"options-graphics.bmp");}};
        set_vsync_enabled(true);
        check(run_options_screen(platform,argv[1],settings,options)==OptionsAction::Back,"Configuration 3 exit");
        check(geometry_mode()==GeometryMode::Fixed && aspect_mode()==AspectMode::Wide && !vsync_enabled() && race_resolution()==240 && frame_rate_mode()==FrameRateMode::Locked,"Configuration 3 did not apply graphics settings");
        // Pause-menu entry: the page alone, already editing; Triangle returns.
        options.before_frame=[&](unsigned f){if(previous!=SDL_SCANCODE_UNKNOWN){key(previous,false);previous=SDL_SCANCODE_UNKNOWN;}
            SDL_Scancode code=f==2 || f==4?SDL_SCANCODE_DOWN:f==6?SDL_SCANCODE_RIGHT:f==8?SDL_SCANCODE_V:SDL_SCANCODE_UNKNOWN;
            if(code!=SDL_SCANCODE_UNKNOWN){key(code,true);previous=code;}};
        options.observe=[&](unsigned f,unsigned page,unsigned row,bool editing,const Image&){if(f==7){check(page==3 && row==2 && editing,"Pause graphics page");platform.save_frame(std::filesystem::path(argv[2])/"options-graphics-pause.bmp");}};
        check(run_graphics_options_screen(platform,argv[1],options)==OptionsAction::Back && race_resolution()==480,"Pause graphics page edit/exit");
        set_geometry_mode(GeometryMode::Ps1);set_aspect_mode(AspectMode::Original);set_vsync_enabled(true);set_race_resolution(240);
        key(SDL_SCANCODE_V,false);platform.poll();
    }
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Options controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach options controller");auto* stick=SDL_OpenJoystick(id);check(stick!=nullptr,"Open options controller");platform.poll();
    SDL_GamepadButton previous_button=SDL_GAMEPAD_BUTTON_INVALID;options.observe={};
    options.before_frame=[&](unsigned f){if(previous_button!=SDL_GAMEPAD_BUTTON_INVALID)SDL_SetJoystickVirtualButton(stick,previous_button,false);
        previous_button=f==2?SDL_GAMEPAD_BUTTON_SOUTH:f==4?SDL_GAMEPAD_BUTTON_DPAD_RIGHT:(f==6 || f==8)?SDL_GAMEPAD_BUTTON_NORTH:SDL_GAMEPAD_BUTTON_INVALID;
        if(previous_button!=SDL_GAMEPAD_BUTTON_INVALID)SDL_SetJoystickVirtualButton(stick,previous_button,true);SDL_UpdateJoysticks();};
    check(run_options_screen(platform,argv[1],settings,options)==OptionsAction::Back && settings.battle_laps()==5,"Controller option editing/cancel");
    SDL_CloseJoystick(stick);SDL_DetachVirtualJoystick(id);platform.poll();
    options.observe={};options.before_frame=[](unsigned f){if(f==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_options_screen(platform,argv[1],settings,options)==OptionsAction::Closed && platform.queued_audio_frames()==0,"Options window close");
    std::cout<<"PASS: native General/View options, keyboard editing, saved values, live SDL gain, camera selection/map rendering and close cleanup\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
