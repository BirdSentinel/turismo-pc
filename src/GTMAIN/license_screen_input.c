extern unsigned short g_gtmain_p1_pad_pressed;
extern signed char g_gtmain_license_ui_choice;
extern unsigned short g_gtmain_p1_pad_held;
extern signed char g_gtmain_license_ui_choice_count;
extern unsigned char g_gtmain_license_ui_phase;
extern signed char g_gtmain_license_desc_scroll_vel;
extern signed char g_gtmain_license_desc_scroll_row;
extern signed char g_gtmain_license_desc_scroll_max;
void tick_license_cursor_blink(void);
void update_license_scroll(void);
void play_race_sfx(int);

int license_screen_input(void)
{
    unsigned short pressed;
    int choice;
    unsigned short held;
    int count;
    tick_license_cursor_blink();
    update_license_scroll();
    pressed = g_gtmain_p1_pad_pressed;
    choice = g_gtmain_license_ui_choice;
    held = g_gtmain_p1_pad_held;
    count = g_gtmain_license_ui_choice_count;
    if (pressed & 0x80) {
        play_race_sfx(0);
        g_gtmain_license_ui_phase = 7;
        choice--;
        if (choice == -1) {
            choice = count - 1;
        }
    }
    if (pressed & 0x20) {
        play_race_sfx(0);
        g_gtmain_license_ui_phase = 7;
        choice++;
        if (choice >= count) {
            choice = 0;
        }
    }
    g_gtmain_license_ui_choice = choice;
    if (g_gtmain_license_desc_scroll_vel == 0) {
        if (held & 0x10) {
            if (g_gtmain_license_desc_scroll_row != 0) {
                g_gtmain_license_desc_scroll_vel = -3;
            }
        } else if (held & 0x40) {
            if (g_gtmain_license_desc_scroll_row < g_gtmain_license_desc_scroll_max) {
                g_gtmain_license_desc_scroll_vel = 3;
            }
        }
    }
    if (pressed & 0x6000) {
        play_race_sfx(4);
        return 1;
    }
    return 0;
}
