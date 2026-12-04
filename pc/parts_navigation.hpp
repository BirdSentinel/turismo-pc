#pragma once
#include <array>
#include <cstdint>
#include <optional>
#include <vector>
namespace turismo {
enum class PartsNavigationAction {None,Back,Setup,Open};
struct PartsNavigationStep {PartsNavigationAction action=PartsNavigationAction::None;std::optional<unsigned> category;std::vector<unsigned> sounds;};
class PartsNavigation {
public:
    PartsNavigation();
    PartsNavigation(const PartsNavigation&)=delete;
    PartsNavigation& operator=(const PartsNavigation&)=delete;
    PartsNavigationStep update(std::uint16_t pressed=0,std::uint16_t repeated=0);
    unsigned group()const{return static_cast<unsigned char>(cursor_.selected);}
    unsigned selected()const{return static_cast<unsigned char>(pages_[group()].selected);}
    bool in_page()const{return in_page_;}
    unsigned category()const;
private:
    struct Cursor {signed char count=4;char padding[12]{};signed char selected=0,previous=0;} cursor_;
    struct Item {unsigned char flags=3;void* entry=nullptr;};
    struct Page {signed char count=0,selected=0;char padding[2]{};Item* items=nullptr;char* title=nullptr;char* front=nullptr;char* rear=nullptr;signed char select_count=0;unsigned char rgb[3]{};};
    std::array<Item,15> items_{};std::array<Page,4> pages_{};bool in_page_=false;
};
}
