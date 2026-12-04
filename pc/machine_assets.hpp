#pragma once
#include "car_assets.hpp"
#include "../include/texture_sprite.h"
namespace turismo {
struct MachineSpec {
    std::uint8_t maker_logo{},flags{};
    std::array<std::uint8_t,3> stats{};
    std::uint16_t banner_entry{},power{};
};
// Original Machine Selection metadata and two double-buffered banner pairs.
class MachineAssets {
public:
    MachineAssets(const std::filesystem::path&,unsigned language=0);
    MachineSpec spec(unsigned maker,unsigned model) const;
    const TextureSprite& load_banner(PrimitiveRenderer&,unsigned maker,unsigned model,unsigned slot);
    std::array<std::uint8_t,16> initial_stats(unsigned maker) const;
    const std::array<std::uint8_t,400>& raw_specs() const {return specs_;}
private:
    Archive archive_;
    std::array<std::uint8_t,400> specs_{};
    std::array<TextureSprite,4> banners_{};
};
}
