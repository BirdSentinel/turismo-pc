extern short g_gtmain_finish_phase_timer;
extern short g_gtmain_finish_phase;
extern int frame_rate;
extern int replay_mode;
extern unsigned short g_gtmain_car0_finish_place;
extern unsigned char g_gtmain_mirror_render_enable;
extern unsigned char g_gtmain_session_exit_code;
void play_xa_track(int, int);
void finish_input_recording(void);
int choice_box_update_input(void);

void arcade_finish_update(void)
{
    int count = g_gtmain_finish_phase_timer;
    int state = g_gtmain_finish_phase;
    int fps = frame_rate;
    switch (state) {
    case 6:
    case 7:
        count--;
        if (count == 0) {
            if (replay_mode == 1) {
                g_gtmain_session_exit_code = 3;
            } else {
                play_xa_track(g_gtmain_car0_finish_place == 0 ? 18 : 16, 1);
                g_gtmain_finish_phase = 8;
                g_gtmain_mirror_render_enable = 0;
                finish_input_recording();
            }
        }
        break;
    case 8:
        count++;
        if (count >= 56) {
            g_gtmain_finish_phase = 9;
        }
        break;
    case 9:
        count++;
        if (count >= fps * 15 + 56 || choice_box_update_input() >= 0) {
            g_gtmain_session_exit_code = 2;
        }
        break;
    }
    g_gtmain_finish_phase_timer = count;
}
