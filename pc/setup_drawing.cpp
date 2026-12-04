#include "setup_drawing.hpp"
#include "generated/native/setup_labels.hpp"
#include "generated/native/setup_help_labels.hpp"
#include "owned_part_choices.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
extern "C" {
struct SetupIcon {std::uint8_t used,page;std::uint16_t u,v,pad,w,h;std::uint32_t uv;};
extern SetupIcon native_setup_draw_icons[38];
SetupIcon native_setup_draw_digits[11]{};
char native_setup_draw_icon7_page=0;
unsigned native_setup_draw_icon7_wh=0,native_setup_draw_icon7_uv=0;
void native_setup_draw_list(int,SettingSliderList*,int,int,int,int);
void native_setup_draw_setup_page_draw(int,void*,int,int,int,int,int);
void native_setup_draw_help(int,const char*,int,int,int);
void native_setup_draw_category_icons(int,void*,int,int,int,int,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
int draw_text_kerned(int,int,int,const char*,int),native_results_menu_palette_color_gtmain(int,int);
extern signed char blink_on,g_gtos_ui_pulse_frame;
}
namespace turismo {
namespace {
struct OwnedRowDefinition {unsigned flags,label,help;};
struct OwnedDefinition {unsigned category,title,preview;std::vector<OwnedRowDefinition> rows;};
struct PartsGroupRow {unsigned definition,label,help;};
struct PartsGroupDefinition {unsigned title,color;std::vector<PartsGroupRow> rows;};
#include "generated/native/owned_part_labels.hpp"
#include "generated/native/parts_group_labels.hpp"
}
SetupDrawing::SetupDrawing(PrimitiveRenderer& renderer,const std::filesystem::path& data):drawing(renderer,read_file(data/"GAMEFONT.DAT")),messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)){
    static_assert(sizeof(Icon)==16 && sizeof(SetupIcon)==16);std::memcpy(icons_.data(),native_setup_draw_icons,sizeof(icons_));
    Archive archive(read_file(data/"PITMENU.DAT"));unsigned palette=0;
    help_=archive.extract(24);
    for(unsigned i=0;i<17;++i){auto& icon=icons_[i];unsigned row=icon.used?palette++:23;
        unsigned clut=icon.used?(row<<6)|32:32;
        icon.uv=(icon.u&255)|((icon.v&255)<<8)|(clut<<16);
        unsigned x=(icon.page&15)*64+icon.u/4,y=(icon.page>=16?256:0)+icon.v;
        renderer.upload_tim(archive.extract(i),512|(row<<16),x|(y<<16));}
    renderer.upload_tim(archive.extract(17),512|(palette<<16),532);
    for(unsigned i=17;i<28;++i){auto& icon=icons_[i];icon.uv=(icon.u&255)|((icon.v&255)<<8)|(((palette<<6)|32)<<16);}
    ++palette;renderer.upload_tim(archive.extract(18),512|(palette<<16),0x380218);
    for(unsigned i=0;i<10;++i){auto& icon=icons_[28+i];auto row=palette+(i%2?5:i/2);
        icon.uv=(icon.u&255)|((icon.v&255)<<8)|(((row<<6)|32)<<16);}
}
const char* SetupDrawing::text(unsigned offset)const{
    if(offset>=messages_.size() || std::find(messages_.begin()+offset,messages_.end(),0)==messages_.end())throw std::runtime_error("Invalid setup text offset");
    return reinterpret_cast<const char*>(messages_.data()+offset);
}
std::string_view SetupDrawing::setting_title(CarSetupKind kind)const{
    constexpr unsigned offsets[]={0x60,0x6d,0x7e,0x9c,0x8d,0xa8,0xb0,0xbf,0xd1};
    auto index=static_cast<unsigned>(kind);if(index>=9)throw std::invalid_argument("Invalid setup title");
    return text(setup_offset_g_tune_txt_80076F70+offsets[index]);
}
std::string_view SetupDrawing::page_help(const SetupNavigation& navigation)const{
    constexpr unsigned starts[]={0,6,8};
    // Original US setup_suspension_help/setup_engine_help/setup_aero_help.
    constexpr unsigned back[]={0xee,0xd5,0xc0,0x90,0xa9,0x7b,0x5f,0x41,0x24};
    auto offset=navigation.in_page()?setup_help_g_tune_txt_800766D0-back[starts[navigation.category()]+navigation.selected()]:setup_help_g_gtmain_us_str_tune_setup_help;
    if(offset>=help_.size() || std::find(help_.begin()+offset,help_.end(),0)==help_.end())throw std::runtime_error("Invalid setup help offset");
    return reinterpret_cast<const char*>(help_.data()+offset);
}
void SetupDrawing::draw_page(const SetupNavigation& navigation,const std::array<SetupPageValue,9>& values,unsigned frame){
    direction_=timer_=0;previous_items_=nullptr;
    struct Pair {const char* label;short front,rear;signed char precision,unit;};
    struct Single {const char* label;short value;signed char precision,unit;};
    struct Gears {const char* label;signed char count;const char* names[8];short values[8];};
    struct Entry {signed char kind;unsigned char padding[3];void* data;};
    struct Page {signed char count,selected;unsigned char padding[2];Entry* entries;const char* title;const char* front;const char* rear;unsigned char count2,r,g,b;};
    static_assert(sizeof(Pair)==12 && sizeof(Single)==8 && sizeof(Gears)==56 && sizeof(Entry)==8 && sizeof(Page)==24);
    // The reconstructed setup_suspension initializer swaps these two labels:
    // 0x8d is Stabilizer, while the fourth row contains camber in degrees.
    constexpr unsigned offsets[]={0x60,0x6d,0x7e,0x9c,0x8d,0xa8,0xb0,0xbf,0xd1};
    constexpr signed char precision[]={1,0,0,1,0,0},unit[]={1,2,5,3,5,5};
    const auto base=setup_offset_g_tune_txt_80076F70;std::array<Pair,7> pairs{};std::array<Entry,9> entries{};
    for(unsigned i=0;i<6;++i){pairs[i]={text(base+offsets[i]),values[i].values[0],values[i].values[1],precision[i],unit[i]};entries[i].data=&pairs[i];}
    Single boost{text(base+offsets[6]),values[6].values[0],0,5};entries[6]={1,{},&boost};
    if(values[7].count<1 || values[7].count>8)throw std::invalid_argument("Invalid setup page gear count");
    Gears gears{};gears.label=text(base+offsets[7]);gears.count=static_cast<signed char>(values[7].count);
    for(unsigned i=0;i<values[7].count;++i){gears.names[i]=text(setup_offset_g_gtmain_str_ordinal_1st_base+(i+1==values[7].count?28:i*4));gears.values[i]=values[7].values[i];}
    entries[7]={2,{},&gears};pairs[6]={text(base+offsets[8]),values[8].values[0],values[8].values[1],2,0};entries[8].data=&pairs[6];
    for(unsigned i=0;i<9;++i)if(!values[i].enabled)entries[i].kind|=0x20;
    constexpr unsigned starts[]={0,6,8},counts[]={6,2,1},titles[]={0,12,19};constexpr unsigned colors[]={0xfce484,0x006cfc,0xfc6c24};
    auto category=navigation.category();auto color=colors[category];
    Page page{static_cast<signed char>(counts[category]),static_cast<signed char>(navigation.selected()),{},entries.data()+starts[category],text(base+titles[category]),category==1?"":text(base+0x3d),category==1?"":text(base+0x47),static_cast<unsigned char>(counts[category]),static_cast<unsigned char>(color),static_cast<unsigned char>(color>>8),static_cast<unsigned char>(color>>16)};
    std::memcpy(native_setup_draw_icons,icons_.data(),sizeof(icons_));g_gtos_ui_pulse_frame=frame%17;
    struct IconItem {signed char selected,unselected,width;};
    struct IconMenu {signed char count,visible,padding[2];IconItem* items;Icon* sprites;signed char step,cursor,previous,direction,timer;};
    IconItem icon_items[]={{0,1,32},{2,3,32},{4,5,32}};
    IconMenu icon_menu{3,3,{},icon_items,icons_.data()+28,32,static_cast<signed char>(category),previous_category_,category_direction_,category_timer_};
    static_assert(offsetof(IconMenu,cursor)==13);
    auto help=page_help(navigation);blink_on=((0x00ffffffu>>(frame%33 &31))&1);
    // tune_setup_screen: {0,g_gtmain_str_tune_setup_title (pit bank+0x68),..,9}.
    auto setup_title=reinterpret_cast<const char*>(help_.data()+0x68);
    drawing.render([&]{draw_menu_header(drawing,setup_title,0,9);native_setup_draw_category_icons(32,&icon_menu,32,56,0,255,navigation.in_page()?0:1);
        native_setup_draw_setup_page_draw(32,&page,64,56,0,255,navigation.in_page()?1:0);
        native_setup_draw_help(32,help.data(),0,0,255);});
    previous_category_=static_cast<signed char>(category);category_direction_=icon_menu.direction;category_timer_=icon_menu.timer;
}
void SetupDrawing::draw(const SetupSliders& sliders,std::string_view title,unsigned frame){
    auto list=sliders.list();if(previous_items_!=list.items){direction_=timer_=0;previous_items_=list.items;}
    list.scroll_dir=direction_;list.scroll_timer=timer_;
    std::memcpy(native_setup_draw_icons,icons_.data(),sizeof(icons_));std::memcpy(native_setup_draw_digits,icons_.data()+17,sizeof(native_setup_draw_digits));
    const auto& icon=icons_[7];native_setup_draw_icon7_page=icon.page;native_setup_draw_icon7_wh=icon.w|(unsigned(icon.h)<<16);native_setup_draw_icon7_uv=icon.uv;
    g_gtos_ui_pulse_frame=frame%17;blink_on=((0x00ffffffu>>(frame%33 &31))&1);
    std::string heading(title);
    drawing.render([&]{draw_menu_header(drawing,heading.c_str(),0x200,9); // g_gtmain_setup_slider_screen_desc
        native_setup_draw_list(32,&list,16,48,0,255);});
    direction_=list.scroll_dir;timer_=list.scroll_timer;
}
void SetupDrawing::draw_parts(const PartsNavigation& navigation,const CarDatabase& db,const CarSettings& car,unsigned frame){
    direction_=timer_=0;previous_items_=nullptr;
    struct Entry {signed char kind;unsigned char padding[3];void* data;};
    struct Page {signed char count,selected;unsigned char padding[2];Entry* entries;const char* title;const char* front;const char* rear;unsigned char count2,r,g,b;};
    struct IconItem {signed char selected,unselected,width;};
    struct IconMenu {signed char count,visible,padding[2];IconItem* items;Icon* sprites;signed char step,cursor,previous,direction,timer;};
    const auto group=navigation.group();const auto& definition=parts_groups[group];
    std::array<std::array<const char*,2>,6> labels{};std::array<Entry,6> entries{};
    for(unsigned i=0;i<definition.rows.size();++i){auto row=definition.rows[i];const auto& part=owned_definitions[row.definition];
        auto stage=fitted_part_stage(db,car,part.category);
        // Tire option rows use the original compound permutation, unlike
        // the ascending type byte stored in CARINF.
        constexpr unsigned tire_order[]={0,4,2,3,1,8,6,7,5};
        unsigned index=stage?(part.category==34?tire_order[*stage]:*stage):0;
        labels[i]={text(row.label),stage?text(part.rows.at(index).label):"----"};entries[i]={3,{},labels[i].data()};
    }
    auto count=static_cast<signed char>(definition.rows.size());auto color=definition.color;
    Page page{count,static_cast<signed char>(navigation.selected()),{},entries.data(),text(definition.title),"","",static_cast<unsigned char>(count),static_cast<unsigned char>(color),static_cast<unsigned char>(color>>8),static_cast<unsigned char>(color>>16)};
    IconItem icon_items[]={{0,1,32},{2,3,32},{6,7,32},{8,9,32}};
    IconMenu icons{4,4,{},icon_items,icons_.data()+28,32,static_cast<signed char>(group),previous_parts_group_,parts_direction_,parts_timer_};
    auto offset=navigation.in_page()?definition.rows[navigation.selected()].help:parts_group_help;
    if(offset>=help_.size() || std::find(help_.begin()+offset,help_.end(),0)==help_.end())throw std::runtime_error("Invalid parts group help");
    auto help=reinterpret_cast<const char*>(help_.data()+offset);auto name=db.model_name(car);
    std::string car_name(name);g_gtos_ui_pulse_frame=frame%17;blink_on=((0x00ffffffu>>(frame%33 &31))&1);
    drawing.render([&]{font_set_code(0);bmp_font_select(1);bmp_font_set_color(native_results_menu_palette_color_gtmain(7,127));
        draw_text_kerned(32,24,40,car_name.c_str(),0);
        native_setup_draw_category_icons(32,&icons,32,56,0,255,navigation.in_page()?0:1);
        native_setup_draw_setup_page_draw(32,&page,64,56,0,255,navigation.in_page()?1:0);
        native_setup_draw_help(32,help,0,0,255);});
    previous_parts_group_=static_cast<signed char>(group);parts_direction_=icons.direction;parts_timer_=icons.timer;
}
}
