#include "simulation_parts.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
namespace {
#include "generated/native/simulation_part_labels.hpp"
}
std::string simulation_part_name(const CarDatabase& db,unsigned type,unsigned id,std::span<const std::uint8_t> notices){
    auto part=db.row(type,id);
    auto text=[&](unsigned at){if(at>=notices.size())throw std::invalid_argument("Missing part label");auto end=std::find(notices.begin()+at,notices.end(),0);if(end==notices.end())throw std::invalid_argument("Unterminated part label");return std::string(reinterpret_cast<const char*>(notices.data()+at),std::size_t(end-notices.begin()-at));};
    auto stage=[&](auto& names,unsigned at,bool wide=false){if(at>=part.size() || (wide && at+1>=part.size()))throw std::invalid_argument("Part stage outside record");unsigned index=part[at];if(wide)index|=unsigned(part[at+1])<<8;
        // Special factory/race parts can carry the non-shop stage sentinel.
        // It has no localized stage name; never index beyond the original table.
        if(index==255)return std::string("????");
        if(index>=std::size(names))throw std::invalid_argument("Invalid part stage: type="+std::to_string(type)+" id="+std::to_string(id)+" stage="+std::to_string(index));return text(names[index]);};
    switch(type){
    case 15:return text(0);
    case 16:return text(g_gtmenu_loc_part_brakes)+": "+text(g_gtmenu_loc_part_brakes+1475);
    case 17:return text(g_gtmenu_loc_part_brake_ctrl);
    case 18:return text(g_gtmenu_loc_part_clutch)+": "+stage(k_gtmenu_part_clutch_names,9);
    case 20:return text(g_gtmenu_loc_part_computer);
    case 21:return text(g_gtmenu_loc_part_displacement_up);
    case 22:return stage(k_gtmenu_part_flywheel_names,7);
    case 23:return text(g_gtmenu_loc_part_transmission)+": "+stage(k_gtmenu_part_gearkit_names,52,true);
    case 24:return text(g_gtmenu_loc_part_intercooler)+": "+stage(k_gtmenu_part_intercooler_names,19);
    case 25:return stage(k_gtmenu_part_weight_red_names,16);
    case 26:return text(g_gtmenu_loc_part_muffler)+": "+stage(k_gtmenu_part_muffler_names,22);
    case 27:return text(g_gtmenu_loc_part_na_tune)+": "+stage(k_gtmenu_part_na_tune_names,32);
    case 28:return text(g_gtmenu_loc_part_port_polish);
    case 29:return text(g_gtmenu_loc_part_driveshaft)+": "+stage(k_gtmenu_part_propshaft_names,7);
    case 30:return stage(k_gtmenu_part_racemod_names,28);
    case 31:return text(g_gtmenu_loc_part_front_stab)+": "+stage(k_gtmenu_part_stabilizer_names,7);
    case 32:return text(g_gtmenu_loc_part_rear_stab)+": "+stage(k_gtmenu_part_stabilizer_names,7);
    case 33:return text(g_gtmenu_loc_part_suspension)+": "+stage(k_gtmenu_part_suspension_names,57);
    case 34:return text(g_gtmenu_loc_part_tires)+": "+stage(k_gtmenu_part_tire_names,7);
    case 35:return text(g_gtmenu_loc_part_turbo)+": "+stage(k_gtmenu_part_turbine_names,30);
    default:return "????";
    }
}
SimulationFittedParts::SimulationFittedParts(const CarDatabase& db,const CarSettings& car,std::span<const std::uint8_t> notices):name(db.full_name(car)){
    constexpr unsigned offsets[]={26,6,8,14,30,4,28,16,20,10,18,32,22,44,40,36,38,42,24};
    constexpr unsigned types[]={26,16,17,20,28,15,27,21,23,18,22,29,24,35,33,31,32,34,25};
    int x=100,y=100;
    for(unsigned i=0;i<std::size(offsets);++i){if((i==15 || i==17) && y>320){x=328;y=100;}
        auto at=offsets[i];unsigned id=car[at]|(unsigned(car[at+1])<<8);if(!id)continue;
        rows.push_back({x,y,simulation_part_name(db,types[i],id,notices)});y+=20;
    }
}
void SimulationFittedParts::draw(SimulationFont& font)const{font.draw(0,32,32,name,0x7f7f7f);for(const auto& row:rows)font.draw(0,row.x,row.y,row.text,0x7f7f7f);}
}
