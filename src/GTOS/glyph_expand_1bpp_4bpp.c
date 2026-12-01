static unsigned short k_gtos_glyph_1bpp_to_4bpp_masks[16] = {
    0x0000, 0xf000, 0x0f00, 0xff00, 0x00f0, 0xf0f0, 0x0ff0, 0xfff0, 0x000f, 0xf00f, 0x0f0f, 0xff0f,
    0x00ff, 0xf0ff, 0x0fff, 0xffff,
};

void glyph_expand_1bpp_4bpp(unsigned int *dst, const unsigned short *src, unsigned int colors, int stride)
{
    unsigned int low = colors & 15;
    int half, aligned, reverse;
    int count;

    low |= low << 4;
    low |= low << 8;
    low |= low << 16;
    colors &= 0xf0000;
    colors |= colors << 4;
    colors |= colors << 8;
    colors |= colors >> 16;
    half = (int)src & 2;
    half >>= 1;
    aligned = half ^ 1;
    reverse = stride < 0;
    if (stride < 0)
        stride = -stride;
    if (reverse) {
        dst[0] = colors;
        dst[1] = colors;
        dst += stride;
    }
    if (half) {
        unsigned short bits;
        bits = *src;
        src += 1;
        {
            unsigned int mask, upper, lower;
            upper = k_gtos_glyph_1bpp_to_4bpp_masks[bits & 15];
            lower = k_gtos_glyph_1bpp_to_4bpp_masks[(bits >> 4) & 15];
            mask = (upper << 16) | lower;
            upper = mask & low;
            lower = ~mask;
            lower &= colors;
            dst[0] = upper | lower;
        }
        bits >>= 8;
        {
            unsigned int mask, upper, lower;
            upper = k_gtos_glyph_1bpp_to_4bpp_masks[bits & 15];
            lower = k_gtos_glyph_1bpp_to_4bpp_masks[bits >> 4];
            mask = (upper << 16) | lower;
            upper = mask & low;
            lower = ~mask;
            lower &= colors;
            dst[1] = upper | lower;
        }
        dst += stride;
    }
    count = 7;
    do {
        unsigned int bits;
        count--;
        bits = *(const unsigned int *)src;
        src += 2;
        {
            unsigned int mask, upper, lower;
            upper = k_gtos_glyph_1bpp_to_4bpp_masks[bits & 15];
            lower = k_gtos_glyph_1bpp_to_4bpp_masks[(bits >> 4) & 15];
            mask = (upper << 16) | lower;
            upper = mask & low;
            lower = ~mask & colors;
            dst[0] = upper | lower;
        }
        {
            unsigned int mask, upper, lower;
            upper = k_gtos_glyph_1bpp_to_4bpp_masks[(bits >> 8) & 15];
            lower = k_gtos_glyph_1bpp_to_4bpp_masks[(bits >> 12) & 15];
            mask = (upper << 16) | lower;
            upper = mask & low;
            lower = ~mask & colors;
            dst[1] = upper | lower;
        }
        dst += stride;
        {
            unsigned int mask, upper, lower;
            upper = k_gtos_glyph_1bpp_to_4bpp_masks[(bits >> 16) & 15];
            lower = k_gtos_glyph_1bpp_to_4bpp_masks[(bits >> 20) & 15];
            mask = (upper << 16) | lower;
            upper = mask & low;
            lower = ~mask & colors;
            dst[0] = upper | lower;
        }
        {
            unsigned int mask, upper, lower;
            upper = k_gtos_glyph_1bpp_to_4bpp_masks[(bits >> 24) & 15];
            lower = k_gtos_glyph_1bpp_to_4bpp_masks[bits >> 28];
            mask = (upper << 16) | lower;
            upper = mask & low;
            lower = ~mask & colors;
            dst[1] = upper | lower;
        }
        dst += stride;
    } while (count > 0);
    if (aligned) {
        unsigned short bits;
        bits = *src;
        {
            unsigned int mask, upper, lower;
            upper = k_gtos_glyph_1bpp_to_4bpp_masks[bits & 15];
            lower = k_gtos_glyph_1bpp_to_4bpp_masks[(bits >> 4) & 15];
            mask = (upper << 16) | lower;
            upper = mask & low;
            lower = ~mask;
            lower &= colors;
            dst[0] = upper | lower;
        }
        bits >>= 8;
        {
            unsigned int mask, upper, lower;
            upper = k_gtos_glyph_1bpp_to_4bpp_masks[bits & 15];
            lower = k_gtos_glyph_1bpp_to_4bpp_masks[bits >> 4];
            mask = (upper << 16) | lower;
            upper = mask & low;
            lower = ~mask;
            lower &= colors;
            dst[1] = upper | lower;
        }
        dst += stride;
    }
    if (!reverse) {
        dst[0] = colors;
        dst[1] = colors;
    }
}
