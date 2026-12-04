#pragma once
#include "record_drawing.hpp"
#include "../src/GTOS/menu_list.h"
namespace turismo {
struct LicenseRecordsStep {bool back=false;std::vector<unsigned> sounds;};
class LicenseRecordsMenu {
public:
    LicenseRecordsMenu(const std::filesystem::path&,const SystemData&,std::span<const std::uint8_t> save,unsigned group,unsigned test);
    LicenseRecordsMenu(const LicenseRecordsMenu&)=delete;
    LicenseRecordsMenu& operator=(const LicenseRecordsMenu&)=delete;
    LicenseRecordsStep update(unsigned pressed=0,unsigned repeated=0);
    void draw(MenuRenderer&,unsigned frame);
    unsigned test()const{return tabs_.selected;}
    unsigned center_row()const{return list_.selected;}
private:
    struct TabItem {unsigned char flags=3;char reserved[11]{};};
    std::array<TabItem,8> items_{};std::array<ScrollMenuItem,8> rows_{};
    MenuList tabs_{};ScrollMenu list_{};
    std::array<std::array<RecordEntry,8>,8> records_{};
    std::array<std::string,8> names_;std::array<char*,8> name_ptrs_{};
    Bytes messages_;RecordDrawing drawing_;
};
}
