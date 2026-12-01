typedef union {
    struct { short left, top, right, bottom; } edge;
    unsigned int words[2];
} MeterRect;

extern char k_gtos_front_icon7_tpage;
extern unsigned int k_gtos_front_icon7_wh, k_gtos_front_icon7_uv;
extern unsigned int menu_palette_color_gtmain(int, int);
extern unsigned int menu_gray_color(int);
extern int menu_pulse_channel_gtmain(int, int);
extern int font_text_width_spaced_gtos_us(int, int, int);
extern int draw_spaced_text(int, int, int, int, int);
extern void tune_value_sprites_draw(void *, int, int, int, int, int, int);
extern void font_set_tint(int);
extern void *draw_rect_poly(void *, const MeterRect *, unsigned int);
extern void *add_tpage_prim(void *, unsigned short);
extern void draw_rect_outline(void *, const MeterRect *, unsigned int);
extern void *add_sprite_prim(void *, unsigned int, unsigned int, unsigned int, unsigned int);

static __inline__ void SetMeterRect(MeterRect *rect, short left, short top, short right, short bottom)
{
    rect->edge.left = left;
    rect->edge.top = top;
    rect->edge.right = right;
    rect->edge.bottom = bottom;
}

void setting_slider_row_draw(unsigned int *ot, short *meter, int x, int y, int intensity, int shaded)
{
    MeterRect left, right, bar, rect;
    const char *label;
    int value, range, pos, low, high;
    unsigned int fill = 0;
    unsigned int outline;
    int shade;
    int t;
    unsigned int gray;

    /* meter is a SettingSlider (setting_slider.h) read as shorts; kept: through the
       record the label load falls behind the rect stores and the bytes differ. */
    label = *(char **)meter;
    SetMeterRect(&rect, x, y + 17, x + 71, y + 22);
    left = rect;
    SetMeterRect(&rect, x + 72, y, x + 287, y + 22);
    right = rect;
    high = meter[3];
    low = meter[2];
    value = meter[4];
    range = high - low;
    outline = 0;
    if (range > 0) {
        pos = (value - low) * 79 / range;
        t = pos + 189;
        SetMeterRect(&rect, x + t, y + 12, x + t + 2, y + 17);
        bar = rect;
        t = menu_palette_color_gtmain(3, intensity);
        outline = 1;
        draw_rect_poly(ot, &bar, t);
    }
    shade = intensity >> 1;
    if (outline) {
        gray = (unsigned char)shade;
        add_sprite_prim(ot + 1, (unsigned short)(x + 166) | ((y + 4) << 16), k_gtos_front_icon7_uv, k_gtos_front_icon7_wh, gray | (gray << 8) | (gray << 16) | 0x1000000);
        add_tpage_prim(ot + 1, (char)(k_gtos_front_icon7_tpage | 32) | 512);
    }
    if (!shaded) {
        outline = menu_gray_color(intensity);
        shade = menu_gray_color(shade);
    } else {
        shade = menu_pulse_channel_gtmain(0, intensity);
        shade = (unsigned char)(shade >> 1);
        if (outline) {
            outline = menu_pulse_channel_gtmain(0, intensity);
            outline &= 0xff;
            SetMeterRect(&rect, x + 190, y + 14, x + 269, y + 15);
            bar = rect;
            draw_rect_poly(ot, &bar, outline);
        }
        fill = menu_palette_color_gtmain(4, intensity >> 2);
        draw_rect_poly(ot + 1, &left, fill);
        draw_rect_poly(ot + 1, &right, fill);
        outline = menu_palette_color_gtmain(4, intensity);
    }
    tune_value_sprites_draw(ot, x + 134, y + 3, intensity, value - meter[6], ((char *)meter)[10], ((unsigned char *)meter)[11] >> 4);
    t = (font_text_width_spaced_gtos_us(2, (int)label, 0) >> 1) - 36;
    pos = x - t;
    font_set_tint(shade);
    draw_spaced_text((int)ot, pos, y, (int)label, 0);
    SetMeterRect(&rect, x + 1, y + 18, x + 286, y + 21);
    bar = rect;
    draw_rect_poly(ot, &bar, fill);
    draw_rect_outline(ot, &left, outline);
    draw_rect_outline(ot, &right, outline);
}
