#pragma once
#include "record_drawing.hpp"
extern "C" {
#include "../src/GTOS/menu_list.h"
}
namespace turismo {
struct RankingStep {bool back=false;std::vector<unsigned> sounds;};
class RankingMenu {
public:
    RankingMenu(const std::filesystem::path&,const SystemData&,std::span<const std::uint8_t> records,bool hifi,unsigned course);
    RankingMenu(const RankingMenu&)=delete;
    RankingMenu& operator=(const RankingMenu&)=delete;
    RankingStep update(std::uint16_t pressed=0,std::uint16_t repeated=0);
    void draw(MenuRenderer&,unsigned frame);
    unsigned course() const{return tabs_.selected;}
    unsigned center_row() const{return list_.selected;}
private:
    struct TabItem {unsigned char flags;char pad[11];};
    std::array<TabItem,8> tabs_items_{};
    std::array<ScrollMenuItem,8> rows_{};
    MenuList tabs_{};
    ScrollMenu list_{};
    std::array<std::array<TimeRecord,8>,8> records_{};
    std::array<std::string,8> names_;
    unsigned initial_;
    RecordDrawing drawing_;
    std::string title_;
};
}
