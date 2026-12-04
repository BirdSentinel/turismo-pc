#pragma once
#include "simulation_navigation.hpp"
namespace turismo {
struct SimulationWidget {unsigned type;SimulationArea area;};
struct SimulationLayoutOptions {bool hide_car_spec=false,hifi_locked=true;unsigned language=0;};
struct SimulationLayout {
    std::vector<SimulationArea> links;
    std::vector<SimulationWidget> widgets;
    static unsigned widget_type(std::string_view,const SimulationLayoutOptions& = {});
    explicit SimulationLayout(const SimulationPage&,const SimulationLayoutOptions& = {});
    // Widget focus rectangles precede the page links, as in page_build_hit_rects.
    std::vector<SimulationNavRect> navigation(std::span<const SimulationNavRect> widget_rectangles={})const;
    std::string_view link_at(int x,int y)const;
};
}
