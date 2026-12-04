#include "arcade.hpp"
#include "battle_screen.hpp"
#include "battle_runner.hpp"
#include "sequence_player.hpp"
#include "menu_audio.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Arcade battle key");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;std::array<SDL_JoystickID,2> ids;std::array<SDL_Joystick*,2> sticks;
    for(unsigned i=0;i<2;++i){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
        desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;
        desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name=i?"Arcade battle P2":"Arcade battle P1";
        ids[i]=SDL_AttachVirtualJoystick(&desc);check(ids[i]!=0,"Attach controller");sticks[i]=SDL_OpenJoystick(ids[i]);check(sticks[i]!=nullptr,"Open controller");}
    platform.poll();auto button=[&](SDL_GamepadButton b,bool down){check(SDL_SetJoystickVirtualButton(sticks[1],b,down),"Player two button");SDL_UpdateJoysticks();};
    unsigned visits=0,ready=0,phase=0,handoffs=0;std::array<ArcadeRaceSelection,2> selected;
    SequencePlayer reference(SequenceBank(Archive(read_file(std::filesystem::path(argv[1])/"ARCADE.DAT")).extract(88)),InstrumentSoundBank(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(2)),10922);
    int current_sequence=-1;unsigned sequence_frames=0,child_music_frames=0;std::uint64_t sequence_energy=0;
    auto verify_sequence=[&](std::span<const std::int16_t> pcm){auto expected=reference.render(static_cast<unsigned>(pcm.size()/2));
        check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Selection sequence restarted/lost PCM across Battle handoff");
        for(auto sample:pcm)sequence_energy+=std::abs(int(sample));++sequence_frames;};
    BattleScreenOptions child;child.fast=true;child.max_frames=80;
    MenuAudio effect_reference(InstrumentSoundBank(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(0)),10922);
    unsigned effect_frames=0,child_effect_frames=0;std::uint64_t effect_energy=0;
    auto verify_effects=[&](std::span<const std::int16_t> pcm){auto expected=effect_reference.frame();check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Arcade/Battle sound phase or release tails lost");++effect_frames;for(auto value:pcm)effect_energy+=std::abs(int(value));};
    child.play_sound=[&](unsigned id){effect_reference.play(id);};
    child.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){verify_effects(pcm);++child_effect_frames;};
    child.observe_sequence=[&](unsigned,std::span<const std::int16_t> pcm){verify_sequence(pcm);++child_music_frames;};
    child.before_frame=[&](unsigned f){
        if(f==1){++visits;key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_V,false);button(SDL_GAMEPAD_BUTTON_SOUTH,false);}
        if(visits==1){
            if(f==2 || f==3)button(SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==2);
            if(f==3 || f==4)key(SDL_SCANCODE_X,f==3);
            if(f==5 || f==6)button(SDL_GAMEPAD_BUTTON_SOUTH,f==5);
            if(f==8 || f==9 || f==50 || f==51)button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT,f==8 || f==50);
            if(f==22 || f==23 || f==38 || f==39 || f==54){bool down=f==22 || f==38 || f==54;key(SDL_SCANCODE_X,down);button(SDL_GAMEPAD_BUTTON_SOUTH,down);}
        }else {
            // The original course-return animation opens transmission at AT;
            // choose MT again before confirming the second visit.
            if(f==16 || f==17)button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT,f==16);
            if(f==18){key(SDL_SCANCODE_X,true);button(SDL_GAMEPAD_BUTTON_SOUTH,true);}
        }
    };
    child.observe=[&](unsigned f,const BattleSelection& menu,const Image&){
        if(visits==2 && f==1)check(menu.player(0).selection.maker==0 && menu.player(1).selection.maker==1 && menu.player(1).selection.model==1 && menu.player(1).selection.gear==1,"Course return lost player choices");
        if((visits==1 && f==54) || (visits==2 && f==18)){ready=visits;phase=0;}
    };
    ArcadeOptions options;options.fast=true;options.max_frames=180;options.battle_options=&child;
    options.play_sound=[&](int id){effect_reference.play(unsigned(id));};
    options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){verify_effects(pcm);};
    options.observe_sequence=[&](unsigned,int id,std::span<const std::int16_t> pcm){
        if(id!=current_sequence){current_sequence=id;if(id<0)reference.stop();else reference.play(unsigned(id));}verify_sequence(pcm);};
    unsigned silent_course_frames=0;
    options.observe_music=[&](unsigned,std::span<const std::int16_t> pcm){if(visits){
        check(std::all_of(pcm.begin(),pcm.end(),[](auto sample){return sample==0;}),"Top-menu XA resumed over Battle course selection");++silent_course_frames;}};
    options.before_frame=[&](unsigned f){
        if(!ready){if(f==2 || f==3 || f==4 || f==5)key(SDL_SCANCODE_DOWN,f==2 || f==4);if(f==6)key(SDL_SCANCODE_X,true);}
        else{++phase;if(phase==1){key(SDL_SCANCODE_X,false);button(SDL_GAMEPAD_BUTTON_SOUTH,false);}
            if(ready==1 && phase==35)key(SDL_SCANCODE_V,true);
            if(ready==2){if(phase==35 || phase==36)key(SDL_SCANCODE_RIGHT,phase==35);if(phase==52)key(SDL_SCANCODE_X,true);}}
    };
    options.battle_selected=[&](const std::array<ArcadeRaceSelection,2>& value){++handoffs;selected=value;};
    options.race_selected=[](const ArcadeRaceSelection&){throw std::runtime_error("Battle entered single-player handoff");};
    auto action=run_arcade(platform,argv[1],options);
    check(action==ArcadeAction::TwoPlayer && visits==2 && handoffs==1,"Arcade to battle/course/return/race handoff");
    check(silent_course_frames>50,"Battle course music stop not exercised");
    check(sequence_frames>100 && child_music_frames==72 && sequence_energy>0 && platform.queued_music_frames()==0,"Battle sequence coverage/cleanup");
    check(effect_frames>100 && child_effect_frames==72 && effect_energy>0,"Battle menu effect coverage");
    check(selected[0].mode==2 && selected[1].mode==2 && selected[0].course==1 && selected[1].course==1,"Shared battle course");
    check(selected[0].maker==0 && selected[1].maker==1 && selected[1].model==1 && selected[1].gear==1,"Battle handoff settings");
    check(platform.queued_audio_frames()==0,"Arcade battle audio leaked");
    BattleOptions race_options;race_options.fast=true;race_options.max_frames=2;
    race_options.observe=[&](unsigned,const BattleRace& race,const Image& image,bool paused){
        check(!paused && image.width==320 && image.height==240,"Arcade handoff did not enter native split race");
        check(race.requests()[1].selection.gear==1 && race.requests()[1].selection.model==1 && race.requests()[0].selection.course==1,"Race lost menu choices");};
    check(run_battle_race(platform,argv[1],selected,race_options)==RaceAction::FrameLimit,"Arcade two-player race launch");
    key(SDL_SCANCODE_X,false);button(SDL_GAMEPAD_BUTTON_SOUTH,false);platform.poll();
    for(bool close:{false,true}){
        BattleScreenOptions cancel_child;cancel_child.fast=true;cancel_child.max_frames=5;
        cancel_child.before_frame=[&](unsigned f){if(f==1)key(SDL_SCANCODE_X,false);if(f==2){
            if(close){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}
            else button(SDL_GAMEPAD_BUTTON_NORTH,true);}};
        ArcadeOptions cancel;cancel.fast=true;cancel.max_frames=40;cancel.battle_options=&cancel_child;
        cancel.before_frame=[](unsigned f){if(f==2 || f==3 || f==4 || f==5)key(SDL_SCANCODE_DOWN,f==2 || f==4);if(f==6)key(SDL_SCANCODE_X,true);};
        bool returned=false;cancel.observe=[&](unsigned f,int depth,int cursor,const Image&){if(f>=30 && depth==0 && cursor==2)returned=true;};
        check(run_arcade(platform,argv[1],cancel)==(close?ArcadeAction::Closed:ArcadeAction::FrameLimit),"Battle child cancel/close propagation");
        if(!close)check(returned,"Battle cancel did not return to Arcade menu");
        check(platform.queued_audio_frames()==0,"Cancelled battle audio leaked");
        button(SDL_GAMEPAD_BUTTON_NORTH,false);key(SDL_SCANCODE_X,false);platform.poll();
    }
    for(unsigned i=0;i<2;++i){SDL_CloseJoystick(sticks[i]);SDL_DetachVirtualJoystick(ids[i]);}
    std::cout<<"PASS: Arcade -> two-player car selection -> course -> back -> retained choices -> selected course and two-player race handoff\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
