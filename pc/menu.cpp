#include "menu.hpp"
#include "../include/texture_sprite.h"
#include <stdexcept>
#include <algorithm>
#include <cstdlib>
extern "C" {
int scroll_menu_poll(ScrollMenu*,unsigned short*);
void scroll_menu_draw(int,void*,int,int,int,int,int,int);
signed char blink_on=0, g_gtos_ui_pulse_frame=0;
}
namespace turismo {
namespace {
thread_local MenuRenderer* active=nullptr;
struct Scope {
    Scope(MenuRenderer& rt) { if(active) throw std::logic_error("Nested menu operation"); active=&rt; }
    ~Scope() { active=nullptr; }
};
void validate(const ScrollMenu& m) {
    if(!m.items || m.count<1 || m.rows<1 || m.rows>m.count || m.rows>22 || m.selected<0 || m.selected>=m.count)
        throw std::invalid_argument("Invalid scroll menu dimensions or selection");
}
unsigned xy(int x,int y) { return (unsigned(x)&65535)|(unsigned(y)<<16); }
void packet(int ot,std::initializer_list<std::uint32_t> words) {
    std::vector<std::uint32_t> copy(words);
    auto* rt=active;
    rt->enqueue(ot,[rt,copy=std::move(copy)] { rt->renderer.submit(copy); });
}
}
MenuRenderer::MenuRenderer(PrimitiveRenderer& r):renderer(r),font(r) {}
MenuRenderer::MenuRenderer(PrimitiveRenderer& r,std::span<const std::uint8_t> atlas):renderer(r),font(r,atlas) {}
void MenuRenderer::enqueue(int bucket,std::function<void()> job) { jobs_[bucket].push_back(std::move(job)); }
int MenuRenderer::invoke(const std::function<int()>& callback,const std::function<void(int)>& play_sound) {
    Scope scope(*this); sound=play_sound; return callback();
}
void MenuRenderer::render(const std::function<void()>& callback) {
    Scope scope(*this); jobs_.clear(); callback();
    for(auto& [bucket,jobs]:jobs_) for(auto it=jobs.rbegin();it!=jobs.rend();++it) (*it)();
    jobs_.clear();
}
int MenuRenderer::poll(ScrollMenu& m,::PadState& pad,const std::function<void(int)>& callback) {
    validate(m); Scope scope(*this); sound=callback;
    return scroll_menu_poll(&m,reinterpret_cast<unsigned short*>(&pad));
}
MenuLayout MenuRenderer::draw(ScrollMenu& m,int x,int y,int brightness,unsigned frame) {
    validate(m); Scope scope(*this); jobs_.clear();
    g_gtos_ui_pulse_frame=frame%17;
    blink_on=((0x00ffffffu>>(frame%33 &31))&1);
    MenuLayout layout{};
    scroll_menu_draw(0,&m,x,y,0,brightness,1,reinterpret_cast<int>(&layout));
    for(auto& [bucket,jobs]:jobs_) for(auto it=jobs.rbegin();it!=jobs.rend();++it) (*it)();
    jobs_.clear();
    return layout;
}
}
extern "C" {
void menu_play_sfx(int sound) { if(turismo::active->sound) turismo::active->sound(sound); }
void play_sfx_sample(int sound,int,int,int) {menu_play_sfx(sound);}
void* add_rect_outline(int ot,const short* rect,unsigned color) {
    int x0=std::min(rect[0],rect[2]),x1=std::max(rect[0],rect[2]);
    int y0=std::min(rect[1],rect[3]),y1=std::max(rect[1],rect[3]);
    auto strip=[&](int x,int y,int w,int h) {
        turismo::packet(ot,{0x60000000u|(color&0x02ffffffu),turismo::xy(x,y),unsigned(w)|(unsigned(h)<<16)});
    };
    // Axis-aligned original line edges, preserving corner coverage once.
    if(x0==x1 || y0==y1)strip(x0,y0,x1-x0+1,y1-y0+1);
    else {
        strip(x0,y0,x1-x0+1,1);strip(x0,y1,x1-x0+1,1);
        if(y1-y0>=2){strip(x0,y0+1,1,y1-y0-1);strip(x1,y0+1,1,y1-y0-1);}
    }
    return nullptr;
}
void bmp_font_select(int font) { turismo::active->selected_font=font; }
void font_set_code(int flags) { turismo::active->semitransparent=(flags&2)!=0; }
void bmp_font_set_color(unsigned rgb) { turismo::active->rgb=rgb; }
void menu_font_draw_mono_string(int ot,int x,int y,const char* text) {
    auto* rt=turismo::active;auto font=rt->selected_font,rgb=rt->rgb;std::string copy(text);
    rt->enqueue(ot,[rt,font,rgb,x,y,copy=std::move(copy)]{rt->font.draw_mono(font,x,y,copy,rgb);});
}
int bmp_font_draw_string(int ot,int x,int y,const char* text) {
    auto* rt=turismo::active;
    auto font=rt->selected_font, rgb=rt->rgb; auto semi=rt->semitransparent;
    std::string copy(text);
    rt->enqueue(ot,[rt,font,rgb,semi,x,y,copy] { rt->font.draw(font,x,y,copy,rgb,semi); });
    return x+rt->font.width(font,copy);
}
int draw_text_kerned(int ot,int x,int y,const char* text,int spacing) {
    auto* rt=turismo::active;auto font=rt->selected_font,rgb=rt->rgb;auto semi=rt->semitransparent;
    std::string copy(text);
    rt->enqueue(ot,[rt,font,rgb,semi,x,y,copy,spacing]{rt->font.draw(font,x,y,copy,rgb,semi,spacing);});
    return x+rt->font.width(font,copy)+int(copy.size())*(spacing-1);
}
void* add_draw_mode(int ot,unsigned mode) {
    turismo::packet(ot,{0xe1000000u|(mode&0x7ff)}); return nullptr;
}
void* add_sprt(int ot,unsigned xy,unsigned uv,unsigned wh,unsigned color) {
    // The primitive helper selects modulation from bit 24, as in add_sprt.c.
    turismo::packet(ot,{0x65000000u^color,xy,uv,wh}); return nullptr;
}
void* add_rect_f4(int ot,const short* rect,unsigned color) {
    int x0=rect[0],y0=rect[1],x1=rect[2],y1=rect[3];
    bool cx=x1<x0,cy=y1<y0;
    x0+=cx; x1+=!cx; y0+=cy; y1+=!cy;
    turismo::packet(ot,{0x29000000u^color,turismo::xy(x0,y0),
        turismo::xy(x1,y0),turismo::xy(x0,y1),turismo::xy(x1,y1)}); return nullptr;
}
void* add_poly_f3(int ot,const short* p,unsigned color) {
    turismo::packet(ot,{0x20000000u|(color&0x00ffffff),turismo::xy(p[0],p[1]),turismo::xy(p[2],p[3]),turismo::xy(p[4],p[5])}); return nullptr;
}
// draw_gradient_rect.c add_poly_g4: POLY_G4 (code 0x38), one colour per corner.
void* native_add_poly_g4(int ot,const short* p,const void* rgb) {
    const auto* c=static_cast<const std::uint32_t*>(rgb);
    turismo::packet(ot,{0x38000000u|(c[0]&0xffffff),turismo::xy(p[0],p[1]),c[1]&0xffffff,turismo::xy(p[2],p[3]),
        c[2]&0xffffff,turismo::xy(p[4],p[5]),c[3]&0xffffff,turismo::xy(p[6],p[7])}); return nullptr;
}
void draw_sprite_scaled(TextureSprite* s,int ot,int x,int y,unsigned char shade,int scale) {
    int w=(scale*s->w)>>7,h=(scale*s->h)>>7;
    unsigned u=s->uvclut&255,v=(s->uvclut>>8)&255;
    unsigned right=(u+s->w-1)&255,bottom=(v+s->h-1)&255;
    turismo::packet(ot,{0x2c000000u|shade|(shade<<8)|(shade<<16),turismo::xy(x,y),s->uvclut,
        turismo::xy(x+w,y),right|(v<<8)|(unsigned(s->tpage)<<16),turismo::xy(x,y+h),u|(bottom<<8),
        turismo::xy(x+w,y+h),right|(bottom<<8)});
}
}
extern "C" int menu_palette_color(int,int);
namespace turismo {
void draw_menu_header(MenuRenderer& drawing,const char* title,int flags,int palette,int x,int y){
    // GTOS menu_draw_screen.c, bitmap-header path (race_menu_set_root and
    // menu_run set use_bmp_header): title, underline and banner bar in OT+4.
    if(!title)return;
    if(active!=&drawing)throw std::logic_error("Menu header outside its render pass");
    int t=std::min(std::abs(y),180);t=(180-t)*255/180;int bright=t>>1;
    bmp_font_select(3);font_set_code(2);bmp_font_set_color(unsigned(bright)|(unsigned(bright)<<8)|(unsigned(bright)<<16));
    int width=drawing.font.width(3,title),tx=x+((320-width)>>1),ty=y+17;bool centered=false;
    auto align=static_cast<signed char>(flags>>8);
    if(!align)tx=x+16;else if(align==3){ty=y+109;centered=true;}
    bmp_font_draw_string(16,tx,ty,title);
    short underline[]={short(tx),short(ty+24),short(tx+width-1),short(ty+24)};add_rect_f4(16,underline,unsigned(t)&255);
    auto color=unsigned(menu_palette_color(palette,t));
    if(!centered){short bar[]={short(x),short(y),short(x+319),short(y+27)};add_rect_f4(16,bar,color);}
    else{short left[]={short(x),short(ty+13),short(tx-3),short(ty+14)};add_rect_f4(16,left,color);
        int left_w=tx-x,rx=x-(left_w-322);short right[]={short(rx),short(ty+13),short(rx+left_w-3),short(ty+14)};add_rect_f4(16,right,color);}
}
}
