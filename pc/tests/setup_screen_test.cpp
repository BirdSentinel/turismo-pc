#include "setup_screen.hpp"
#include "simulation_shop.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void input(SDL_Joystick* pad,SDL_Scancode key,SDL_GamepadButton button,bool down){
    if(pad){check(SDL_SetJoystickVirtualButton(pad,button,down),"Virtual setup button");SDL_UpdateJoysticks();}
    else {SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=key;event.key.down=down;check(SDL_PushEvent(&event),"Setup key input");}}
void run(Platform& platform,const std::filesystem::path& data,SDL_Joystick* pad){
    CarDatabase database(data);auto stock=database.settings("tspnn",0);auto offers=simulation_shop_parts(database,stock,33);check(!offers.empty(),"Missing suspension fixture");
    auto fitted=simulation_part_preview(database,stock,offers.back());
    auto confirm=[&](bool down){input(pad,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,down);};
    auto right=[&](bool down){input(pad,SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,down);};
    auto shoulder=[&](bool down){input(pad,SDL_SCANCODE_E,SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,down);};
    for(bool apply:{false,true}){
        auto car=fitted;CarSetupEditor editor(database,car,CarSetupKind::SpringRate);auto initial=editor.sliders().values()[0];
        SetupScreenOptions options;options.fast=true;options.max_frames=30;unsigned frames=0,audio_frames=0;std::uint64_t energy=0;std::vector<short> draft;
        confirm(true);platform.poll();
        options.before_frame=[&](unsigned frame){
            if(frame==2)confirm(false);
            if(frame==3 || frame==19)right(true);
            if(frame==18 || frame==20)right(false);
            if(frame==19)shoulder(true);if(frame==20)shoulder(false);
            if(frame==21 || frame==22)input(pad,SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,frame==21);
            if(frame==23 || frame==24)input(pad,SDL_SCANCODE_LEFT,SDL_GAMEPAD_BUTTON_DPAD_LEFT,frame==23);
            if(frame==26){if(apply)confirm(true);else input(pad,SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,true);}
        };
        options.observe=[&](unsigned frame,const SetupSliders& sliders,const Image& image){frames=frame;
            check(image.width==320 && image.height==240,"Setup native resolution");
            if(frame<26)check(car==fitted,"Draft changed car before confirmation");
            if(frame==17)check(sliders.values()[0].value==std::min<int>(initial.max,initial.value+2),"Setup directional repeat timing");
            if(frame==19)check(sliders.values()[0].value==std::min<int>(initial.max,initial.value+12),"Setup coarse shoulder adjustment");
            if(frame==25){check(sliders.selected()==1,"Setup row navigation");for(const auto& item:sliders.values())draft.push_back(item.value);}
        };
        options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){++audio_frames;for(auto sample:pcm)energy+=std::abs(int(sample));};
        auto result=run_setup_screen(platform,data,editor,"Spring Rate",options);
        check(result==(apply?SetupScreenResult::Applied:SetupScreenResult::Cancelled) && frames==26,"Setup close route or held-confirm leak");
        auto expected=fitted;if(apply)apply_car_setup_values(database,expected,CarSetupKind::SpringRate,draft);
        check(car==expected && (!apply || car!=fitted),"Setup commit/cancel result");
        check(audio_frames==frames && energy>0 && platform.queued_audio_frames()==0,"Setup audio/cleanup");
        confirm(false);input(pad,SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,false);platform.poll();
    }
}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");Platform platform;run(platform,argv[1],nullptr);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Setup controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach setup controller");platform.poll();auto* pad=SDL_OpenJoystick(id);check(pad!=nullptr,"Open setup controller");
    run(platform,argv[1],pad);SDL_CloseJoystick(pad);check(SDL_DetachVirtualJoystick(id),"Detach setup controller");platform.poll();
    CarDatabase db{std::filesystem::path(argv[1])};auto stock=db.settings("tspnn",0);auto offers=simulation_shop_parts(db,stock,33);auto car=simulation_part_preview(db,stock,offers.back()),original=car;
    CarSetupEditor editor(db,car,CarSetupKind::SpringRate);SetupScreenOptions options;options.fast=true;options.max_frames=3;
    options.before_frame=[](unsigned f){if(f==1)input(nullptr,SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,true);};
    check(run_setup_screen(platform,argv[1],editor,"Spring Rate",options)==SetupScreenResult::FrameLimit && car==original && platform.queued_audio_frames()==0,"Setup frame-limit draft/cleanup");
    options.before_frame=[](unsigned f){if(f==1)input(nullptr,SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,false);if(f==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_setup_screen(platform,argv[1],editor,"Spring Rate",options)==SetupScreenResult::Closed && car==original && platform.queued_audio_frames()==0,"Setup close draft/cleanup");
    std::cout<<"PASS: keyboard/gamepad setup edit/apply/cancel, held-confirm suppression, fine/repeated/coarse adjustments, row navigation, 320x240 original rendering/audio and draft-safe cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
