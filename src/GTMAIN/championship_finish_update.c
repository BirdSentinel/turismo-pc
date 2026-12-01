extern short g_gtmain_finish_phase_timer;
extern short g_gtmain_finish_phase;
extern unsigned char g_gtmain_session_exit_code;
extern char g_gtmain_mirror_render_enable;
extern int replay_mode;
extern int frame_rate;
void finish_input_recording(void);
void snapshot_race_standings();
void sort_championship_standings();
int choice_box_update_input();
int choice_box_confirm_pressed();

void championship_finish_update(void)
{
    int count = g_gtmain_finish_phase_timer;
    int fps = frame_rate;
    int confirm = 0;
    int choice;

    if ((count >> 3) >= 6) {
        confirm = choice_box_confirm_pressed();
    }
    switch (g_gtmain_finish_phase) {
    case 6:
        if (--count == 0) {
            if (replay_mode == 1) {
                g_gtmain_session_exit_code = 3;
            } else {
                g_gtmain_finish_phase = 7;
                g_gtmain_mirror_render_enable = 0;
                finish_input_recording();
            }
        }
        break;
    case 7:
        if (++count >= 48) {
            g_gtmain_finish_phase = 8;
        }
        break;
    case 9:
        if (--count == 0) {
            finish_input_recording();
            g_gtmain_finish_phase = 10;
            g_gtmain_mirror_render_enable = 0;
        }
        break;
    case 10:
        if (confirm != 0 || ++count >= fps * 5) {
            snapshot_race_standings();
            g_gtmain_finish_phase = 11;
            count = 0;
        }
        break;
    case 11:
        if (confirm != 0 || ++count >= fps * 5) {
            sort_championship_standings();
            g_gtmain_finish_phase = 12;
            count = 0;
        }
        break;
    case 12:
        if (confirm != 0 || ++count >= fps * 5) {
            g_gtmain_finish_phase = 13;
        }
        break;
    case 8:
    case 13:
        choice = choice_box_update_input();
        if (choice >= 0) {
            if (choice != 0) {
                g_gtmain_session_exit_code = 1;
            } else {
                g_gtmain_session_exit_code = 2;
            }
        }
        break;
    }
    g_gtmain_finish_phase_timer = count;
}
