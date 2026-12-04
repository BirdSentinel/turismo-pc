#pragma once
#include "formats.hpp"
#include <array>

namespace turismo {
struct GtRunLevels {
    int width{}, height{};
    std::vector<std::uint16_t> codes;
};
// Native codec for GTOS/GTEND's custom still/video bitstream. This is a data
// decoder, with no MDEC hardware registers, DMA or CPU execution involved.
GtRunLevels decode_gt_vlc(std::span<const std::uint8_t> image, std::span<const std::uint8_t> lookup);
Image decode_run_levels(const GtRunLevels& input);
Image decode_gt_image(std::span<const std::uint8_t> input, std::span<const std::uint8_t> lookup);
}
