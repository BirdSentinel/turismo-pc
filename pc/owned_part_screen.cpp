#include "owned_part_screen.hpp"
#include "menu.hpp"
#include "menu_audio_scope.hpp"
#include "chart_drawing.hpp"
#include <algorithm>
#include <cstdio>
#include <stdexcept>
extern "C" {
void scroll_menu_draw(int,void*,int,int,int,int,int,int);
void native_setup_draw_help(int,const char*,int,int,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
void* add_sprt(int,unsigned,unsigned,unsigned,unsigned);
void* add_draw_mode(int,unsigned);
extern signed char blink_on,g_gtos_ui_pulse_frame;
}
namespace turismo {
namespace {
struct OwnedRowDefinition {unsigned flags,label,help;};
struct OwnedDefinition {unsigned category,title,preview;std::vector<OwnedRowDefinition> rows;};
struct OwnedPreview {unsigned page,wh,uv;};
#include "generated/native/owned_part_labels.hpp"
#include "generated/native/owned_part_previews.hpp"
const char* text(const Bytes& data,unsigned offset){
    if(offset>=data.size() || std::find(data.begin()+offset,data.end(),0)==data.end())throw std::runtime_error("Invalid owned-part text offset");
    return reinterpret_cast<const char*>(data.data()+offset);
}
}
OwnedPartResult run_owned_part_screen(Platform& platform,const std::filesystem::path& data,const SimulationState& inventory,CarSettings& car,unsigned category,const OwnedPartScreenOptions& options){
    BattleInputScope input_scope(platform,false);CarDatabase database(data);
    auto choices=owned_part_choices(database,inventory,car,category);
    std::optional<ChartDrawing> chart_drawing;CarCharts base_chart;std::vector<std::optional<CarCharts>> part_charts;
    if(category==27 || category==35){chart_drawing.emplace(data);base_chart=car_charts(database,car);part_charts.resize(choices.size());
        for(unsigned i=0;i<choices.size();++i){auto preview=car;if(!fit_owned_part(database,inventory,preview,category,i))continue;
            part_charts[i]=car_charts(database,preview);const auto& bounds=part_charts[i]->dyno;
            base_chart.dyno.max_rpm=std::max(base_chart.dyno.max_rpm,bounds.max_rpm);
            base_chart.dyno.max_power=std::max(base_chart.dyno.max_power,bounds.max_power);
            base_chart.dyno.max_torque=std::max(base_chart.dyno.max_torque,bounds.max_torque);}
    }
    auto definition=std::find_if(std::begin(owned_definitions),std::end(owned_definitions),[&](auto& d){return d.category==category;});
    if(definition==std::end(owned_definitions) || definition->rows.size()!=choices.size())throw std::runtime_error("Missing owned-part layout");
    Archive pit_assets(read_file(data/"PITMENU.DAT"));auto messages=Archive(read_file(data/"MESSAGES.DAT")).extract(6),help=pit_assets.extract(24);
    PrimitiveRenderer renderer;MenuRenderer drawing(renderer,read_file(data/"GAMEFONT.DAT"));
    // Original pit_menu_assets uploads the two part atlases at pages 23/24.
    renderer.upload_tim(pit_assets.extract(19),0x1f001c0,0x10001c0);
    renderer.upload_tim(pit_assets.extract(20),0x1f00200,0x1000200);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    std::vector<ScrollMenuItem> rows;for(unsigned i=0;i<choices.size();++i){auto row=definition->rows[i];rows.push_back({static_cast<unsigned char>((row.flags&255)|(choices[i].enabled?0:0x40)),static_cast<unsigned char>(row.flags>>8),const_cast<char*>(text(messages,row.label))});}
    // Original g_gtmain_tune_part_list_menu defaults and original init reset.
    ScrollMenu menu{static_cast<signed char>(rows.size()),0,static_cast<signed char>(rows.size()),6,rows.data(),2,12,4,1,0};
    MenuAudioScope audio_scope(platform,data,options.shared_audio);auto& audio=audio_scope.audio();
    auto play=[&](unsigned sound){audio.play(sound);if(options.play_sound)options.play_sound(sound);};
    auto buttons_now=[&]{auto pad=platform.pad(0);auto buttons=pad.buttons;
        if(pad.left_x<64)buttons|=Left;if(pad.left_x>192)buttons|=Right;if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;return buttons;};
    std::uint16_t previous=buttons_now();std::array<unsigned,16> repeat{};auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return OwnedPartResult::Closed;
        auto buttons=buttons_now();std::uint16_t repeated=0;for(unsigned i=0;i<16;++i){auto bit=1u<<i;auto& hold=repeat[i];if(!(buttons&bit)){hold=0;continue;}if(++hold==15)repeated|=bit;else if(hold==20){hold=15;repeated|=bit;}}
        ::PadState input{};input.trig=buttons&~previous;input.rep=repeated;previous=buttons;
        int selected=drawing.poll(menu,input,[&](int sound){play(sound);});
        if(selected==SCROLL_MENU_CANCEL)play(2);else if(selected>=0){
            if(!fit_owned_part(database,inventory,car,category,selected))throw std::runtime_error("Selected owned part became unavailable");play(4);}
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        g_gtos_ui_pulse_frame=frame%17;blink_on=((0x00ffffffu>>(frame%33 &31))&1);
        auto height=menu.rows*menu.item_height+(menu.rows-1)*menu.item_gap;
        auto x=(category==27 || category==35)?120:160,y=(category==27 || category==35)?126-height:112-(height>>1);
        drawing.render([&]{font_set_code(0);bmp_font_select(3);bmp_font_set_color(0x808080);auto title=text(help,definition->title);
            bmp_font_draw_string(16,(320-drawing.font.width(3,title))/2,17,title);
            MenuLayout layout{};scroll_menu_draw(32,&menu,x,y,0,255,1,reinterpret_cast<int>(&layout));
            if(category==34){bmp_font_select(2);for(unsigned i=0;i<rows.size();++i){auto shade=static_cast<unsigned char>(layout.alpha[i]);bmp_font_set_color(shade|(shade<<8)|(shade<<16));
                auto flags=rows[i].param;if(flags&4){auto normal=text(messages,0xfd5);bmp_font_draw_string(32,152-drawing.font.width(2,normal),layout.y[i],normal);}
                else {char label[32];std::snprintf(label,sizeof(label),text(messages,0xfe3),text(messages,flags&1?0x10a0:0x10af));bmp_font_draw_string(32,128,layout.y[i],label);
                    std::snprintf(label,sizeof(label),text(messages,0xfdd),text(messages,flags&2?0x10a0:0x10af));bmp_font_draw_string(32,32,layout.y[i],label);}}}
            const auto& preview=owned_previews[definition->preview];unsigned shade=category==27?0:category==35?31:127;
            add_sprt(32,180|(80<<16),preview.uv,preview.wh,0x03000000u|shade|(shade<<8)|(shade<<16));
            add_draw_mode(32,preview.page|0x220);
            native_setup_draw_help(32,text(help,definition->rows[menu.selected].help),0,0,255);
        });
        if(chart_drawing)chart_drawing->comparison(drawing,base_chart,part_charts[menu.selected]?&*part_charts[menu.selected]:nullptr);
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        pump_menu_music(platform,options.shared_music,static_cast<unsigned>(pcm.size()/2),frame,options.observe_music);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};if(options.observe)options.observe(frame,menu.selected,choices,shown());
        if(selected==SCROLL_MENU_CANCEL)return OwnedPartResult::Cancelled;if(selected>=0)return OwnedPartResult::Applied;
        if(options.max_frames && frame>=options.max_frames)return OwnedPartResult::FrameLimit;
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
