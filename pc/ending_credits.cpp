#include "ending_credits.hpp"
#include <stdexcept>
extern "C" {
#include "credits.h"
#include "ot_layer.h"
CreditItem native_ending_credit_items[296]{};
int native_ending_credits_first{},native_ending_credits_scroll{},native_ending_credits_hold{},native_ending_credits_fade{},native_ending_credits_phase{};
int native_ending_g_gtend_credits_color_titles{},native_ending_g_gtend_credits_color_heading{},native_ending_g_gtend_credits_color_person{},native_ending_g_gtend_credits_color_role{},native_ending_g_gtend_credits_color_subitem{};
void native_ending_credits_layout_build();
void native_ending_credits_reset();
void native_ending_credits_draw_text(OtLayer*);
void native_ending_credits_roll(OtLayer*);
int native_ending_credits_remaining_scroll();
}
namespace {
turismo::BitmapFont* measuring_font{};
turismo::EndingCreditsFrame* frame{};
int selected_font{};unsigned selected_color{};bool initialized{};
}
extern "C" int native_ending_font_measure_string_gtend(int font,char* text){return measuring_font->width(font,text);}
extern "C" void native_ending_font_select(int font){selected_font=font;}
extern "C" void native_ending_font_set_color(unsigned color){selected_color=color;}
extern "C" void native_ending_font_draw_string(unsigned long*,int x,int y,char* text){frame->text.push_back({x,y,selected_font,selected_color,text});}
extern "C" void native_ending_add_flat_rect(unsigned long*,const short* box,int){frame->boxes.push_back({box[0],box[1],box[2],box[3]});}
namespace turismo {
void reset_ending_credits(BitmapFont& font){
    measuring_font=&font;native_ending_credits_layout_build();measuring_font=nullptr;
    native_ending_credits_reset();initialized=true;
}
EndingCreditsFrame advance_ending_credits(bool skip){
    if(!initialized)throw std::logic_error("Ending credits not initialized");
    if(skip)native_ending_credits_phase=CREDITS_FADE;
    EndingCreditsFrame result;frame=&result;OtLayer layer{};
    result.scroll=native_ending_credits_scroll;result.fade=native_ending_credits_fade;
    result.remaining=native_ending_credits_remaining_scroll();result.phase=native_ending_credits_phase;
    native_ending_credits_draw_text(&layer);native_ending_credits_roll(&layer);
    result.done=native_ending_credits_fade>=300;frame=nullptr;return result;
}
}
