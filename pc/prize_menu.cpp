#include "prize_menu.hpp"
#include "generated/native/prize_labels.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/machine_get.h"
#include "../include/menu_input.h"
char* native_prize_g_gtmain_menu_work_area=nullptr;
char* native_prize_g_gtmain_us_menu_work_area=nullptr;
int native_prize_g_gtmain_menu_runner_ptr=0;
GTScreenDescriptor native_prize_g_gtmain_championship_congrats_screen{},native_prize_machine_get_screen{};
char native_prize_g_gtmain_menu_exit_screen_desc[28]{};
char *native_prize_g_gtmain_str_press_any_button=nullptr,*native_prize_g_gtmain_str_total_credits=nullptr,*native_prize_g_gtmain_str_pole_position=nullptr,*native_prize_g_gtmain_loc_string_block=nullptr,*native_prize_g_gtmain_str_ordinal_1st_base=nullptr;
char* native_prize_g_gtmain_west_prize_rank_ptrs[7]{};
char native_prize_k_gtmain_west_credit_color_ids[4]={2,3,2,2};
char native_prize_k_gtmain_west_podium_color_table[4][4]={{2,2,3,3},{6,6,3,3},{0,4,0,4},{6,6,6,6}};
unsigned char native_prize_g_gtmain_prize_credit_color_index=0;
char native_prize_pulse_phase[1]{};
int native_prize_prize_result_update();
int native_prize_prize_result_draw_west(int,int,int,int,int);
void native_prize_format_credit_amount(int,char*);
int native_prize_fixed_number_text_width(int,char*);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
void native_prize_menu_bgm_poll(){}
void native_prize_machine_get_setup(MachineGetState*,int,GTScreenDescriptor*,int,int){}
}
namespace {thread_local turismo::PrizeStep* active=nullptr;}
extern "C" {
void native_prize_menu_play_sfx_gtmain(int sound){active->sounds.push_back(sound);}
int native_prize_menu_stack_push(int screen){
    using turismo::PrizeDestination;
    if(screen==reinterpret_cast<int>(&native_prize_g_gtmain_championship_congrats_screen))active->destination=PrizeDestination::Congratulations;
    else if(screen==reinterpret_cast<int>(&native_prize_machine_get_screen))active->destination=PrizeDestination::CarAward;
    else if(screen==reinterpret_cast<int>(native_prize_g_gtmain_menu_exit_screen_desc))active->destination=PrizeDestination::Exit;
    else throw std::logic_error("Unknown prize destination");return 0;
}
}
namespace turismo {
static_assert(offsetof(PrizeState,phase)==70 && offsetof(PrizeState,tick)==72 && offsetof(PrizeState,decrement)==20);
PrizeMenu::PrizeMenu(bool final,unsigned rank,unsigned amount,unsigned total,unsigned flags){
    if(rank>=6 || flags>3 || amount>2000000000u || total>2000000000u)throw std::invalid_argument("Invalid prize result");
    state_.flags=static_cast<std::uint8_t>(flags);state_.kind=final;state_.rank=static_cast<std::int8_t>(rank);
    state_.remaining=amount;state_.total=total;state_.gain=int(total)-int(amount);state_.decrement=1;
    char digits[32];native_prize_format_credit_amount(amount,digits);state_.remaining_width=static_cast<short>(native_prize_fixed_number_text_width(3,digits));
    native_prize_format_credit_amount(total,digits);auto width=native_prize_fixed_number_text_width(3,digits);
    native_prize_format_credit_amount(state_.gain,digits);state_.total_width=static_cast<short>(std::max(width,native_prize_fixed_number_text_width(3,digits)));
}
PrizeStep PrizeMenu::update(std::uint16_t pressed,std::uint16_t held){
    PrizeStep step;if(destination_!=PrizeDestination::None){step.destination=destination_;return step;}
    if(active)throw std::logic_error("Nested prize update");InputState input{};input.active=1;input.pressed=pressed;input.held=held;
    active=&step;native_prize_g_gtmain_menu_work_area=reinterpret_cast<char*>(&state_);native_prize_g_gtmain_menu_runner_ptr=reinterpret_cast<int>(&input);
    struct Reset {~Reset(){active=nullptr;native_prize_g_gtmain_menu_work_area=nullptr;native_prize_g_gtmain_menu_runner_ptr=0;}} reset;
    native_prize_prize_result_update();destination_=step.destination;return step;
}
PrizeDrawing::PrizeDrawing(PrimitiveRenderer& renderer,const std::filesystem::path& data):drawing(renderer,read_file(data/"GAMEFONT.DAT")),messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)){}
const char* PrizeDrawing::text(unsigned offset)const{
    if(offset>=messages_.size() || std::find(messages_.begin()+offset,messages_.end(),0)==messages_.end())throw std::runtime_error("Invalid prize text");return reinterpret_cast<const char*>(messages_.data()+offset);
}
void PrizeDrawing::draw(const PrizeMenu& menu,unsigned frame){
    auto state=menu.state();native_prize_g_gtmain_us_menu_work_area=reinterpret_cast<char*>(&state);
    native_prize_g_gtmain_loc_string_block=const_cast<char*>(text(0));
    native_prize_g_gtmain_str_press_any_button=const_cast<char*>(text(prize_offset_g_gtmain_str_press_any_button));
    native_prize_g_gtmain_str_total_credits=const_cast<char*>(text(prize_offset_g_gtmain_str_total_credits));
    native_prize_g_gtmain_str_pole_position=const_cast<char*>(text(prize_offset_g_gtmain_str_pole_position));
    for(unsigned i=0;i<7;++i)native_prize_g_gtmain_west_prize_rank_ptrs[i]=const_cast<char*>(text(prize_offset_g_gtmain_str_ordinal_1st_base+4*i));
    native_prize_g_gtmain_prize_credit_color_index=state.tick;native_prize_pulse_phase[0]=frame%16;
    struct Reset {~Reset(){native_prize_g_gtmain_us_menu_work_area=nullptr;}} reset;
    drawing.render([&]{auto title=text(0x9e9+((state.flags&1)?80:0));bmp_font_select(3);font_set_code(0);bmp_font_set_color(0x808080);
        bmp_font_draw_string(16,(320-drawing.font.width(3,title))/2,17,title);native_prize_prize_result_draw_west(32,0,0,0,255);});
}
}
