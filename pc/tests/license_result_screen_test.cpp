#include "license_result_screen.hpp"
#include "xa_player.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Result input");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;std::filesystem::create_directories(argv[2]);
    for(unsigned medal=1;medal<=3;++medal){LicenseResultMenu menu(argv[1],medal,0,medal-1,0,medal==3?5:1);LicenseResultScreenOptions options;options.fast=true;options.max_frames=250;
        unsigned seen=0;key(SDL_SCANCODE_X,true);platform.poll();
        SystemData system(argv[1]);XaMusicPlayer reference(std::filesystem::path(argv[1])/"MUSIC.XA",system.music_tracks);
        check(menu.music_track()==19,"US medals must request gold music");reference.play(19,true);unsigned remainder=0,music_frames=0;
        options.observe_music=[&](unsigned,std::span<const std::int16_t> pcm){
            remainder+=44100*1001;auto expected=reference.render(remainder/60000);remainder%=60000;
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"License result music/cadence mismatch");++music_frames;
        };
        options.before_frame=[](unsigned f){key(SDL_SCANCODE_X,f<100 || f==245);};
        options.observe=[&](unsigned f,const LicenseResultState& state,const Image& image){seen=f;check(image.width==320 && image.height==240,"Medal native resolution");
            if(f==120 || f==200 || f==240){unsigned visible=0;for(unsigned y=90;y<190;++y)for(unsigned x=70;x<250;++x)if(image.pixels[y*320+x]&0xffffff)++visible;
                check(visible>100,"Medal model invisible");
                if(f==200){std::set<unsigned> shades;for(unsigned y=100;y<190;++y)for(unsigned x=70;x<250;++x){auto pixel=image.pixels[y*320+x]&0xffffff;if(pixel)shades.insert(pixel);}check(shades.size()>8,"Medal reflection collapsed to flat silhouette");}
                platform.save_frame(std::filesystem::path(argv[2])/("medal-"+std::to_string(medal)+"-"+std::to_string(f)+".bmp"));}
        };
        auto result=run_license_result_screen(platform,argv[1],menu,options);
        check(result.status==PrizeScreenStatus::Destination && result.destination==LicenseResultDestination::NameEntry && seen==245 && platform.queued_audio_frames()==0,"Medal input gate/destination/audio");
        menu.begin_license_award();options.max_frames=170;
        check(music_frames==245 && platform.queued_music_frames()==0,"Medal music count/cleanup");
        check(menu.music_track()==15,"License acquired original song");reference.play(15,true);remainder=0;music_frames=0;
        options.before_frame=[](unsigned f){key(SDL_SCANCODE_X,f<130 || f==160);};
        options.observe=[&](unsigned f,const LicenseResultState&,const Image& image){seen=f;if(f==150){unsigned visible=0;for(unsigned y=90;y<190;++y)for(unsigned x=40;x<280;++x)if(image.pixels[y*320+x]&0xffffff)++visible;check(visible>500,"License card missing");platform.save_frame(std::filesystem::path(argv[2])/("acquired-"+std::to_string(medal-1)+".bmp"));}};
        result=run_license_result_screen(platform,argv[1],menu,options);
        check(result.status==PrizeScreenStatus::Destination && result.destination==(medal==3?LicenseResultDestination::CarAward:LicenseResultDestination::Session) && seen==160 && platform.queued_audio_frames()==0,"Acquisition held confirm/routing/audio");
        check(music_frames==160 && platform.queued_music_frames()==0,"Acquired music count/cleanup");
        key(SDL_SCANCODE_X,false);platform.poll();
    }
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="License acquired controller";
    auto device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach acquired controller");platform.poll();auto* stick=SDL_OpenJoystick(device);check(stick,"Open acquired controller");
    auto button=[&](bool down){check(SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_SOUTH,down),"Acquired controller input");SDL_UpdateJoysticks();};
    button(true);platform.poll();LicenseResultMenu controller(argv[1],1,-1,0,7,1);controller.begin_license_award();
    LicenseResultScreenOptions pad;pad.fast=true;pad.max_frames=160;unsigned pad_frames=0;
    pad.before_frame=[&](unsigned f){button(f<130 || f==150);};pad.observe=[&](unsigned f,const LicenseResultState&,const Image&){pad_frames=f;};
    auto pad_result=run_license_result_screen(platform,argv[1],controller,pad);check(pad_result.destination==LicenseResultDestination::Session && pad_frames==150 && platform.queued_audio_frames()==0,"Acquired virtual controller held-confirm/audio");
    button(false);SDL_CloseJoystick(stick);check(SDL_DetachVirtualJoystick(device),"Detach acquired controller");platform.poll();
    LicenseResultMenu failure(argv[1],0,-1,0,0,0);check(run_license_result_screen(platform,argv[1],failure).destination==LicenseResultDestination::Session,"Failure rendered medal");
    std::cout<<"PASS: three original medal model palettes, animated result rendering, held confirmation and name routing\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
