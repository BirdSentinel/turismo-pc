#pragma once
#include "car_setup_values.hpp"
#include <optional>
namespace turismo {
std::array<bool,9> car_setup_enabled(const CarDatabase&,const CarSettings&);
enum class SetupNavigationAction {None,Back,ChangeParts,Open};
struct SetupNavigationStep {SetupNavigationAction action=SetupNavigationAction::None;std::optional<CarSetupKind> kind;std::vector<unsigned> sounds;};
class SetupNavigation {
public:
    explicit SetupNavigation(std::array<bool,9> enabled);
    SetupNavigation(const SetupNavigation&)=delete;
    SetupNavigation& operator=(const SetupNavigation&)=delete;
    SetupNavigationStep update(std::uint16_t pressed=0,std::uint16_t repeated=0);
    void refresh(std::array<bool,9> enabled);
    unsigned category()const{return static_cast<unsigned char>(cursor_.selected);}
    unsigned selected()const{return static_cast<unsigned char>(pages_[category()].selected);}
    bool in_page()const{return in_page_;}
    bool enabled(CarSetupKind kind)const;
private:
    struct Cursor {signed char count=3;char padding[12]{};signed char selected=0,previous=0;} cursor_;
    struct Item {unsigned char flags=0;void* entry=nullptr;};
    struct Page {signed char count=0,selected=0;char padding[2]{};Item* items=nullptr;char* title=nullptr;char* front=nullptr;char* rear=nullptr;signed char select_count=0;unsigned char rgb[3]{};};
    std::array<Item,9> items_{};std::array<Page,3> pages_{};bool in_page_=false;
};
}
