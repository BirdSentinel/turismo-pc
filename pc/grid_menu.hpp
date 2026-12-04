#pragma once
#include "menu.hpp"
#include "opponents.hpp"
namespace turismo {
struct GridStep {bool back=false;std::vector<unsigned> sounds;};
class GridMenu {
public:
    explicit GridMenu(std::array<OpponentEntry,6> entries);
    GridMenu(const GridMenu&)=delete;
    GridMenu& operator=(const GridMenu&)=delete;
    GridStep update(std::uint16_t pressed=0,std::uint16_t repeated=0);
    void draw(MenuRenderer&,const SystemData&,const char* title,unsigned frame,
              const std::function<void(int,int,int,int,int,unsigned)>& preview);
    unsigned selected() const{return menu_.selected;}
private:
    std::array<OpponentEntry,6> entries_;
    std::array<ScrollMenuItem,6> items_{};
    ScrollMenu menu_{};
    short yaw_=0xe00;
    signed char show_=0;
};
}
