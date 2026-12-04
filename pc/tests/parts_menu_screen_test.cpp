#include "parts_menu_screen.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
SDL_Joystick* pad=nullptr;
void key(SDL_Scancode code,SDL_GamepadButton button,bool down){if(pad){check(SDL_SetJoystickVirtualButton(pad,button,down),"Set button");SDL_UpdateJoysticks();}else{SDL_Event e{};e.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;e.key.scancode=code;e.key.down=down;check(SDL_PushEvent(&e),"Push key");}}
int main(int argc,char** argv){try{check(argc==2,"Need data");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;CarDatabase db{std::filesystem::path(argv[1])};Bytes state(46048);SimulationState inventory(state);inventory.enter();std::fill_n(state.begin()+10092,1064,255);auto before=state;
    auto confirm=[](bool down){key(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,down);};auto cancel=[](bool down){key(SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,down);};auto down=[](bool value){key(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,value);};
    for(bool controller:{false,true}){SDL_JoystickID device=0;if(controller){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Parts group controller";device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach controller");platform.poll();pad=SDL_OpenJoystick(device);check(pad!=nullptr,"Open controller");}
        for(bool apply:{false,true}){auto car=db.settings("tspnn",0),original=car,expected=car;check(fit_owned_part(db,inventory,expected,33,3),"Missing suspension fixture");unsigned lists=0;
            PartsMenuOptions options;options.fast=options.list.fast=true;options.max_frames=20;options.list.max_frames=15;
            InstrumentSoundBank sounds(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(0));
            MenuAudio reference(sounds,0x1999);unsigned parent_audio=0,child_audio=0;bool retained_tail=false;
            RaceMusic music(argv[1]),music_reference(argv[1]);music.request(16,true);music_reference.request(16,true);options.shared_music=&music;
            unsigned music_buffers=0;std::uint64_t music_energy=0;
            options.observe_music=options.list.observe_music=[&](unsigned,std::span<const std::int16_t> pcm){auto expected=music_reference.render(unsigned(pcm.size()/2));
                check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Parts/list music skipped or restarted");
                for(auto sample:pcm)music_energy+=std::abs(int(sample));++music_buffers;};
            options.play_sound=options.list.play_sound=[&](unsigned id){reference.play(id);};
            auto compare_audio=[&](bool child,unsigned f,std::span<const std::int16_t> pcm){
                auto expected=reference.frame();
                check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Parts parent/child effect, reverb or sample-clock handoff differs");
                if(child){++child_audio;if(f==1)retained_tail=std::any_of(pcm.begin(),pcm.end(),[](auto n){return n!=0;});}
                else ++parent_audio;
            };
            options.observe_audio=[&](unsigned f,std::span<const std::int16_t> pcm){compare_audio(false,f,pcm);};
            options.list.observe_audio=[&](unsigned f,std::span<const std::int16_t> pcm){compare_audio(true,f,pcm);};
            confirm(true);platform.poll();options.before_frame=[&](unsigned f){if(f==2 || f==4)confirm(false);if(f==3 || f==11)confirm(true);
                if(f>=5 && f<=10)down(f%2==1);if(f==12){confirm(false);cancel(false);}if(f==13 || f==14)cancel(f==13);if(f==15)key(SDL_SCANCODE_Q,SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,true);};
            options.list.before_frame=[&](unsigned f){if(f==1)++lists;if(f==2)confirm(false);if(f>=3 && f<=8)down(f%2==1);if(f==10){if(apply)confirm(true);else cancel(true);}};
            options.list.observe=[&](unsigned f,unsigned selected,std::span<const OwnedPartChoice>,const Image& image){check(image.width==320 && image.height==240,"List resolution");if(f==1)check(selected==0 && car==original,"Held parent confirm installed stock");if(f<10)check(car==original,"Preview modified car");};
            options.observe=[&](unsigned f,const PartsNavigation& nav,const Image& image){check(image.width==320 && image.height==240,"Group resolution");if(f==1)check(!nav.in_page(),"Held entry confirmed group");if(f==12){check(nav.in_page() && nav.selected()==3 && nav.category()==33,"Return lost selected category");check(car==(apply?expected:original),"List apply/cancel not reflected in parent");}};
            check(run_parts_menu(platform,argv[1],inventory,car,options)==PartsMenuResult::Setup && lists==1,"Group/list/return/setup route");
            check(parent_audio==15 && child_audio==10 && retained_tail,"Parts transition did not carry audible parent tail through child");
            check(music_buffers==25 && music_energy>0,"Parts/list music coverage");
            check(state==before && platform.queued_audio_frames()==0,"Parts session modified save or leaked audio");key(SDL_SCANCODE_Q,SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,false);platform.poll();
            if(!apply){reference.clear();options.list.before_frame={};options.list.max_frames=1;options.list.observe={};options.observe={};
                check(run_parts_menu(platform,argv[1],inventory,car,options)==PartsMenuResult::FrameLimit && car==original,"Child frame limit not propagated safely");confirm(false);platform.poll();}
        }
        if(controller){SDL_CloseJoystick(pad);pad=nullptr;check(SDL_DetachVirtualJoystick(device),"Detach controller");platform.poll();}
    }
    std::cout<<"PASS: keyboard/gamepad parts group-list-Apply/Cancel-return-Setup flows, held-button isolation, same-row return, child frame-limit propagation and save/audio isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
