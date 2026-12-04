#include "simulation_screen.hpp"
#include "title.hpp"
#include "simulation_state.hpp"
#include "sequence_player.hpp"
#include "simulation_audio.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SimulationScreenOptions options;
    SimulationResources music_resources(argv[1]);
    auto music_instruments=InstrumentSoundBank(music_resources.image_bytes("gt.ins"));
    SimulationAudio effects_reference(music_instruments);unsigned effect_calls=0,effect_frames=0;std::uint64_t effect_energy=0;
    options.observe_effect=[&](unsigned id){effects_reference.play(id);++effect_calls;};
    options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){auto expected=effects_reference.frame();check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Simulation screen effect PCM mismatch");++effect_frames;for(auto value:pcm)effect_energy+=std::abs(int(value));};
    std::unique_ptr<SequencePlayer> reference;unsigned music_frames=0;std::uint64_t music_energy=0;
    options.observe_music=[&](unsigned frame,int song,std::span<const std::int16_t> pcm){
        if(frame==1){reference=std::make_unique<SequencePlayer>(SequenceBank(music_resources.sequence_bytes("home.seq")),music_instruments,0x1520);reference->play(0);}
        if(frame==12)reference->play(SequenceBank(music_resources.sequence_bytes("map.seq")),0);
        check(song==(frame<12?0:1),"Wrong home/garage/map music");
        auto expected=reference->render(unsigned(pcm.size()/2));check(std::equal(pcm.begin(),pcm.end(),expected.begin()),"Simulation menu PCM discontinuity");
        ++music_frames;for(auto sample:pcm)music_energy+=std::abs(int(sample));
    };
    Bytes state(46048);SimulationState game(state);game.enter();options.game=&game;
    CarDatabase database{std::filesystem::path(argv[1])};game.buy_car(database,1,0,100);
    TitleAssets title(argv[1]);TitleOptions title_options;title_options.fast=true;title_options.max_frames=10;
    title_options.before_frame=[](unsigned f){if(f==2 || f==3)key(SDL_SCANCODE_DOWN,f==2);if(f==4)key(SDL_SCANCODE_X,true);};
    check(run_title(platform,title,title_options)==TitleAction::Simulation,"Title did not select Simulation");key(SDL_SCANCODE_X,false);platform.poll();
    options.initial_page="home.htm";options.fast=true;options.max_frames=16;unsigned commands=0;
    std::filesystem::create_directories(argv[2]);
    options.command=[&](std::string_view command){if(command=="LIST_MODE2"){++commands;return true;}return false;};
    options.garage_car=[&](unsigned selected){check(selected==0,"Garage confirmed wrong car");++commands;};
    options.before_frame=[](unsigned f){
        if(f==2 || f==3)key(SDL_SCANCODE_LEFT,f==2);
        if(f==6 || f==7)key(SDL_SCANCODE_RIGHT,f==6);
        if(f==4 || f==5 || f==8 || f==9)key(SDL_SCANCODE_X,f==4 || f==8);
        if(f==10 || f==11 || f==12 || f==13)key(SDL_SCANCODE_V,f==10 || f==12);
    };
    options.observe=[&](unsigned f,std::string_view name,const SimulationNavigation& nav,const Image& image){
        check(image.width==640 && image.height==480,"Native Simulation menu resolution");
        if(f==1)check(name=="home.htm","Initial home");
        if(f==1){unsigned yellow=0;for(int y=412;y<436;++y)for(int x=236;x<310;++x){auto p=image.pixels[y*640+x];if((p&0xffffff)==0xffff00)++yellow;}check(yellow>40,"Live credit amount missing");}
        if(f==1){unsigned day=0,car=0;for(int y=412;y<436;++y){for(int x=24;x<112;++x)if((image.pixels[y*640+x]&0xffffff)==0xffffff)++day;for(int x=400;x<620;++x)if((image.pixels[y*640+x]&0xffffff)==0xffffff)++car;}check(day>20 && car>20,"Day/current car footer missing");}
        if(f==4 || f==8)check(name=="garage.htm","Home-to-garage transition");
        if(f==10)check(name=="home.htm","Garage back page");
        if(f==12)check(name=="map.htm","Home back page");
        if(f==1 || f==4 || f==12)platform.save_frame(std::filesystem::path(argv[2])/(std::string(name)+"-screen.bmp"));
    };
    check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit,"Screen lifecycle");
    check(commands==1 && platform.queued_audio_frames()==0,"Command dispatch/audio cleanup");
    check(music_frames==16 && music_energy>0 && platform.queued_music_frames()==0,"Simulation music output/cleanup");
    check(effect_frames==16 && effect_calls>0 && effect_energy>0,"Simulation effect output missing");effects_reference.clear();
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Simulation controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");auto* stick=SDL_OpenJoystick(id);check(stick!=nullptr,"Open controller");platform.poll();commands=0;
    options.before_frame=[&](unsigned f){
        SDL_SetJoystickVirtualAxis(stick,SDL_GAMEPAD_AXIS_LEFTX,f==2?-32000:f==6?32000:0);
        SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_SOUTH,f==4 || f==8);
        SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_NORTH,f==10 || f==12);SDL_UpdateJoysticks();
    };
    check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit && commands==1,"Analog controller navigation");
    SDL_CloseJoystick(stick);SDL_DetachVirtualJoystick(id);platform.poll();
    effects_reference.clear();
    options.observe={};options.before_frame=[](unsigned f){if(f==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::Closed && platform.queued_audio_frames()==0,"Window close cleanup");
    std::cout<<"PASS: SDL native 640x480 Home -> Garage -> Home -> Map, keyboard confirm/back, list command callback, original cursor icon and audio cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
