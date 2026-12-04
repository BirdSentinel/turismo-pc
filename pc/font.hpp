#pragma once
#include "gpu.hpp"
#include <string_view>

namespace turismo {
// Original four US shell fonts. Atlas and metrics come from authenticated
// game assets; only pointer relocations and draw submission are native.
class BitmapFont {
public:
    explicit BitmapFont(PrimitiveRenderer& renderer, unsigned page = 5);
    BitmapFont(PrimitiveRenderer&,std::span<const std::uint8_t> compressed_atlas,unsigned page=5);
    int draw_mono(unsigned font,int x,int y,std::string_view text,unsigned rgb=0x808080,int spacing=0);
    int width(unsigned font, std::string_view text) const;
    int draw(unsigned font, int x, int y, std::string_view text,
             unsigned rgb = 0x808080, bool semitransparent = false, int spacing = 1);
private:
    PrimitiveRenderer& renderer_;
    unsigned page_, clut_;
};
}
