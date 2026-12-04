#include "simulation_layout.hpp"
extern "C" {
extern char simulation_hide_carspec2_link,simulation_hifi_mode_locked;
int simulation_lang_unit_mode;
int simulation_widget_type_from_name(char*);
int simulation_strcasecmp(const char* a,const char* b){
    auto lower=[](unsigned char c){return c>='A' && c<='Z'?c+32:int(c);};
    while(*a && lower(*a)==lower(*b)){++a;++b;}return lower(*a)-lower(*b);
}
}
namespace turismo {
unsigned SimulationLayout::widget_type(std::string_view name,const SimulationLayoutOptions& options){
    simulation_hide_carspec2_link=options.hide_car_spec;simulation_hifi_mode_locked=options.hifi_locked;
    simulation_lang_unit_mode=options.language;std::string terminated(name);
    return simulation_widget_type_from_name(terminated.data());
}
SimulationLayout::SimulationLayout(const SimulationPage& page,const SimulationLayoutOptions& options){
    for(const auto& area:page.areas){auto type=widget_type(area.target,options);
        if(type==56)links.push_back(area);
        else{
            if(type)widgets.push_back({type,area});
            if((type>=1 && type<=10) || type==14 || type==11){
                auto link=area;link.target=type==11?"LIST_MODE2":"LIST_MODE1";links.push_back(std::move(link));
            }
        }
    }
    // Each MAP tag appends a distinct group, even if its name was used before.
    // Keeping stream order therefore preserves the original hit-test priority.
}
std::vector<SimulationNavRect> SimulationLayout::navigation(std::span<const SimulationNavRect> widgets)const{
    SimulationNavigation nav;nav.set_areas(links);std::vector<SimulationNavRect> result(widgets.begin(),widgets.end());
    result.insert(result.end(),nav.rectangles().begin(),nav.rectangles().end());return result;
}
std::string_view SimulationLayout::link_at(int x,int y)const{
    for(const auto& area:links)if(SimulationNavigation::contains(area,x,y))return area.target;return {};
}
}
