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
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Sale test";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach sale pad");platform.poll();auto* stick=SDL_OpenJoystick(id);check(stick,"Open sale pad");
    for(unsigned controller=0;controller<2;++controller){test_pad=controller?stick:nullptr;
        Bytes state(46048);SimulationState game(state);game.enter();game.buy_car(db,1,0,10000);game.buy_car(db,2,0,20000);
        const auto initial=state;auto expected=state;SimulationState expected_game(expected);check(expected_game.sell_current_car(db,1),"Expected sale");
        SimulationScreenOptions options;options.initial_page="toyota-used-sell.htm";options.game=&game;options.fast=true;options.max_frames=500;
        unsigned phase=0;bool finished=false;SDL_Scancode pending=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;
        options.before_frame=[&](unsigned){if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;return;}if(pending!=SDL_SCANCODE_UNKNOWN){held=pending;pending=SDL_SCANCODE_UNKNOWN;key(held,true);}};
        options.observe=[&](unsigned,std::string_view page,const SimulationNavigation& nav,const Image&){
            if(phase<3)check(state==initial,"Sale committed before confirmation");
            if(page=="sell-confirm.htm" && phase==0){phase=1;platform.save_frame(std::filesystem::path(argv[2])/("sale-confirm-"+std::to_string(controller)+".bmp"));}
            if(page=="toyota-used-sell.htm" && phase==1){check(state==initial,"Cancelled sale changed save");phase=2;}
            if(page=="sell.htm"){check(state==expected,"Sale did not match state transaction");phase=4;}
            if(page=="toyota-used-sell.htm" && phase==4){check(game.current_car()==-1 && game.car_count()==1,"Sale selection/count");finished=true;return;}
            if(finished || pending!=SDL_SCANCODE_UNKNOWN || held!=SDL_SCANCODE_UNKNOWN || nav.gliding())return;
            if(page=="toyota-used-sell.htm" && phase==0)platform.save_frame(std::filesystem::path(argv[2])/("sale-car-"+std::to_string(controller)+".bmp"));
            if(page=="sell-confirm.htm" && phase==1){pending=SDL_SCANCODE_V;return;}
            auto target=page=="sell.htm"?"OK":page=="sell-confirm.htm"?"SELL_OK":"USED_SELL";
            SimulationLayout layout(resources.page(page));if(layout.link_at(nav.target_x(),nav.target_y())==target){pending=SDL_SCANCODE_X;if(page=="sell-confirm.htm")phase=3;}else pending=direction_to(layout,nav,target);
        };
        check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit && finished,"Sale confirm/cancel/return incomplete");
        check(state==expected,"Sale touched unrelated save bytes");Bytes loaded(46048);unpack_game_save(loaded,pack_game_save(state));check(SimulationState(loaded).car_count()==1 && SimulationState(loaded).credits()==game.credits(),"Sale persistence");
        if(held!=SDL_SCANCODE_UNKNOWN)key(held,false);platform.poll();
    }
    test_pad=nullptr;
    for(unsigned zero_price=0;zero_price<2;++zero_price){
        Bytes state(46048);SimulationState game(state);game.enter();if(zero_price){game.buy_car(db,1,0,100);std::fill_n(state.begin()+92,4,0);}const auto before=state;
        SimulationScreenOptions options;options.initial_page="toyota-used-sell.htm";options.game=&game;options.fast=true;options.max_frames=100;
        SDL_Scancode pending=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;bool attempted=false;
        options.before_frame=[&](unsigned){if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;return;}if(pending!=SDL_SCANCODE_UNKNOWN){held=pending;pending=SDL_SCANCODE_UNKNOWN;key(held,true);}};
        options.observe=[&](unsigned,std::string_view page,const SimulationNavigation& nav,const Image&){check(page=="toyota-used-sell.htm" && state==before,"Unavailable sale was accepted");
            if(attempted || held!=SDL_SCANCODE_UNKNOWN || pending!=SDL_SCANCODE_UNKNOWN || nav.gliding())return;
            SimulationLayout layout(resources.page(page));if(layout.link_at(nav.target_x(),nav.target_y())=="USED_SELL"){pending=SDL_SCANCODE_X;attempted=true;}else pending=direction_to(layout,nav,"USED_SELL");};
        check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit && attempted,"Unavailable sale input missing");
        if(held!=SDL_SCANCODE_UNKNOWN)key(held,false);platform.poll();
    }
    test_pad=nullptr;SDL_CloseJoystick(stick);check(SDL_DetachVirtualJoystick(id),"Detach sale pad");std::cout<<"PASS: keyboard/gamepad sale cancel, confirmation, remaining garage, cleared selection and saved proceeds\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
