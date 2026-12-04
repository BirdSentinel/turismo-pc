#pragma once
#include "simulation_resources.hpp"
#include "gpu.hpp"
namespace turismo {
class SimulationLogo {
public:
    SimulationLogo(PrimitiveRenderer&,SimulationResources&);
    void load(std::string_view code,unsigned language=0);
    void draw(int x,int y,unsigned brightness=7);
    // draw_menu_icon from the US system.tim catalog (cursor/environment excluded).
    void icon(int x,int y,unsigned index,unsigned brightness=7);
    std::string_view filename()const{return filename_;}
private:
    PrimitiveRenderer& renderer_;SimulationResources& resources_;
    std::string filename_;int icon_=-1,offset_=0;
};
}
