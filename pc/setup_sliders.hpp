#pragma once
#include "formats.hpp"
#include <string>
#include <vector>
extern "C" {
#include "../src/GTMAIN/setting_slider.h"
}
namespace turismo {
struct SetupSliderValue {std::string label;short min,max,value;char precision=0;unsigned char flags=0;short base=0;};
enum class SetupSliderAction {None,Apply,Cancel};
struct SetupSliderStep {SetupSliderAction action=SetupSliderAction::None;std::vector<unsigned> sounds;};
// Draft values: the owning setup page writes them into the car only on Apply.
class SetupSliders {
public:
    explicit SetupSliders(std::vector<SetupSliderValue>,bool preserve_original_values=false);
    SetupSliders(const SetupSliders&)=delete;
    SetupSliders& operator=(const SetupSliders&)=delete;
    SetupSliderStep update(std::uint16_t pressed=0,std::uint16_t held=0,std::uint16_t repeated=0);
    unsigned selected()const{return list_.cursor;}
    std::span<const SettingSlider> values()const{return items_;}
    const SettingSliderList& list()const{return list_;}
private:
    std::vector<std::string> labels_;
    std::vector<SettingSlider> items_;
    SettingSliderList list_{};
};
}
