typedef struct {
    unsigned char header_padding[4];
    unsigned short pressed_buttons;
    unsigned short released_buttons;
    unsigned short repeated_buttons;
} GtosControllerInputState;

extern char g_gtos_analog_calib_axis_mode;
extern unsigned char *g_gtos_pad_cfg_raw_bufs[];
extern unsigned char g_gtos_pad_cfg_dev_kind[];
extern unsigned char g_gtos_negcon_calib_lo;
extern unsigned char g_gtos_negcon_calib_hi;

void menu_play_sfx(int);
int clamp_int(int, int, int);
int min_int(int, int);
int max_int(int, int);
void negcon_clamp_steer_range(int *center, int *dead_zone, int *max_offset, int lo, int hi);
int step_clamped_value(int, int, int, int, int);

int negcon_calib_update(int sel, GtosControllerInputState *primary_input, GtosControllerInputState *secondary_input, int slot, unsigned char *profile)
{
    int ret = 0;
    int set_val = 0;
    unsigned char *cfg = profile + 10;
    int kind = g_gtos_pad_cfg_dev_kind[slot];
    unsigned char *buf = g_gtos_pad_cfg_raw_bufs[slot];
    int recalib = 0;
    unsigned short btn;
    int val;
    int lo;
    int hi;
    int axis;

    if ((g_gtos_analog_calib_axis_mode == 0 || g_gtos_analog_calib_axis_mode == 1) && ((primary_input->pressed_buttons | secondary_input->pressed_buttons) & 0x9000)) {
        menu_play_sfx(3);
        g_gtos_analog_calib_axis_mode = 3;
        return -1;
    }

    btn = primary_input->pressed_buttons;
    if (kind != 2) {
        menu_play_sfx(6);
        g_gtos_analog_calib_axis_mode = 3;
        return -1;
    }

    axis = cfg[2];
    val = *(buf + axis - 12);
    switch (g_gtos_analog_calib_axis_mode) {
    case 0:
        if (btn & 0x800) {
            menu_play_sfx(5);
            g_gtos_negcon_calib_lo = val;
            g_gtos_analog_calib_axis_mode = 1;
        }
        return ret;
    case 1:
        if (btn & 0x800) {
            menu_play_sfx(5);
            g_gtos_negcon_calib_hi = val;
            lo = min_int(g_gtos_negcon_calib_lo, g_gtos_negcon_calib_hi);
            hi = max_int(g_gtos_negcon_calib_lo, g_gtos_negcon_calib_hi);
            g_gtos_negcon_calib_lo = lo;
            g_gtos_negcon_calib_hi = hi;
            g_gtos_analog_calib_axis_mode = 2;
            recalib = 1;
            break;
        }
        return ret;
    default:
        {
            switch (sel) {
            case 0:
            case 1:
            case 2:
                axis = cfg[2];
                break;
            case 3:
            case 4:
                axis = cfg[3];
                break;
            case 5:
            case 6:
                axis = cfg[4];
                break;
            default:
                axis = 0;
                break;
            }
            if (axis >= 16 && (btn & 0x800)) {
                set_val = 1;
                val = *(buf + axis - 12);
            }
            btn = (primary_input->pressed_buttons | primary_input->repeated_buttons) | (secondary_input->pressed_buttons | secondary_input->repeated_buttons);
            switch (sel) {
            case 0:
                lo = max_int(64, g_gtos_negcon_calib_lo);
                hi = min_int(192, g_gtos_negcon_calib_hi);
                cfg[9] = step_clamped_value(cfg[9], lo, hi, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(5);
                    cfg[9] = clamp_int(val, lo, hi);
                }
                recalib = 1;
                break;
            case 1:
                cfg[11] = step_clamped_value(cfg[11], cfg[10], 127, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(5);
                    val -= cfg[9];
                    if (val < 0) {
                        val = -val;
                    }
                    cfg[11] = clamp_int(val, cfg[10], 127);
                }
                recalib = 1;
                break;
            case 2:
                cfg[10] = step_clamped_value(cfg[10], 0, cfg[11], btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(5);
                    val -= cfg[9];
                    if (val < 0) {
                        val = -val;
                    }
                    cfg[10] = clamp_int(val, 0, cfg[11]);
                }
                recalib = 1;
                break;
            case 4:
                cfg[12] = step_clamped_value(cfg[12], 1, cfg[13] - 1, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(5);
                    cfg[12] = clamp_int(val, 1, cfg[13] - 1);
                }
                break;
            case 3:
                cfg[13] = step_clamped_value(cfg[13], cfg[12] + 1, 255, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(5);
                    cfg[13] = clamp_int(val, cfg[12] + 1, 255);
                }
                break;
            case 6:
                cfg[14] = step_clamped_value(cfg[14], 1, cfg[15] - 1, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(5);
                    cfg[14] = clamp_int(val, 1, cfg[15] - 1);
                }
                break;
            case 5:
                cfg[15] = step_clamped_value(cfg[15], cfg[14] + 1, 255, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(5);
                    cfg[15] = clamp_int(val, cfg[14] + 1, 255);
                }
                break;
            case 7:
                if ((primary_input->pressed_buttons | secondary_input->pressed_buttons) & 0x6000) {
                    menu_play_sfx(5);
                    ret = -1;
                    g_gtos_analog_calib_axis_mode = 3;
                }
                break;
            }
        }
        break;
    }

    if (recalib) {
        int c = cfg[9];
        int dz = cfg[10];
        int mx = cfg[11];
        negcon_clamp_steer_range(&c, &dz, &mx, g_gtos_negcon_calib_lo, g_gtos_negcon_calib_hi);
        cfg[9] = c;
        cfg[10] = dz;
        cfg[11] = mx;
    }

    return ret;
}
