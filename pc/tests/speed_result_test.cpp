#include "speed_test_result.hpp"
#include "race.hpp"
#include "save_game.hpp"
#include "free_run_records.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};std::filesystem::create_directories(argv[2]);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Speed-result test";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach pad");auto* pad=SDL_OpenJoystick(id);check(pad,"Open pad");platform.poll();
    for(unsigned kind=0;kind<3;++kind)for(unsigned occupied:{0u,19u,20u}){
        bool controller=occupied==19;Bytes state(46048);SimulationState game(state);game.enter();auto records=game.speed_records();
        std::string name="SDLDRIVE";std::copy(name.begin(),name.end(),state.begin()+free_run_name_offset);
        for(unsigned i=0;i<occupied;++i)records.store(kind,kind==2?200:10000,i);
        auto before=state;auto request=resolve_speed_test(system,db,db.settings("tspnn",0),kind);
        SpeedTestResult result{kind,13311,152,{}};ResultMenuOptions options;options.fast=true;options.max_frames=125;unsigned names=0,last=0;
        auto button=[&](SDL_Scancode code,bool down){if(controller){check(SDL_SetJoystickVirtualButton(pad,code==SDL_SCANCODE_RETURN?SDL_GAMEPAD_BUTTON_START:SDL_GAMEPAD_BUTTON_SOUTH,down),"Pad event");SDL_UpdateJoysticks();}
            else {SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key event");}};
        options.before_frame=[&](unsigned f){button(SDL_SCANCODE_X,f<108 || f==110);button(SDL_SCANCODE_RETURN,f==115);};
        options.name_entered=[&](std::string_view value){check(value==name,"Speed-result name changed");++names;};
        options.observe=[&](unsigned f,const ResultMenu& menu,const Image&){last=f;check(menu.mode==(kind==2?3:4) && menu.rank==(occupied==20?-1:int(occupied)),"Wrong original result mode/rank");
            if(f==105){check(menu.timer==103,"Speed result reveal gate");platform.save_frame(std::filesystem::path(argv[2])/("result-"+std::to_string(kind)+"-"+std::to_string(occupied)+".bmp"));}};
        check(finish_speed_test(platform,argv[1],game,request,result,options)==ResultMenuAction::Exit,"Speed result failed to exit");
        check(last==(occupied==20?110u:115u) && names==(occupied==20?0u:1u),"Early held confirm or incorrect name destination");
        button(SDL_SCANCODE_X,false);button(SDL_SCANCODE_RETURN,false);platform.poll();
        for(unsigned i=0;i<state.size();++i)if(!(i>=speed_test_records_offset+kind*560 && i<speed_test_records_offset+(kind+1)*560) && !(i>=free_run_name_offset && i<free_run_name_offset+12))check(state[i]==before[i],"Result changed unrelated save data");
        if(occupied==20)check(state==before,"Unranked result modified save");
        Bytes restored(46048);unpack_game_save(restored,pack_game_save(state));auto table=SpeedTestRecords(restored).table(kind);check(std::equal(table.begin(),table.end(),records.table(kind).begin()),"Speed result/name lost on save");
        check(platform.queued_audio_frames()==0,"Result audio retained");
    }
    SDL_CloseJoystick(pad);check(SDL_DetachVirtualJoystick(id),"Detach pad");std::cout<<"PASS: nine speed-result workflows, first/20th/unranked, original reveal/name gates, keyboard/controller, save isolation and persistence\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
