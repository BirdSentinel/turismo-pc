#include "options_screen.hpp"
#include "arcade_assets.hpp"
#include "menu_audio.hpp"
#include "generated/native/gtos_machine_labels.h"
#include <algorithm>
#include <cstring>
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
}
namespace turismo {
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
    std::array<ScrollMenu,3> menus{{{6,0,6,16,general.data(),1,12,4,1,0},{4,0,4,16,view.data(),1,12,4,1,0},{11,0,11,0,controller.data(),1,10,2,1,0}}};
    unsigned profile=0;bool capture=false;
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio){owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),10922);platform.clear_audio();}
    auto& audio=options.audio?*options.audio:*owned_audio;
    auto play_sound=[&](unsigned id){audio.play(id);if(options.play_sound)options.play_sound(id);};
    struct Cleanup{Platform& platform;bool owned;~Cleanup(){if(owned)platform.clear_audio();}} cleanup{platform,bool(owned_audio)};
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    auto buttons_now=[&]{auto pad=platform.pad();auto buttons=pad.buttons;
        if(pad.left_x<64)buttons|=Left;if(pad.left_x>192)buttons|=Right;if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;return buttons;};
    std::uint16_t previous=buttons_now();std::array<unsigned,16> repeat{};unsigned page=0;bool editing=false;
    auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return OptionsAction::Closed;
        auto buttons=buttons_now();::PadState input{};input.held=buttons;input.trig=buttons&~previous;previous=buttons;
        for(unsigned i=0;i<16;++i){auto bit=1u<<i;if(!(buttons&bit)){repeat[i]=0;continue;}if(++repeat[i]==15)input.rep|=bit;else if(repeat[i]==20){repeat[i]=15;input.rep|=bit;}}
        auto keys=input.trig|input.rep;
        if(!editing){
            if(input.trig&(Triangle|Square))return OptionsAction::Back;
            if(keys&(Left|L1)){page=(page+2)%3;play_sound(0);}
            else if(keys&(Right|R1)){page=(page+1)%3;play_sound(0);}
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
            if(page==1)native_options_option_draw_view_page_west(0,160,0,255,positions,menu.selected);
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
                drawing.font.draw(1,176,76,profile_names[profile]);
                drawing.font.draw(1,176,88,"X: Reset");
            }
            else native_options_option_draw_general_page(0,160,0,255,positions,menu.selected);});
        auto caption=text(0x1bbc);drawing.font.draw(3,(320-drawing.font.width(3,caption))/2,17,caption);
        const char* title=page==2?"Controller Configuration":text(page?0x1e78:0x1df1);drawing.font.draw(2,(320-drawing.font.width(2,title))/2,50,title);
        drawing.font.draw(1,16,225,capture?"Press new button. Start: Cancel":editing?(page==2?"X: Bind   LEFT/RIGHT: Axis   Triangle: Back":"LEFT/RIGHT: Change   Triangle: Back"):"LEFT/RIGHT: Page   X: Edit   Triangle: Exit");
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        auto image=renderer.read_display(0,0,320,240);platform.present(image);
        if(options.observe)options.observe(frame,page,menu.selected,editing,image);
        if(options.max_frames && frame>=options.max_frames)return OptionsAction::FrameLimit;
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
