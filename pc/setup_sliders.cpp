#include "setup_sliders.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
#include "../include/menu_input.h"
SettingSliderList native_setup_g_gtmain_active_slider_menu{};
int native_setup_g_gtmain_setup_selected_category=0,native_setup_g_gtmain_tune_setup_tab_index=0;
char* native_setup_g_gtmain_menu_runner_ptr=nullptr;
int native_setup_tune_setting_input();
void native_setup_menu_bgm_poll(){}
void native_setup_menu_set_fade_speed(int){}
}
namespace {thread_local turismo::SetupSliderStep* active=nullptr;}
extern "C" {
void native_setup_menu_play_sfx_gtmain(int sound){active->sounds.push_back(sound);}
int native_setup_tune_setting_write(int,int){active->action=turismo::SetupSliderAction::Apply;return 0;}
}
namespace turismo {
SetupSliders::SetupSliders(std::vector<SetupSliderValue> values,bool preserve_original_values){
    if(values.empty() || values.size()>8)throw std::invalid_argument("Invalid setup slider count");
    labels_.reserve(values.size());items_.reserve(values.size());
    for(const auto& item:values){
        if(item.min>item.max || (!preserve_original_values && (item.value<item.min || item.value>item.max)) || item.precision<0 || item.precision>3)
            throw std::invalid_argument("Invalid setup slider range/value");
        labels_.push_back(item.label);items_.push_back({labels_.back().c_str(),item.min,item.max,item.value,item.precision,item.flags,item.base});}
    list_.count=static_cast<signed char>(items_.size());list_.visible=std::min<signed char>(list_.count,2);list_.items=items_.data();
}
SetupSliderStep SetupSliders::update(std::uint16_t pressed,std::uint16_t held,std::uint16_t repeated){
    if(active)throw std::logic_error("Nested setup slider input");SetupSliderStep step;InputState input{};input.active=1;
    input.pressed=pressed;input.repeated=repeated;input.held=held;
    active=&step;native_setup_g_gtmain_menu_runner_ptr=reinterpret_cast<char*>(&input);native_setup_g_gtmain_active_slider_menu=list_;
    struct Reset {~Reset(){active=nullptr;native_setup_g_gtmain_menu_runner_ptr=nullptr;native_setup_g_gtmain_active_slider_menu.items=nullptr;}} reset;
    auto closed=native_setup_tune_setting_input();list_=native_setup_g_gtmain_active_slider_menu;
    if(closed && step.action!=SetupSliderAction::Apply)step.action=SetupSliderAction::Cancel;
    return step;
}
}
