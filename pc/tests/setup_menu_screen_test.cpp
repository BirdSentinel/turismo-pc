#include "setup_menu_screen.hpp"
#include "simulation_shop.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void input(SDL_Joystick* pad,SDL_Scancode key,SDL_GamepadButton button,bool down){
    if(pad){check(SDL_SetJoystickVirtualButton(pad,button,down),"Set controller button");SDL_UpdateJoysticks();}
    else {SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=key;event.key.down=down;check(SDL_PushEvent(&event),"Push key");}}
void run(Platform& platform,const std::filesystem::path& data,SDL_Joystick* pad){
    CarDatabase db(data);auto stock=db.settings("tspnn",0);auto offers=simulation_shop_parts(db,stock,33);auto fitted=simulation_part_preview(db,stock,offers.back());
    auto confirm=[&](bool down){input(pad,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,down);};
    auto cancel=[&](bool down){input(pad,SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,down);};
    for(bool apply:{false,true}){auto car=fitted;SetupMenuOptions options;options.fast=true;options.max_frames=20;unsigned frames=0;std::uint64_t energy=0;std::vector<short> draft;
        confirm(true);platform.poll();options.before_frame=[&](unsigned f){
            if(f==2 || f==4 || f==7)confirm(false);if(f==3 || f==5)confirm(true);
            if(f==8 || f==9)input(pad,SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,f==8);
            if(f==10){if(apply)confirm(true);else cancel(true);}if(f==12){confirm(false);cancel(false);}
            if(f==13 || f==15)cancel(true);if(f==14)cancel(false);
        };
        options.observe=[&](unsigned f,const SetupNavigation& nav,const SetupSliders* sliders,const Image& image){frames=f;
            check(image.width==320 && image.height==240,"Wrong setup menu resolution");
            if(f==1)check(!nav.in_page() && !sliders,"Held entry confirm leaked");
            if(f>=5 && f<=9)check(sliders && nav.in_page() && nav.selected()==0,"Editor route/held confirm leaked");
            if(f<10)check(car==fitted,"Draft committed early");
            if(f==9)for(auto& value:sliders->values())draft.push_back(value.value);
            if(f==10 || f==11)check(!sliders && nav.in_page() && nav.selected()==0,"Editor return lost selected row or held input leaked");
        };
        options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){for(auto sample:pcm)energy+=std::abs(int(sample));};
        check(run_setup_menu(platform,data,car,options)==SetupMenuResult::Back && frames==15,"Setup menu back sequence");
        auto expected=fitted;if(apply)apply_car_setup_values(db,expected,CarSetupKind::SpringRate,draft);
        check(car==expected && (!apply || car!=fitted),"Apply/cancel failed through category menu");
        check(energy>0 && platform.queued_audio_frames()==0,"Menu effects/cleanup");cancel(false);platform.poll();
    }
    auto car=fitted;SetupMenuOptions parts;parts.fast=true;parts.max_frames=3;
    parts.before_frame=[&](unsigned f){if(f==2)input(pad,SDL_SCANCODE_E,SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,true);};
    check(run_setup_menu(platform,data,car,parts)==SetupMenuResult::ChangeParts && car==fitted,"Change Parts dispatch");
    input(pad,SDL_SCANCODE_E,SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,false);platform.poll();
    for(auto kind:{CarSetupKind::TurboBoost,CarSetupKind::GearRatios})for(bool apply:{false,true}){
        unsigned category=kind==CarSetupKind::TurboBoost?35:23;auto parts=simulation_shop_parts(db,stock,category);
        auto configured=simulation_part_preview(db,stock,parts.back());auto original=configured;std::vector<short> draft;
        SetupMenuOptions chart;chart.fast=true;chart.max_frames=18;bool rendered=false;
        auto direction=[&](SDL_Scancode code,SDL_GamepadButton b,bool down){input(pad,code,b,down);};
        chart.before_frame=[&](unsigned f){
            if(f==1 || f==2)direction(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==1);
            if(f==3 || f==4 || f==7 || f==8)confirm(f==3 || f==7);
            if(kind==CarSetupKind::GearRatios && (f==5 || f==6))direction(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==5);
            if(f==9 || f==10)direction(SDL_SCANCODE_LEFT,SDL_GAMEPAD_BUTTON_DPAD_LEFT,f==9);
            if(f==12){if(apply)confirm(true);else cancel(true);}if(f==13){confirm(false);cancel(false);}
        };
        chart.observe=[&](unsigned f,const SetupNavigation&,const SetupSliders* sliders,const Image& img){
            if(f==11){check(sliders,"Chart editor did not open");for(const auto& row:sliders->values())draft.push_back(row.value);
                check(configured==original,"Chart preview committed draft");unsigned lit=0;
                for(unsigned y=105;y<180;++y)for(unsigned x=180;x<275;++x)if(img.pixels[y*320+x]&0xffffff)++lit;
                check(lit>200,"Chart absent from setup editor");rendered=true;
                if(!pad){auto output=data.parent_path()/"pc/test-output/charts";std::filesystem::create_directories(output);platform.save_frame(output/(kind==CarSetupKind::TurboBoost?"setup-turbo.bmp":"setup-gears.bmp"));}}
        };
        check(run_setup_menu(platform,data,configured,chart)==SetupMenuResult::FrameLimit && rendered,"Live chart editor loop");
        auto expected=original;if(apply)apply_car_setup_values(db,expected,kind,draft);
        check(configured==expected && (!apply || configured!=original),"Chart Apply/Cancel changed wrong car settings");
    }
}
int main(int argc,char** argv){try{check(argc==2,"Need data");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;run(platform,argv[1],nullptr);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Setup menu controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");platform.poll();auto* pad=SDL_OpenJoystick(id);check(pad!=nullptr,"Open controller");
    run(platform,argv[1],pad);SDL_CloseJoystick(pad);check(SDL_DetachVirtualJoystick(id),"Detach controller");
    std::cout<<"PASS: keyboard/gamepad category-editor-Apply/Cancel-back flows, held-button isolation, original values and Change Parts dispatch\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
