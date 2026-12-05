#include "license_menu_screen.hpp"
#include "menu.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
#include "license_description.hpp"
#include "../include/texture_sprite.h"
#include "generated/native/license_badges.hpp"
#include "generated/native/license_menu_labels.hpp"
#include <algorithm>
#include <stdexcept>
#include <memory>
namespace {thread_local const std::uint8_t* ranks=nullptr;thread_local char** titles=nullptr;thread_local const char* heading=nullptr;}
extern "C" {
ScrollMenu native_lic_view_menu{};signed char* native_lic_view_state=nullptr;
unsigned char native_lic_view_test=0;const char* native_lic_view_results_title=nullptr;
extern signed char blink_on,g_gtos_ui_pulse_frame;
extern TextureSprite native_lic_view_icons[4];
int native_lic_view_draw(int,int,int,int,int);
int font_text_width_spaced(int,const char*,int),draw_text_kerned(int,int,int,const char*,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
void* add_rect_f4(int,const short*,unsigned);
unsigned char* native_lic_view_ranks(){return const_cast<unsigned char*>(ranks);}
int native_lic_view_names(){return reinterpret_cast<int>(titles);}
int native_lic_view_label_width(const char* label){return font_text_width_spaced(2,label,0);}
void native_lic_view_label(int ot,int x,int y,const char* label){draw_text_kerned(ot,x,y+2,label,0);}
void native_lic_view_header(int ot,int x,int y,int brightness){
    const short line[]={short(x),short(y+41),short(x+319),short(y+41)};add_rect_f4(ot,line,brightness&255);
    unsigned gray=brightness>>1;bmp_font_set_color(gray|(gray<<8)|(gray<<16));bmp_font_select(1);font_set_code(0);bmp_font_draw_string(ot,x+160,y+32,heading);
}
}
namespace turismo {
LicenseMenuScreenResult run_license_menu_screen(Platform& platform,const std::filesystem::path& data,LicenseMenu& menu,const LicenseMenuScreenOptions& options){
    BattleInputScope input_scope(platform,false);PrimitiveRenderer renderer;MenuRenderer painter(renderer,read_file(data/"GAMEFONT.DAT"));LicenseDescription descriptions(renderer,data);
    auto messages=Archive(read_file(data/"MESSAGES.DAT")).extract(6),hud=Archive(read_file(data/"MESSAGES.DAT")).extract(0);
    auto text=[](Bytes& b,unsigned at){if(at>=b.size() || std::find(b.begin()+at,b.end(),0)==b.end())throw std::runtime_error("Invalid license menu text");return reinterpret_cast<char*>(b.data()+at);};
    std::array<std::string,8> names;std::array<char*,8> pointers{};for(unsigned i=0;i<8;++i){names[i]=descriptions.title(menu.state().group*8+i);pointers[i]=names[i].data();}
    char empty=0;const unsigned offsets[]={license_menu_offset_g_gtmain_str_menu_records+0x14,license_menu_offset_g_gtmain_str_menu_start+9,0,license_menu_offset_g_gtmain_str_menu_records+0x22,license_menu_offset_g_gtmain_str_menu_records+8,license_menu_offset_g_rpl_lbl_4};
    std::array<ScrollMenuItem,6> items;for(unsigned i=0;i<6;++i){items[i]=menu.scroll().items[i];items[i].data=i==2?&empty:text(messages,offsets[i]);}
    auto background=Archive(read_file(data/"ARCADE2.DAT")).extract(5);renderer.upload_tim(background,384|(511<<16),448|(256<<16));
    // Keep badge storage outside the 320-wide background in the native renderer.
    renderer.upload_tim(license_badges,848|(256<<16),832|(256<<16));
    for(unsigned i=0;i<4;++i){native_lic_view_icons[i].tpage=29;native_lic_view_icons[i].uvclut=(0x4035u+i*64)<<16;}
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    MenuAudio audio(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);
    RaceMusic music(data);music.request(22,true);
    platform.clear_audio();struct Cleanup{Platform& platform;~Cleanup(){platform.clear_audio();ranks=nullptr;titles=nullptr;heading=nullptr;native_lic_view_state=nullptr;native_lic_view_menu.items=nullptr;native_lic_view_results_title=nullptr;}}cleanup{platform};
    auto buttons_now=[&]{auto pad=platform.pad();unsigned buttons=pad.buttons;if(pad.left_x<64)buttons|=0x80;if(pad.left_x>192)buttons|=0x20;if(pad.left_y<64)buttons|=0x10;if(pad.left_y>192)buttons|=0x40;return buttons;};
    auto previous=buttons_now();std::array<unsigned,16> repeat{};auto deadline=SDL_GetTicksNS();
    std::unique_ptr<LicenseRecordsMenu> records;SystemData system(data);
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return {LicenseMenuScreenStatus::Closed};
        auto buttons=buttons_now(),pressed=buttons&~previous;previous=buttons;unsigned repeated=0;
        for(unsigned i=0;i<16;++i){auto& hold=repeat[i];if(!(buttons&(1u<<i))){hold=0;continue;}if(++hold==15)repeated|=1u<<i;else if(hold==20){hold=15;repeated|=1u<<i;}}
        LicenseMenuStep step;
        if(records){auto child=records->update(pressed,repeated);step.sounds=std::move(child.sounds);if(child.back)records.reset();}
        else step=menu.update(pressed,repeated);
        if(step.action==LicenseMenuAction::Records && !options.records.empty()){
            records=std::make_unique<LicenseRecordsMenu>(data,system,options.records,menu.state().group,menu.state().test);records->update();step.action=LicenseMenuAction::None;
        }
        for(auto sound:step.sounds)audio.play(sound);
        auto state=menu.state();native_lic_view_state=reinterpret_cast<signed char*>(&state);native_lic_view_menu=menu.scroll();native_lic_view_menu.items=items.data();
        native_lic_view_test=state.test;native_lic_view_results_title=text(messages,license_menu_offset_g_gtmain_str_results_title);
        ranks=menu.ranks().data();titles=pointers.data();heading=text(hud,0x13f);blink_on=((0x00ffffffu>>(frame%33&31))&1);g_gtos_ui_pulse_frame=frame%17;
        const std::uint32_t clear[]={0x60000000u,0,320|(240<<16)};renderer.submit(clear);
        // g_gtmain_license_session_screen: {0,g_gtmain_license_title_buf,..,18}.
        const char* groups[]={"B","A","IA"};
        auto license_title=std::string(text(hud,0x136))+"/"+groups[std::min<unsigned>(state.group,2)]+"-"+std::to_string(state.test+1);
        if(records)records->draw(painter,frame);else {painter.render([&]{draw_menu_header(painter,license_title.c_str(),0,18);native_lic_view_draw(32,0,0,0,255);});menu.retain_scroll_animation(native_lic_view_menu);}
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_audio();platform.queue_audio(pcm);platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        auto music_pcm=music.render(static_cast<unsigned>(pcm.size()/2));
        if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(music_pcm);
        if(options.observe_music)options.observe_music(frame,music_pcm);
        if(records){if(options.observe_records)options.observe_records(frame,*records,shown());}else if(options.observe)options.observe(frame,menu,shown());
        if(step.action!=LicenseMenuAction::None)return {LicenseMenuScreenStatus::Command,step.action,step.test};
        if(options.max_frames && frame>=options.max_frames)return {LicenseMenuScreenStatus::FrameLimit};
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
