#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "save_game.hpp"
#include <iostream>
#include <queue>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
SDL_Joystick* test_pad=nullptr;
void key(SDL_Scancode code,bool down){if(test_pad){SDL_GamepadButton button=code==SDL_SCANCODE_UP?SDL_GAMEPAD_BUTTON_DPAD_UP:code==SDL_SCANCODE_DOWN?SDL_GAMEPAD_BUTTON_DPAD_DOWN:code==SDL_SCANCODE_LEFT?SDL_GAMEPAD_BUTTON_DPAD_LEFT:code==SDL_SCANCODE_RIGHT?SDL_GAMEPAD_BUTTON_DPAD_RIGHT:code==SDL_SCANCODE_V?SDL_GAMEPAD_BUTTON_NORTH:SDL_GAMEPAD_BUTTON_SOUTH;check(SDL_SetJoystickVirtualButton(test_pad,button,down),"Sell controller");SDL_UpdateJoysticks();return;}SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
SDL_Scancode direction_to(const SimulationLayout& layout,const SimulationNavigation& nav,std::string_view target){
    auto rects=nav.rectangles();std::queue<std::pair<int,SDL_Scancode>> queue;std::set<int> visited;
    queue.push({nav.focused(),SDL_SCANCODE_UNKNOWN});visited.insert(nav.focused());
    while(!queue.empty()){auto [index,first]=queue.front();queue.pop();check(index>=0,"Missing cursor focus");auto r=rects[index];
        for(auto [dir,key]:{std::pair{8u,SDL_SCANCODE_UP},std::pair{2u,SDL_SCANCODE_DOWN},std::pair{4u,SDL_SCANCODE_LEFT},std::pair{6u,SDL_SCANCODE_RIGHT}}){
            SimulationNavigation probe;probe.set_rectangles(rects);probe.point(r.x+r.w/2,r.y+r.h/2);auto next=probe.navigate(dir);if(next<0)continue;auto move=first==SDL_SCANCODE_UNKNOWN?key:first;
            if(layout.link_at(probe.target_x(),probe.target_y())==target)return move;
            if(visited.insert(next).second)queue.push({next,move});
        }
    }throw std::runtime_error("Command unreachable using original cursor navigation");
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SimulationResources resources(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};std::filesystem::create_directories(argv[2]);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Wash test";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach wash pad");platform.poll();auto* stick=SDL_OpenJoystick(id);check(stick,"Open wash pad");
    for(unsigned scenario=0;scenario<5;++scenario){test_pad=scenario==1?stick:nullptr;Bytes state(46048);SimulationState game(state);game.enter();
        if(scenario!=2){game.buy_car(db,1,0,100);if(scenario!=3){state[492+90]=0;state[492+91]=16;}}
        if(scenario==4){state[68]=49;state[69]=state[70]=state[71]=0;}
        auto before=state,expected=state;if(scenario<2){unsigned credits=game.credits()-50;for(unsigned i=0;i<4;++i)expected[68+i]=std::uint8_t(credits>>(i*8));expected[492+90]=expected[492+91]=0;}
        SimulationScreenOptions options;options.initial_page="wash.htm";options.game=&game;options.fast=true;options.max_frames=350;
        SDL_Scancode pending=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;unsigned attempted=0,washed=0;bool notice=false,returned=false;
        options.before_frame=[&](unsigned){if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;return;}if(pending!=SDL_SCANCODE_UNKNOWN){held=pending;pending=SDL_SCANCODE_UNKNOWN;key(held,true);}};
        options.observe=[&](unsigned frame,std::string_view page,const SimulationNavigation& nav,const Image&){
            if(scenario<2 && game.credits()!=SimulationState(before).credits()){check(state==expected,"Wash changed unrelated save data");if(!washed)washed=frame;}
            else check(state==before,"Rejected wash changed save");
            if(page=="map.htm"){returned=true;return;}
            if(page=="more-money.htm")notice=true;
            if(washed && frame==washed+100)platform.save_frame(std::filesystem::path(argv[2])/("washing-"+std::to_string(scenario)+".bmp"));
            if(held!=SDL_SCANCODE_UNKNOWN || pending!=SDL_SCANCODE_UNKNOWN || nav.gliding())return;
            if(page=="more-money.htm"){SimulationLayout layout(resources.page(page));pending=layout.link_at(nav.target_x(),nav.target_y())=="POOR_OK"?SDL_SCANCODE_X:direction_to(layout,nav,"POOR_OK");return;}
            check(page=="wash.htm","Unexpected wash page");
            if(attempted){if(scenario<2 && frame==washed+5)pending=SDL_SCANCODE_X;
                if(frame>attempted+(scenario<2?230:20))pending=SDL_SCANCODE_V;return;}
            SimulationLayout layout(resources.page(page));if(layout.link_at(nav.target_x(),nav.target_y())=="CAR_WASH"){pending=SDL_SCANCODE_X;attempted=frame;}else pending=direction_to(layout,nav,"CAR_WASH");
        };
        auto action=run_simulation_screen(platform,argv[1],options);
        std::cout<<"scenario "<<scenario<<" attempted "<<attempted<<" washed "<<washed<<" notice "<<notice<<" returned "<<returned<<std::endl;
        check(action==SimulationScreenAction::FrameLimit && attempted && returned && (scenario<2?washed!=0:scenario==4?notice:!notice),"Wash flow incomplete");
        check(state==expected,"Wash final state");Bytes loaded(46048);unpack_game_save(loaded,pack_game_save(state));check(SimulationState(loaded).credits()==game.credits(),"Wash save credits");if(scenario<2)check(SimulationState(loaded).car(0)[91]==0,"Wash dirt not saved");
        if(held!=SDL_SCANCODE_UNKNOWN)key(held,false);platform.poll();
    }
    test_pad=nullptr;SDL_CloseJoystick(stick);check(SDL_DetachVirtualJoystick(id),"Detach wash pad");std::cout<<"PASS: keyboard/gamepad wash, single charge, exact save isolation, no-car/clean/poor rejection and map return\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
