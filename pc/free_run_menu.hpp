#pragma once
#include "record_drawing.hpp"
#include "../src/GTOS/menu_list.h"
namespace turismo {
struct FreeRunStep {bool back=false;std::vector<unsigned> sounds;};
class FreeRunMenu {
public:
    FreeRunMenu(const std::filesystem::path&,const SystemData&,std::span<const std::uint8_t> state,unsigned course);
    FreeRunMenu(const FreeRunMenu&)=delete;
    FreeRunMenu& operator=(const FreeRunMenu&)=delete;
    FreeRunStep update(std::uint16_t pressed=0,std::uint16_t repeated=0);
    void draw(MenuRenderer&,unsigned frame);
    unsigned course()const{return tabs_.selected;}
private:
    struct TabItem {unsigned char flags=3;char reserved[11]{};};
    std::array<TabItem,21> items_{};
    MenuList tabs_{};
    std::array<std::array<RecordEntry,2>,21> records_{};
    std::array<std::string,21> names_;
    std::array<std::string,3> labels_;
    unsigned initial_;
    RecordDrawing drawing_;
};
}
