#pragma once
#include "arcade_assets.hpp"
extern "C" {
#include "../src/GTOS/menu_list.h"
}
namespace turismo {
struct CourseItem {unsigned flags;TextureSprite* icon;const char* text;};
class CourseAssets {
public:
    CourseAssets(PrimitiveRenderer&,ArcadeMenuAssets&,const std::filesystem::path&);
    TextureSprite load_preview(PrimitiveRenderer&,unsigned course,bool hifi=false);
    MenuList normal{},hifi{};
    std::array<CourseItem,3> hifi_items{};
    std::array<TextureSprite,3> hifi_thumbnails{};
    std::array<const char*,3> hifi_titles{};
    std::array<CourseItem,8> items{};
    std::array<TextureSprite,8> thumbnails{};
    std::array<const char*,8> titles{};
private:
    Archive archive_;
};
}
