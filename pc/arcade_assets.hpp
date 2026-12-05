#pragma once
#include "menu.hpp"
#include "../include/texture_sprite.h"

namespace turismo {
class ArcadeMenuAssets {
public:
    ArcadeMenuAssets(PrimitiveRenderer& renderer, const std::filesystem::path& data, unsigned language=0);
    ArcadeMenuAssets(const ArcadeMenuAssets&)=delete;
    ArcadeMenuAssets& operator=(const ArcadeMenuAssets&)=delete;
    ScrollMenu quick{}, difficulty{}, makers{};
    std::array<TextureSprite,21> logos{};
    const char* text(std::size_t offset) const;
    // The whole localized block, laid out as g_gtos_loc_strings_buf.
    std::span<const std::uint8_t> strings() const { return strings_; }
private:
    Bytes strings_;
    std::array<ScrollMenuItem,6> quick_items_{};
    std::array<ScrollMenuItem,3> level_items_{};
    std::array<TextureSprite,3> level_sprites_{};
    std::array<ScrollMenuItem,10> maker_items_{};
};
}
