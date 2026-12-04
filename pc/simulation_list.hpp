#pragma once
#include "simulation_navigation.hpp"
namespace turismo {
enum class SimulationListAction {None,Leave,Back,Confirm};
struct SimulationListResult {SimulationListAction action=SimulationListAction::None;int sound=-1;};
class SimulationList {
public:
    void reset(SimulationNavRect,unsigned count,int selected=0);
    bool activate();
    SimulationListResult input(unsigned buttons);
    bool active()const{return active_;}
    unsigned selected()const{return selected_;}
    int row_y(unsigned index)const{return scroll_y_+int(index)*30;}
    SimulationNavRect box()const{return box_;}
private:
    SimulationNavRect box_{};unsigned count_=0,selected_=0;int scroll_y_=0;bool active_=false;
    void ensure_visible();
};
}
