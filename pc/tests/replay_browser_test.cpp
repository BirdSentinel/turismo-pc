#include "replay_browser.hpp"
#include "replay_input.hpp"
#include "title.hpp"
#include "menu_audio.hpp"
#include <iostream>
#include <fstream>
#include <stdexcept>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <unistd.h>
#endif
namespace { unsigned long current_process_id(){
#ifdef _WIN32
    return GetCurrentProcessId();
#else
    return static_cast<unsigned long>(getpid());
#endif
} }
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;SDL_PushEvent(&event);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and output");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    SystemData system(argv[1]);Platform platform;ReplayInput stream;PlayerPad pad{};pad.connected=1;pad.buttons=4;
    stream.record(pad);stream.record(pad);stream.finish();RaceReplay recording{resolve_race(system,{}),123,stream.bytes()};
    auto directory=std::filesystem::path(argv[2])/("browser-"+std::to_string(current_process_id()));
    ReplayBrowserOptions options;options.fast=true;options.max_frames=30;
    options.before_frame=[](unsigned f){if(f==2)key(SDL_SCANCODE_X,true);};
    auto saved=run_replay_browser(platform,argv[1],directory,&recording,options);
    check(saved.action==ReplayBrowserAction::Saved && read_replay_file(saved.path,system).opponent_seed==123,"New replay save");
    key(SDL_SCANCODE_X,false);platform.poll();recording.opponent_seed=456;
    options.before_frame=[&](unsigned f){
        if(f==1 || f==9)key(SDL_SCANCODE_DOWN,true);if(f==2 || f==10)key(SDL_SCANCODE_DOWN,false);
        if(f==3 || f==5 || f==7 || f==11)key(SDL_SCANCODE_X,true);if(f==4 || f==6 || f==8)key(SDL_SCANCODE_X,false);
        if(f==6)check(read_replay_file(saved.path,system).opponent_seed==123,"Cancelled overwrite modified file");};
    unsigned confirmations=0;options.observe=[&](unsigned f,unsigned,bool confirm,const Image& image){
        check(image.width==320 && image.height==240,"Replay browser native resolution");if(confirm)++confirmations;
        if(f==3)platform.save_frame(std::filesystem::path(argv[2])/"replay-overwrite.bmp");};
    auto replaced=run_replay_browser(platform,argv[1],directory,&recording,options);
    check(replaced.action==ReplayBrowserAction::Saved && confirmations>0 && read_replay_file(saved.path,system).opponent_seed==456,"Confirmed overwrite");
    key(SDL_SCANCODE_X,false);platform.poll();
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Replay browser controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");platform.poll();auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open controller");
    options.observe={};options.before_frame=[&](unsigned f){if(f==2){SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();}};
    auto loaded=run_replay_browser(platform,argv[1],directory,nullptr,options);
    check(loaded.action==ReplayBrowserAction::Loaded && loaded.replay->opponent_seed==456,"Controller replay load");
    SDL_CloseJoystick(joystick);SDL_DetachVirtualJoystick(id);platform.poll();
    ArcadeRaceSelection tt;tt.mode=1;auto tt_request=resolve_race(system,tt);
    options.ghost_course=tt_request.course_id;
    options.before_frame=[](unsigned f){if(f==2)key(SDL_SCANCODE_X,true);if(f==3)key(SDL_SCANCODE_X,false);
        if(f==5 || f==7)key(SDL_SCANCODE_V,true);if(f==6)key(SDL_SCANCODE_V,false);};
    check(run_replay_browser(platform,argv[1],directory,nullptr,options).action==ReplayBrowserAction::Back,"Non-Time-Attack ghost accepted");
    key(SDL_SCANCODE_V,false);platform.poll();recording.request=tt_request;write_replay_file(saved.path,recording,system);
    check(run_replay_browser(platform,argv[1],directory,nullptr,options).action==ReplayBrowserAction::Back,"Incomplete ghost accepted");
    key(SDL_SCANCODE_V,false);platform.poll();recording.total_ms=123456;write_replay_file(saved.path,recording,system);
    loaded=run_replay_browser(platform,argv[1],directory,nullptr,options);
    check(loaded.action==ReplayBrowserAction::Loaded && loaded.replay->total_ms==123456,"Completed ghost load");
    key(SDL_SCANCODE_X,false);platform.poll();options.simulation_ghost=true;
    check(run_replay_browser(platform,argv[1],directory,nullptr,options).action==ReplayBrowserAction::Back,"Arcade ghost accepted as Simulation");
    key(SDL_SCANCODE_V,false);platform.poll();CarDatabase database{std::filesystem::path(argv[1])};auto car=database.settings("tstln",0);
    recording.garage_settings=car;recording.request=resolve_simulation_time_trial(system,database,car,0);options.ghost_course=recording.request.course_id;write_replay_file(saved.path,recording,system);
    loaded=run_replay_browser(platform,argv[1],directory,nullptr,options);
    check(loaded.action==ReplayBrowserAction::Loaded && loaded.replay->garage_settings==car,"Completed Simulation ghost load");
    key(SDL_SCANCODE_X,false);platform.poll();options.simulation_ghost=false;
    check(run_replay_browser(platform,argv[1],directory,nullptr,options).action==ReplayBrowserAction::Back,"Simulation ghost accepted as Arcade");
    key(SDL_SCANCODE_V,false);platform.poll();
    key(SDL_SCANCODE_X,false);platform.poll();options.ghost_course.reset();
    {std::ofstream broken(saved.path,std::ios::binary|std::ios::trunc);broken<<"broken";}
    options.before_frame=[](unsigned f){if(f==2)key(SDL_SCANCODE_X,true);if(f==3)key(SDL_SCANCODE_X,false);
        if(f==5 || f==7)key(SDL_SCANCODE_V,true);if(f==6)key(SDL_SCANCODE_V,false);};
    check(run_replay_browser(platform,argv[1],directory,nullptr,options).action==ReplayBrowserAction::Back,"Corrupt replay recovery");
    check(platform.queued_audio_frames()==0,"Browser leaked audio");
    key(SDL_SCANCODE_V,false);platform.poll();
    id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach delete controller");platform.poll();joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open delete controller");
    for(bool controller:{false,true})for(bool save_mode:{false,true}){
        auto folder=directory/(std::string(controller?"pad":"keys")+(save_mode?"-save":"-load"));std::filesystem::create_directories(folder);
        // Deletion also works for an unreadable Battle recording, without
        // interpreting it as an ordinary race or touching unrelated files.
        auto target=folder/(save_mode?"Target.gtr":"Target.gtb");
        std::filesystem::copy_file(saved.path,target);auto unrelated=folder/"Keep.txt";
        {std::ofstream keep(unrelated);keep<<"preserve";}
        auto button=[&](SDL_Scancode code,SDL_GamepadButton pad_button,bool down){
            if(controller){SDL_SetJoystickVirtualButton(joystick,pad_button,down);SDL_UpdateJoysticks();}else key(code,down);
        };
        options.observe=[&](unsigned f,unsigned,bool confirm,const Image&){
            if(f==3){check(confirm,"Delete confirmation not opened");if(!controller&&!save_mode)platform.save_frame(std::filesystem::path(argv[2])/"replay-delete.bmp");}
            if(f==5)check(!confirm && std::filesystem::exists(target),"Default cancel deleted replay");
            if(f==11)check(!confirm && !std::filesystem::exists(target),"Confirmed delete did not refresh list");
        };
        options.before_frame=[&](unsigned f){
            if(save_mode && f<=2)button(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==1);
            if(f==3 || f==12){button(SDL_SCANCODE_Q,SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,f==3);button(SDL_SCANCODE_E,SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,f==3);}
            if(f==3 || f==5 || f==7 || f==11)button(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,true);
            if(f==4 || f==6 || f==8 || f==12)button(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,false);
            if(f==9 || f==10)button(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==9);
            if(f==13)button(SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,true);
        };
        check(run_replay_browser(platform,argv[1],folder,save_mode?&recording:nullptr,options).action==ReplayBrowserAction::Back,"Delete browser return");
        button(SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,false);platform.poll();
        check(read_file(unrelated)==Bytes({'p','r','e','s','e','r','v','e'}),"Delete changed unrelated file");
        check(platform.queued_audio_frames()==0,"Delete browser leaked audio");std::filesystem::remove(unrelated);std::filesystem::remove(folder);
    }
    for(bool controller:{false,true})for(bool save_mode:{false,true})for(bool collision:{false,true}){
        auto folder=directory/"rename";std::filesystem::create_directories(folder);
        auto source=folder/(save_mode?"Target.gtr":"Target.gtb"),destination=folder/(save_mode?"Targe.gtr":"Targe.gtb");
        std::filesystem::copy_file(saved.path,source);auto original=read_file(source);
        auto button=[&](SDL_Scancode code,SDL_GamepadButton pad_button,bool down){
            if(controller){SDL_SetJoystickVirtualButton(joystick,pad_button,down);SDL_UpdateJoysticks();}else key(code,down);
        };
        options.observe=[&](unsigned f,unsigned,bool,const Image&){
            if(f==5)check(read_file(source)==original && !std::filesystem::exists(destination),"Cancelled rename changed file");
            if(f==7 && !controller && !save_mode && !collision)platform.save_frame(std::filesystem::path(argv[2])/"replay-rename.bmp");
            if(f==11){
                check(std::filesystem::exists(source)==collision,"Rename source handling");
                check(read_file(destination)==(collision?Bytes({'k','e','e','p'}):original),"Rename changed content or overwrote destination");
            }
        };
        options.before_frame=[&](unsigned f){
            if(save_mode && f<=2)button(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==1);
            if(f==3 || f==7 || f==9)button(SDL_SCANCODE_Z,SDL_GAMEPAD_BUTTON_WEST,true);
            if(f==4 || f==8 || f==10)button(SDL_SCANCODE_Z,SDL_GAMEPAD_BUTTON_WEST,false);
            if(f==5 || f==13 || f==15 || f==17)button(SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,true);
            if(f==6 || f==14 || f==16)button(SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,false);
            if(f==10 && collision){std::ofstream keep(destination);keep<<"keep";}
            if(f==11 || f==12)button(SDL_SCANCODE_RETURN,SDL_GAMEPAD_BUTTON_START,f==11);
        };
        check(run_replay_browser(platform,argv[1],folder,save_mode?&recording:nullptr,options).action==ReplayBrowserAction::Back,"Rename browser return");
        button(SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,false);platform.poll();
        if(collision){check(read_file(source)==original,"Collision damaged source");std::filesystem::remove(source);}
        std::filesystem::remove(destination);std::filesystem::remove(folder);
        check(platform.queued_audio_frames()==0,"Rename browser leaked audio");
    }
    SDL_CloseJoystick(joystick);SDL_DetachVirtualJoystick(id);platform.poll();
    auto paged=directory/"paged";std::filesystem::create_directories(paged);
    for(unsigned i=0;i<9;++i)write_replay_file(paged/("Page"+std::to_string(i)+".gtr"),recording,system);
    options.observe={};options.before_frame=[&](unsigned f){
        if(f<=16)key(SDL_SCANCODE_DOWN,(f&1)!=0);
        if(f==17 || f==19 || f==23 || f==25)key(SDL_SCANCODE_X,true);
        if(f==18 || f==20 || f==24)key(SDL_SCANCODE_X,false);
        if(f==19 || f==24){key(SDL_SCANCODE_Q,f==19);key(SDL_SCANCODE_E,f==19);}
        if(f==21 || f==22)key(SDL_SCANCODE_DOWN,f==21);
    };
    auto after_delete=run_replay_browser(platform,argv[1],paged,nullptr,options);
    check(after_delete.action==ReplayBrowserAction::Loaded && after_delete.path==paged/"Page0.gtr","Deleting last page did not return to first page");
    check(!std::filesystem::exists(paged/"Page8.gtr"),"Last-page replay not deleted");
    key(SDL_SCANCODE_X,false);platform.poll();
    for(unsigned i=0;i<8;++i){auto path=paged/("Page"+std::to_string(i)+".gtr");check(read_replay_file(path,system).opponent_seed==456,"Sibling replay changed");std::filesystem::remove(path);}
    for(auto invalid:{"CONx","..x"," x"}){
        auto source=paged/(std::string(invalid)+".gtr");write_replay_file(source,recording,system);auto original=read_file(source);
        options.observe=[&](unsigned f,unsigned,bool,const Image&){if(f==5)check(read_file(source)==original,"Invalid rename changed source");};
        options.before_frame=[](unsigned f){
            if(f<=4)key(SDL_SCANCODE_Z,(f&1)!=0);
            if(f==5 || f==6)key(SDL_SCANCODE_RETURN,f==5);
            if(f==7 || f==9 || f==11)key(SDL_SCANCODE_V,true);
            if(f==8 || f==10)key(SDL_SCANCODE_V,false);
        };
        check(run_replay_browser(platform,argv[1],paged,nullptr,options).action==ReplayBrowserAction::Back,"Invalid rename recovery");
        check(read_file(source)==original,"Invalid rename damaged recording");std::filesystem::remove(source);key(SDL_SCANCODE_V,false);platform.poll();
    }
    // The title's confirmation and the browser's cancel sound must survive
    // both handoffs through the same mixer, including its fractional clock.
    TitleAssets title(argv[1]);MenuAudio shared_audio(title.sounds,10922),reference(title.sounds,10922);
    unsigned audio_frames=0;std::uint64_t audio_energy=0;
    auto play=[&](unsigned id){reference.play(id);};
    auto verify_audio=[&](unsigned,std::span<const std::int16_t> pcm){auto expected=reference.frame();check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Title/replay browser audio discontinuity");++audio_frames;for(auto value:pcm)audio_energy+=std::abs(int(value));};
    TitleOptions entry;entry.fast=true;entry.max_frames=8;entry.audio=&shared_audio;entry.play_sound=play;entry.observe_audio=verify_audio;
    entry.before_frame=[](unsigned f){if(f==2 || f==3)key(SDL_SCANCODE_RIGHT,f==2);if(f==4)key(SDL_SCANCODE_RETURN,true);};
    check(run_title(platform,title,entry)==TitleAction::Replay,"Title did not select Replay");key(SDL_SCANCODE_RETURN,false);platform.poll();
    ReplayBrowserOptions child;child.fast=true;child.max_frames=8;child.audio=&shared_audio;child.play_sound=play;child.observe_audio=verify_audio;
    child.before_frame=[](unsigned f){if(f==2)key(SDL_SCANCODE_V,true);};
    check(run_replay_browser(platform,argv[1],directory,nullptr,child).action==ReplayBrowserAction::Back,"Borrowed replay browser cancel");
    key(SDL_SCANCODE_V,false);platform.poll();entry.before_frame={};entry.max_frames=3;
    check(run_title(platform,title,entry)==TitleAction::FrameLimit,"Replay browser return to title");
    check(audio_frames==9 && audio_energy>0,"Title/replay browser audio coverage");shared_audio.clear();platform.clear_audio();
    check(platform.queued_audio_frames()==0,"Replay browser owner cleanup");
    std::filesystem::remove(paged);std::filesystem::remove(saved.path);std::filesystem::remove(directory);
    std::cout<<"PASS: save/overwrite/load/corrupt recovery; keyboard and controller delete/cancel in save/load modes, unrelated-file preservation and last-page refresh\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
