extern int replay_mode;
extern signed char g_gtmain_prestart_gear_select;
extern signed char g_gtmain_replay_blink_counter;
void transmission_choice_update(void);

void race_hud_overlay_update(void)
{
    switch (replay_mode) {
    case 0:
        if (g_gtmain_prestart_gear_select != 0) {
            transmission_choice_update();
        }
        break;
    case 1:
        g_gtmain_replay_blink_counter++;
        if (g_gtmain_replay_blink_counter >= 7) {
            g_gtmain_replay_blink_counter = -3;
        }
        break;
    }
}
