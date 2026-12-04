#pragma once
#include "menu.hpp"
#include "setup_sliders.hpp"
#include "setup_page_values.hpp"
#include "parts_navigation.hpp"
namespace turismo {
class SetupDrawing {
public:
    SetupDrawing(PrimitiveRenderer&,const std::filesystem::path& data);
    void draw(const SetupSliders&,std::string_view title,unsigned frame);
    void draw_page(const SetupNavigation&,const std::array<SetupPageValue,9>&,unsigned frame);
    void draw_parts(const PartsNavigation&,const CarDatabase&,const CarSettings&,unsigned frame);
    std::string_view setting_title(CarSetupKind)const;
    std::string_view page_help(const SetupNavigation&)const;
    MenuRenderer drawing;
private:
    struct Icon {std::uint8_t used,page;std::uint16_t u,v,pad,w,h;std::uint32_t uv;};
    std::array<Icon,38> icons_{};
    signed char direction_=0,timer_=0;
    signed char previous_category_=0,category_direction_=0,category_timer_=0;
    signed char previous_parts_group_=0,parts_direction_=0,parts_timer_=0;
    const SettingSlider* previous_items_=nullptr;
    Bytes messages_;
    Bytes help_;
    const char* text(unsigned offset)const;
};
}
