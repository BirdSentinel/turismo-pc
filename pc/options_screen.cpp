#include "options_screen.hpp"
#include "arcade_assets.hpp"
#include "menu_audio.hpp"
#include "generated/native/gtos_machine_labels.h"
#include "render_settings.hpp"
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
extern "C" {
#include "../src/GTOS/options.h"
extern Options* native_option_storage;
char* native_options_g_gtos_opt_on_off_labels[2]{};
char* native_options_g_gtos_opt_on_off_labels_west[2]{};
char* native_options_g_gtos_opt_tire_damage_labels[3]{};
char* native_options_g_gtos_opt_handicap_labels[3]{};
char* native_options_g_gtos_opt_2p_laps_labels[10]{};
char* native_options_g_gtos_opt_view_pos_labels_west[3]{};
char* native_options_g_gtos_opt_chase_view_labels_west[3]{};
char* native_options_g_gtos_opt_view_vol_cfg_west[3]{};
char *native_options_k_gtos_str_2p_battle_jp{},*native_options_k_gtos_jp_opt_sound_label{},*native_options_k_gtos_jp_opt_analog_ctrl_label{};
char* native_options_g_gtos_view_status_heading_str{};
void native_options_option_draw_general_page(int,int,int,int,short*,int);
int native_options_option_draw_view_page_west(int,int,int,int,short*,int);
int native_options_option_draw_choice_row(int,int,int,int*,int,int,int);
int menu_palette_color(int,int);
int draw_text_kerned(int,int,int,int,int);
void bmp_font_select(int);
void bmp_font_set_color(unsigned);
}
namespace turismo {
namespace {
// Configuration 3 (PC extension): the graphics settings that used to sit on
// F6..F11 (plus fullscreen), laid out like the original Configuration pages (heading rows,
// LEFT/RIGHT choice rows, sound 0 on every change press).
constexpr unsigned graphics_rows=8;
constexpr unsigned graphics_page=3;
constexpr unsigned page_order[]={0,1,graphics_page,2}; // LEFT/RIGHT carousel order
std::vector<int> resolution_choices(){
    std::vector<int> values{240,480,720,1080,1440,0};
    // A custom line count from graphics.cfg stays selectable in place.
    auto current=race_resolution();
    if(std::find(values.begin(),values.end(),current)==values.end())
        values.insert(std::find_if(values.begin(),values.end(),[&](int v){return v==0 || v>current;}),current);
    return values;
}
// Controller Configuration profile index (0 P1 digital, 1 P1 analog,
// 4 P1 neGcon) whose bindings player 1's races read right now:
// ControllerProfiles::map picks analog whenever an SDL gamepad is connected.
unsigned live_controller_profile(const Platform& platform){
    if(platform.negcon_axes(0))return 4;
    return platform.pad(0).analog_steering?1:0;
}
std::string resolution_label(int lines){return lines==240?"PS1":lines==0?"Native":std::to_string(lines)+"p";}
std::string graphics_value(const Platform& platform,unsigned row){
    switch(row){
    case 0:return platform.active_renderer()==RendererKind::Vulkan?"Vulkan":"Software";
    case 1:return geometry_mode()==GeometryMode::Fixed?"Fixed":"PS1";
    case 2:return resolution_label(race_resolution());
    case 3:return aspect_mode()==AspectMode::Wide?"Wide":"4:3";
    case 4:return fullscreen_enabled()?"On":"Off";
    case 5:return frame_rate_mode()==FrameRateMode::Unlocked?"Unlocked":"Locked";
    case 6:return vsync_enabled()?"On":"Off";
    default:return split_mode()==SplitMode::Vertical?"Vertical":"Horizontal";
    }
}
// LEFT picks the previous choice, RIGHT the next one, clamped like the
// original option rows. Every change applies live and saves graphics.cfg.
void change_graphics(Platform& platform,unsigned row,int step){
    auto pick=[&](bool second_now){return step>0?true:step<0?false:second_now;};
    switch(row){
    case 0:platform.set_renderer(pick(platform.active_renderer()==RendererKind::Software)?RendererKind::Software:RendererKind::Vulkan);break;
    case 1:{auto mode=pick(geometry_mode()==GeometryMode::Fixed)?GeometryMode::Fixed:GeometryMode::Ps1;
        if(mode!=geometry_mode()){set_geometry_mode(mode);platform.graphics_settings_changed();}break;}
    case 2:{auto values=resolution_choices();auto at=int(std::find(values.begin(),values.end(),race_resolution())-values.begin());
        auto next=std::clamp(at+step,0,int(values.size())-1);
        if(next!=at){set_race_resolution(values[next]);platform.graphics_settings_changed();}break;}
    case 3:{auto mode=pick(aspect_mode()==AspectMode::Wide)?AspectMode::Wide:AspectMode::Original;
        if(mode!=aspect_mode()){set_aspect_mode(mode);platform.graphics_settings_changed();}break;}
    case 4:{auto on=pick(fullscreen_enabled());if(on!=fullscreen_enabled())platform.set_fullscreen(on);break;}
    case 5:{auto mode=pick(frame_rate_mode()==FrameRateMode::Unlocked)?FrameRateMode::Unlocked:FrameRateMode::Locked;
        if(mode!=frame_rate_mode()){set_frame_rate_mode(mode);platform.graphics_settings_changed();}break;}
    case 6:{auto on=pick(vsync_enabled());if(on!=vsync_enabled())platform.set_vsync(on);break;}
    default:{auto mode=pick(split_mode()==SplitMode::Vertical)?SplitMode::Vertical:SplitMode::Horizontal;
        if(mode!=split_mode()){set_split_mode(mode);platform.graphics_settings_changed();}break;}
    }
}
// Same drawing calls as option_draw_general_page: font 2 headings at x-141,
// 16 pixels above their first row, values through option_draw_choice_row.
void draw_graphics_page(const Platform& platform,int x,int brightness,const short* layout){
    auto heading=[&](unsigned palette,int y,const char* text){bmp_font_select(2);bmp_font_set_color(menu_palette_color(palette,brightness>>1));
        draw_text_kerned(0,x-141,y-16,reinterpret_cast<int>(text),0);};
    heading(14,layout[49],"Graphics");
    heading(5,layout[53],"Display");
    for(unsigned row=0;row<graphics_rows;++row){auto value=graphics_value(platform,row);const char* labels[]={value.c_str()};
        native_options_option_draw_choice_row(0,x,layout[49+row],reinterpret_cast<int*>(labels),0,1,brightness);}
}
}
OptionsAction run_options_screen(Platform& platform,const std::filesystem::path& data,GameOptions& settings,const OptionsScreenOptions& options){
    PrimitiveRenderer renderer;ArcadeMenuAssets assets(renderer,data,options.language);MenuRenderer drawing(renderer,read_file(data/"GAMEFONT.DAT"));
    auto text=[&](unsigned offset){return const_cast<char*>(assets.text(offset));};
    auto bind=[&](auto& labels,std::initializer_list<unsigned> offsets){unsigned i=0;for(auto offset:offsets)labels[i++]=text(offset);};
    bind(native_options_g_gtos_opt_on_off_labels,{5,0});bind(native_options_g_gtos_opt_on_off_labels_west,{5,0});
    bind(native_options_g_gtos_opt_tire_damage_labels,{0x1f33,0x1f3b,0x1f42});bind(native_options_g_gtos_opt_handicap_labels,{0x1f2b,0x1f49,0x1f51});
    bind(native_options_g_gtos_opt_2p_laps_labels,{0x22bb,0x22c4,0x22ce,0x22d8,0x22e2,0x22ec,0x22f7,0x2302,0x230d,0x2318});
    bind(native_options_g_gtos_opt_view_pos_labels_west,{0x1f56,0x1f0f,0x1f1d});
    bind(native_options_g_gtos_opt_chase_view_labels_west,{0x1ef4,0x1f06,0x1efc});
    bind(native_options_g_gtos_opt_view_vol_cfg_west,{0x1ee4,0x1eec,0x1edd});
    native_options_k_gtos_str_2p_battle_jp=text(OFFSET_k_gtos_str_2p_battle_jp);
    native_options_k_gtos_jp_opt_sound_label=text(OFFSET_k_gtos_jp_opt_sound_label);
    native_options_g_gtos_view_status_heading_str=text(OFFSET_g_gtos_view_status_heading_str);
    std::array<ScrollMenuItem,6> general{{{1,0,text(0x1e25)},{1,0,text(0x1e15)},{1,0,text(0x1e2d)},{5,0,text(0x1e4d)},{1,0,text(0x1e55)},{5,0,text(0x1e6d)}}};
    std::array<ScrollMenuItem,4> view{{{1,0,text(0x1e9a)},{1,0,text(0x1eab)},{1,0,text(0x1ebe)},{1,0,text(0x1ecd)}}};
    std::array<ScrollMenuItem,12> controller{};
    constexpr unsigned controller_labels[]={0x835,0x1fa1,0x2002,0x1be9,0xe49,0x201d,0x202c,0x203f,0x204e,0x200c,0x1f60};
    for(unsigned i=0;i<11;++i)controller[i]={1,0,text(controller_labels[i])};
    controller[0].data=const_cast<char*>("Controller");
    controller[11]={1,0,const_cast<char*>("Calibration")};
    std::array<ScrollMenuItem,graphics_rows> graphics{{{1,0,const_cast<char*>("Renderer")},{1,0,const_cast<char*>("Geometry")},{1,0,const_cast<char*>("Resolution")},
        {1,0,const_cast<char*>("Aspect Ratio")},{5,0,const_cast<char*>("Fullscreen")},{1,0,const_cast<char*>("Frame Rate")},
        {1,0,const_cast<char*>("VSync")},{1,0,const_cast<char*>("2P Split")}}};
    std::array<ScrollMenu,4> menus{{{6,0,6,16,general.data(),1,12,4,1,0},{4,0,4,16,view.data(),1,12,4,1,0},{11,0,11,0,controller.data(),1,10,2,1,0},{graphics_rows,0,graphics_rows,16,graphics.data(),1,12,2,1,0}}};
    // Open on the profile player 1 is actually driving with, so a remap hits
    // the live bindings: any SDL gamepad reads the analog (DualShock) profile.
    unsigned profile=live_controller_profile(platform);bool capture=false;
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio){owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),10922);platform.clear_audio();}
    auto& audio=options.audio?*options.audio:*owned_audio;
    auto play_sound=[&](unsigned id){audio.play(id);if(options.play_sound)options.play_sound(id);};
    struct Cleanup{Platform& platform;bool owned;~Cleanup(){if(owned)platform.clear_audio();}} cleanup{platform,bool(owned_audio)};
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    auto buttons_now=[&]{auto pad=platform.pad();auto buttons=pad.buttons;
        if(pad.left_x<64)buttons|=Left;if(pad.left_x>192)buttons|=Right;if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;return buttons;};
    std::uint16_t previous=buttons_now();std::array<unsigned,16> repeat{};
    // graphics_only (race pause menu): Configuration 3 alone, already editing.
    unsigned slot=options.graphics_only?2:0,page=page_order[slot];bool editing=options.graphics_only;
    auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return OptionsAction::Closed;
        auto buttons=buttons_now();::PadState input{};input.held=buttons;input.trig=buttons&~previous;previous=buttons;
        for(unsigned i=0;i<16;++i){auto bit=1u<<i;if(!(buttons&bit)){repeat[i]=0;continue;}if(++repeat[i]==15)input.rep|=bit;else if(repeat[i]==20){repeat[i]=15;input.rep|=bit;}}
        auto keys=input.trig|input.rep;
        if(!editing){
            if(input.trig&(Triangle|Square))return OptionsAction::Back;
            if(keys&(Left|L1)){slot=(slot+3)%4;page=page_order[slot];play_sound(0);}
            else if(keys&(Right|R1)){slot=(slot+1)%4;page=page_order[slot];play_sound(0);}
            if(input.trig&(Cross|Circle|Start)){editing=true;play_sound(5);}
        }else if(page==2){
            auto& row=menus[2].selected;bool changed=false;
            bool negcon=profile>=4;unsigned player=negcon?profile-4:profile/2;
            auto edit=[&](unsigned selected,int key){return negcon?settings.controllers.edit_negcon(player,selected,key):settings.controllers.edit(player,profile%2,selected,key);};
            if(capture){
                if(input.trig&Start)capture=false;
                else for(int key=4;key<16;++key)if(input.trig&(1u<<key)){changed=edit(row,key);capture=false;break;}
            }else if(input.trig&(Triangle|Square)){editing=false;play_sound(3);}
            else {
                unsigned rows=negcon?12:11;
                if(keys&Up){row=(row+rows-1)%rows;play_sound(0);}else if(keys&Down){row=(row+1)%rows;play_sound(0);}
                if(row==0 && (keys&(Left|Right))){profile=(profile+((keys&Left)?5:1))%6;play_sound(0);}
                else if(row>=2 && row<=4 && (negcon || profile%2) && (keys&(Left|Right)))changed=edit(row,(keys&Left)?-1:-2);
                if(input.trig&(Cross|Circle|Start)){
                    if(row==1)changed=edit(1,14);
                    else if(row==11 && negcon){
                        auto calibration=options.calibration;calibration.fast=options.fast;calibration.language=options.language;
                        if(!calibration.axes)calibration.axes=[&](unsigned player){return platform.negcon_axes(player);};
                        auto notify=calibration.changed;
                        calibration.changed=[&](const ControllerProfiles& profiles){if(options.changed)options.changed(settings);if(notify)notify(profiles);};
                        calibration.audio=&audio;auto action=run_negcon_screen(platform,data,settings.controllers,player,calibration);
                        if(action==NegconScreenAction::Closed)return OptionsAction::Closed;
                        if(action==NegconScreenAction::FrameLimit)return OptionsAction::FrameLimit;
                        play_sound(action==NegconScreenAction::Unavailable?6:3);
                        previous=buttons_now();repeat.fill(0);deadline=SDL_GetTicksNS();
                    }
                    else if(row>=3 && row<=10)capture=true;
                }
            }
            if(changed){play_sound(5);if(options.changed)options.changed(settings);}
        }else if(page==graphics_page){
            auto result=drawing.poll(menus[page],input,[&](int sound){play_sound(sound);});
            if(result==-2){if(options.graphics_only){play_sound(3);return OptionsAction::Back;}editing=false;play_sound(3);}
            else if(keys&(Left|Right)){play_sound(0);change_graphics(platform,menus[page].selected,(keys&Left)?-1:1);}
        }else{
            auto result=drawing.poll(menus[page],input,[&](int sound){play_sound(sound);});
            if(result==-2){editing=false;play_sound(3);}
            else if(keys&(Left|Right)){
                auto change=page?settings.edit_view(menus[page].selected,input.trig,input.rep):settings.edit_general(menus[page].selected,input.trig,input.rep);
                for(auto sound:change.sounds)play_sound(sound);if(options.changed)options.changed(settings);
            }
        }
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        menus[2].count=profile>=4?12:11;menus[2].rows=profile>=4?12:11;
        auto& menu=menus[page];menu.align_flags=editing?1:0x21;auto layout=drawing.draw(menu,30,page==2?76:94,255,frame);
        Options storage;std::memcpy(&storage,settings.bytes().data(),sizeof(storage));native_option_storage=&storage;
        struct Reset{~Reset(){native_option_storage=nullptr;}} reset;
        drawing.render([&]{auto* positions=reinterpret_cast<short*>(&layout);
            if(page==graphics_page)draw_graphics_page(platform,160,255,positions);
            else if(page==1)native_options_option_draw_view_page_west(0,160,0,255,positions,menu.selected);
            else if(page==2){
                static constexpr const char* names[]={"Select","L3","R3","Start","Up","Right","Down","Left","L2","R2","L1","R1","Triangle","Circle","Cross","Square","Right stick X","Right stick Y","Left stick X","Left stick Y"};
                constexpr unsigned slots[]={0,0,2,3,4,5,8,6,7,0,1};
                auto bytes=settings.controllers.profile(profile>=4?profile-4:profile/2);auto offset=profile>=4?10:profile%2?26:1;
                for(unsigned row=2;row<11;++row){auto code=bytes[offset+slots[row]];
                    const char* value=code<20?names[code]:"Invalid";
                    if(row==2){if(code==7)value="D-pad";else if(code==16)value="Right stick";else if(code==18)value="Left stick";}
                    else if(profile>=4 && code>=17 && code<=19)value=code==17?"I":code==18?"II":"L";
                    else if((row==3 || row==4) && code>=16 && code<20){
                        constexpr const char* directions[][2]={{"R stick left","R stick right"},{"R stick up","R stick down"},{"L stick left","L stick right"},{"L stick up","L stick down"}};
                        value=directions[code-16][(row==4)^(bytes[39]>=5)];}
                    if(profile>=4 && row==2 && code==16)value="Twist";
                    drawing.font.draw(1,176,76+row*12,value);}
                const char* profile_names[]={"P1 Digital","P1 Analog","P2 Digital","P2 Analog","P1 neGcon","P2 neGcon"};
                std::string profile_name=profile_names[profile];
                if(profile==live_controller_profile(platform))profile_name+=" (in use)";
                drawing.font.draw(1,176,76,profile_name.c_str());
                drawing.font.draw(1,176,88,"X: Reset");
            }
            else native_options_option_draw_general_page(0,160,0,255,positions,menu.selected);});
        auto caption=text(0x1bbc);drawing.font.draw(3,(320-drawing.font.width(3,caption))/2,17,caption);
        std::string title=page==2?"Controller Configuration":text(page?0x1e78:0x1df1);
        // "Configuration 2" with its number advanced, so the page follows the game text.
        if(page==graphics_page){if(!title.empty() && title.back()=='2')title.back()='3';else title="Configuration 3";}
        drawing.font.draw(2,(320-drawing.font.width(2,title))/2,50,title);
        drawing.font.draw(1,16,225,capture?"Press new button. Start: Cancel":editing?(page==2?"X: Bind   LEFT/RIGHT: Axis   Triangle: Back":"LEFT/RIGHT: Change   Triangle: Back"):"LEFT/RIGHT: Page   X: Edit   Triangle: Exit");
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,page,menu.selected,editing,shown());
        if(options.max_frames && frame>=options.max_frames)return OptionsAction::FrameLimit;
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
namespace turismo {
OptionsAction run_graphics_options_screen(Platform& platform,const std::filesystem::path& data,OptionsScreenOptions options){
    // The graphics page never touches game options; a blank block satisfies the shared screen.
    Bytes state(ControllerProfiles::state_offset+2*ControllerProfiles::profile_size);
    GameOptions unused(state);options.graphics_only=true;options.changed={};
    return run_options_screen(platform,data,unused,options);
}
}
