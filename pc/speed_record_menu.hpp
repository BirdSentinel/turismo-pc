#pragma once
#include "record_drawing.hpp"
namespace turismo {
struct SpeedRecordStep {bool back=false;std::vector<unsigned> sounds;};
class SpeedRecordMenu {
public:
    SpeedRecordMenu(const std::filesystem::path&,const SystemData&,std::span<const std::uint8_t> table,unsigned kind);
    SpeedRecordMenu(const SpeedRecordMenu&)=delete;
    SpeedRecordMenu& operator=(const SpeedRecordMenu&)=delete;
    SpeedRecordStep update(std::uint16_t pressed=0,std::uint16_t repeated=0);
    void draw(MenuRenderer&,unsigned frame);
    unsigned center_row()const{return list_.selected;}
private:
    unsigned kind_;
    std::string title_;
    std::array<RecordEntry,20> records_{};
    std::array<ScrollMenuItem,20> rows_{};
    ScrollMenu list_{};
    RecordDrawing drawing_;
};
}
