extern unsigned short g_gtmenu_pulse_sprite_clut_x;
extern unsigned short g_gtmenu_pulse_sprite_clut_y;
extern short g_gtmenu_pulse_sprite_tex_x;
extern unsigned char g_gtmenu_pulse_sprite_tex_y;
extern unsigned short k_gtmenu_pulse_icon_width;
extern short k_gtmenu_pulse_icon_height;
static int pulse_dir = 1;
static int pulse_shade = 127;
int g_gtmenu_pad0_reset_pending = -1;
int g_gtmenu_pad1_port_cached = -1;
int g_gtmenu_idle_input_ticks = 0;
void *emit_tpage_prim();
void *emit_sprt_prim();

void draw_pulsing_sprite(int ot, int x, int y)
{
    int dir = pulse_dir;
    int step;
    int clut;
    unsigned int uv, wh, cy;

    x = (x & 0xffff) | (y << 16);
    clut = g_gtmenu_pulse_sprite_clut_x;
    clut <<= 16;
    clut >>= 20;
    wh = k_gtmenu_pulse_icon_width;
    cy = g_gtmenu_pulse_sprite_clut_y;
    cy <<= 6;
    clut |= cy;
    uv = ((((g_gtmenu_pulse_sprite_tex_x - 960) << 2) & 0xff) | (g_gtmenu_pulse_sprite_tex_y << 8)) | (clut << 16);
    wh |= k_gtmenu_pulse_icon_height << 16;
    step = dir << 2;
    step += dir;
    emit_sprt_prim(ot, x, uv, wh, ((unsigned char)pulse_shade << 8) | 0x03000080);
    emit_tpage_prim(ot, 0x25f);
    pulse_shade += (short)(step * 8);
    if (pulse_shade >= 256) {
        pulse_dir = -1;
        pulse_shade = 255;
    }
    if (pulse_shade < 0) {
        pulse_dir = 1;
        pulse_shade = 0;
    }
}
