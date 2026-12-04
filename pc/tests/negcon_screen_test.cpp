#include "negcon_screen.hpp"
#include "save_game.hpp"
#include "options_screen.hpp"
#include "menu_audio.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key event");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;ControllerProfiles profiles;Bytes saved(46048);profiles.commit(saved);
    auto other=profiles.profile(1);std::vector<std::uint8_t> untouched(other.begin(),other.end());
    NegconScreenOptions options;options.fast=true;options.max_frames=50;
    check(run_negcon_screen(platform,argv[1],profiles,0,options)==NegconScreenAction::Unavailable,"Missing device entered calibration");
    std::array<std::uint8_t,4> axes{40,0,0,0};bool connected=true;unsigned changes=0,seen=0;
    options.axes=[&](unsigned player)->std::optional<std::array<std::uint8_t,4>>{check(player==0,"Wrong adapter slot");if(!connected)return {};return axes;};
    options.changed=[&](const ControllerProfiles& value){++changes;value.commit(saved);};
    // Holding R1 while entering must not capture an endpoint.
    key(SDL_SCANCODE_E,true);platform.poll();
    options.before_frame=[&](unsigned frame){
        if(frame==2 || frame==4 || frame==6)key(SDL_SCANCODE_E,false);
        if(frame==3 || frame==5)key(SDL_SCANCODE_E,true);
        if(frame==5)axes[0]=210;
        if(frame==6 || frame==7)key(SDL_SCANCODE_RIGHT,frame==6);
        if(frame==7)key(SDL_SCANCODE_DOWN,true);
        if(frame==23)key(SDL_SCANCODE_DOWN,false);
        if(frame>=24 && frame<=32)key(SDL_SCANCODE_DOWN,frame%2==0);
        if(frame==33)key(SDL_SCANCODE_DOWN,false);
        if(frame==34)key(SDL_SCANCODE_X,true);
    };
    std::filesystem::create_directories(argv[2]);
    options.observe=[&](unsigned frame,const NegconCalibration& calibration,const Image& image){
        ++seen;check(image.width==320 && image.height==240,"Native calibration resolution");
        if(frame==1)check(calibration.phase()==0,"Held R1 captured on entry");
        if(frame==3)check(calibration.phase()==1,"First endpoint not captured");
        if(frame==5){check(calibration.phase()==2,"Second endpoint not captured");platform.save_frame(std::filesystem::path(argv[2])/"negcon-screen.bmp");}
        if(frame==22)check(calibration.row()==2,"15/5 held-button repeat");
        if(frame==33)check(calibration.row()==7,"Exit row navigation");
    };
    check(run_negcon_screen(platform,argv[1],profiles,0,options)==NegconScreenAction::Back,"Calibration did not exit");
    check(changes>0 && seen==33 && platform.queued_audio_frames()==0,"Calibration persistence/render/audio cleanup");
    auto packed=pack_game_save(saved);Bytes loaded(46048);unpack_game_save(loaded,packed);ControllerProfiles restored(loaded);
    check(std::equal(profiles.profile(0).begin(),profiles.profile(0).end(),restored.profile(0).begin()),"Calibration save roundtrip");
    check(std::equal(untouched.begin(),untouched.end(),profiles.profile(1).begin()),"Other player profile changed");
    key(SDL_SCANCODE_X,false);platform.poll();options.observe={};
    options.before_frame=[&](unsigned frame){if(frame==2)connected=false;};
    check(run_negcon_screen(platform,argv[1],profiles,0,options)==NegconScreenAction::Back,"Disconnect did not close calibration");
    connected=true;options.before_frame={};options.max_frames=2;
    check(run_negcon_screen(platform,argv[1],profiles,0,options)==NegconScreenAction::FrameLimit,"Frame limit");
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Calibration input";
    auto first_id=SDL_AttachVirtualJoystick(&desc);check(first_id,"Attach first controller");
    auto* first=SDL_OpenJoystick(first_id);check(first,"Open first controller");platform.poll();
    options.max_frames=10;
    options.before_frame=[&](unsigned frame){
        SDL_SetJoystickVirtualButton(first,SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,frame==2);
        SDL_SetJoystickVirtualButton(first,SDL_GAMEPAD_BUTTON_NORTH,frame==4);SDL_UpdateJoysticks();
    };
    options.observe=[](unsigned frame,const NegconCalibration& calibration,const Image&){if(frame==2)check(calibration.phase()==1,"Single controller moved away from player one");};
    check(run_negcon_screen(platform,argv[1],profiles,0,options)==NegconScreenAction::Back,"Single controller cancellation");
    SDL_SetJoystickVirtualButton(first,SDL_GAMEPAD_BUTTON_NORTH,false);SDL_UpdateJoysticks();platform.poll();
    auto second_id=SDL_AttachVirtualJoystick(&desc);check(second_id,"Attach second controller");
    auto* second=SDL_OpenJoystick(second_id);check(second,"Open second controller");platform.poll();
    options.max_frames=15;axes[0]=50;
    options.axes=[&](unsigned player)->std::optional<std::array<std::uint8_t,4>>{check(player==1,"Second player channel routing");return axes;};
    options.before_frame=[&](unsigned frame){
        // P1 must not capture P2 endpoints, but may cancel P2's page.
        SDL_SetJoystickVirtualButton(first,SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,frame==2);
        SDL_SetJoystickVirtualButton(second,SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,frame==4);
        SDL_SetJoystickVirtualButton(first,SDL_GAMEPAD_BUTTON_NORTH,frame==6);SDL_UpdateJoysticks();
    };
    options.observe=[](unsigned frame,const NegconCalibration& calibration,const Image&){
        if(frame==2)check(calibration.phase()==0,"Other player captured endpoint");
        if(frame==4)check(calibration.phase()==1,"Selected player's controller capture");
    };
    check(run_negcon_screen(platform,argv[1],profiles,1,options)==NegconScreenAction::Back,"Secondary controller cancellation");
    SDL_CloseJoystick(first);SDL_CloseJoystick(second);SDL_DetachVirtualJoystick(first_id);SDL_DetachVirtualJoystick(second_id);platform.poll();
    GameOptions settings(saved);OptionsScreenOptions menu;menu.fast=true;menu.max_frames=25;unsigned persisted=0,calibration_frames=0;
    MenuAudio audio_reference(InstrumentSoundBank(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(0)),10922);
    unsigned parent_audio_frames=0,child_audio_frames=0;std::uint64_t audio_energy=0;
    auto play=[&](unsigned id){audio_reference.play(id);};
    auto verify_audio=[&](std::span<const std::int16_t> pcm){auto expected=audio_reference.frame();check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Calibration handoff lost sound phase or release tails");for(auto value:pcm)audio_energy+=std::abs(int(value));};
    menu.play_sound=play;menu.calibration.play_sound=play;
    menu.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){verify_audio(pcm);++parent_audio_frames;};
    menu.calibration.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){verify_audio(pcm);++child_audio_frames;};
    menu.changed=[&](const GameOptions& value){++persisted;value.commit(saved);};
    SDL_Scancode last=SDL_SCANCODE_UNKNOWN;
    menu.before_frame=[&](unsigned frame){
        if(last!=SDL_SCANCODE_UNKNOWN)key(last,false);last=SDL_SCANCODE_UNKNOWN;
        if(frame==2 || frame==4)last=SDL_SCANCODE_RIGHT;
        if(frame==6 || frame==14)last=SDL_SCANCODE_X;
        if(frame==8 || frame==10)last=SDL_SCANCODE_LEFT;
        if(frame==12)last=SDL_SCANCODE_UP;
        if(frame==16 || frame==18)last=SDL_SCANCODE_V;
        if(last!=SDL_SCANCODE_UNKNOWN)key(last,true);
    };
    menu.calibration.axes=[&](unsigned player)->std::optional<std::array<std::uint8_t,4>>{check(player==0,"Options selected wrong profile");return axes;};
    menu.calibration.max_frames=20;
    menu.calibration.before_frame=[&](unsigned frame){
        if(frame==1)key(SDL_SCANCODE_X,false);
        if(frame==2 || frame==3 || frame==4 || frame==5)key(SDL_SCANCODE_E,frame%2==0);
        axes[0]=frame<4?40:210;
        if(frame==6 || frame==7)key(SDL_SCANCODE_RIGHT,frame==6);
        if(frame==8 || frame==9)key(SDL_SCANCODE_UP,frame==8);
        if(frame==10)key(SDL_SCANCODE_X,true);
    };
    menu.calibration.observe=[&](unsigned,const NegconCalibration&,const Image&){++calibration_frames;};
    menu.observe=[&](unsigned frame,unsigned page,unsigned row,bool editing,const Image&){
        if(frame==13){check(page==2 && row==11 && editing,"Options calibration row");platform.save_frame(std::filesystem::path(argv[2])/"options-negcon.bmp");}
        if(frame==15)check(page==2 && row==11 && editing,"Calibration return to same menu");
    };
    check(run_options_screen(platform,argv[1],settings,menu)==OptionsAction::Back,"Options calibration roundtrip");
    check(persisted==1 && calibration_frames==9 && GameOptions(saved).controllers.profile(0)[19]==settings.controllers.profile(0)[19],"Options calibration save notification");
    check(parent_audio_frames>10 && child_audio_frames==9 && audio_energy>0 && platform.queued_audio_frames()==0,"Calibration audio coverage/cleanup");
    audio_reference.clear();
    key(SDL_SCANCODE_V,false);platform.poll();
    // P2 neGcon bindings are independently editable even without an adapter.
    menu.calibration={};menu.observe={};menu.max_frames=40;last=SDL_SCANCODE_UNKNOWN;
    menu.before_frame=[&](unsigned frame){
        if(last!=SDL_SCANCODE_UNKNOWN)key(last,false);last=SDL_SCANCODE_UNKNOWN;
        if(frame==2 || frame==4)last=SDL_SCANCODE_RIGHT;
        if(frame==6 || frame==16 || frame==28)last=SDL_SCANCODE_X;
        if(frame==8)last=SDL_SCANCODE_LEFT;
        if(frame==10 || frame==12 || frame==14)last=SDL_SCANCODE_DOWN;
        if(frame==18)last=SDL_SCANCODE_C;
        if(frame==20 || frame==22 || frame==24 || frame==26)last=SDL_SCANCODE_UP;
        if(frame==30 || frame==32)last=SDL_SCANCODE_V;
        if(last!=SDL_SCANCODE_UNKNOWN)key(last,true);
    };
    check(run_options_screen(platform,argv[1],settings,menu)==OptionsAction::Back,"Unavailable calibration prevented menu exit");
    check(settings.controllers.profile(1)[13]==13 && settings.controllers.profile(1)[18]==14 && settings.controllers.profile(0)[13]==17,"Options neGcon binding swap/player isolation");
    check(GameOptions(saved).controllers.profile(1)[13]==13,"Options neGcon binding persistence");
    key(SDL_SCANCODE_V,false);platform.poll();
    options.observe={};options.axes=[&](unsigned)->std::optional<std::array<std::uint8_t,4>>{return axes;};
    options.before_frame=[](unsigned frame){if(frame==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_negcon_screen(platform,argv[1],profiles,0,options)==NegconScreenAction::Closed && platform.queued_audio_frames()==0,"Window close cleanup");
    std::cout<<"PASS: SDL keyboard endpoint capture, entry suppression, repeat/navigation, original car/gauges, saved calibration, player isolation, disconnect and close\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
