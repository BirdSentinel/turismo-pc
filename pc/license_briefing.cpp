#include "license_briefing.hpp"
#include <stdexcept>
namespace {thread_local std::vector<unsigned>* active_sounds=nullptr;}
extern "C" {
unsigned short native_lic_brief_g_gtmain_p1_pad_pressed=0,native_lic_brief_g_gtmain_p1_pad_held=0;
unsigned char native_lic_brief_g_gtmain_license_ui_phase=7;
signed char native_lic_brief_g_gtmain_license_ui_choice=0,native_lic_brief_g_gtmain_license_ui_choice_count=2;
signed char native_lic_brief_g_gtmain_license_desc_scroll_vel=0,native_lic_brief_g_gtmain_license_desc_scroll_subpx=0,native_lic_brief_g_gtmain_license_desc_scroll_row=0,native_lic_brief_g_gtmain_license_desc_scroll_max=0;
int native_lic_brief_license_screen_input();
void native_lic_brief_play_race_sfx(int id){active_sounds->push_back(id);}
}
namespace turismo {
LicenseBriefing::LicenseBriefing(unsigned limit):limit_(limit){if(limit>127)throw std::invalid_argument("License scroll limit");}
bool LicenseBriefing::input(unsigned pressed,unsigned held){
    native_lic_brief_g_gtmain_p1_pad_pressed=pressed;native_lic_brief_g_gtmain_p1_pad_held=held;
    native_lic_brief_g_gtmain_license_ui_choice=choice_;native_lic_brief_g_gtmain_license_ui_phase=blink_;
    native_lic_brief_g_gtmain_license_desc_scroll_row=row_;native_lic_brief_g_gtmain_license_desc_scroll_subpx=subpixel_;native_lic_brief_g_gtmain_license_desc_scroll_vel=velocity_;native_lic_brief_g_gtmain_license_desc_scroll_max=limit_;
    sounds_.clear();active_sounds=&sounds_;int result=native_lic_brief_license_screen_input();active_sounds=nullptr;
    choice_=native_lic_brief_g_gtmain_license_ui_choice;blink_=native_lic_brief_g_gtmain_license_ui_phase;
    row_=native_lic_brief_g_gtmain_license_desc_scroll_row;subpixel_=native_lic_brief_g_gtmain_license_desc_scroll_subpx;velocity_=native_lic_brief_g_gtmain_license_desc_scroll_vel;
    return result==1;
}
}
