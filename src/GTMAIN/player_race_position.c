/* The race position box of a one-player race, and the boxes split_hud draws for each player of a
   split-screen race. */
static short k_gtmain_hud_pos_rect_1p[4] = { 64, 16, 98, 40 };
short k_gtmain_split_hud_p2_pos_rect[4] = { 64, 16, 98, 40 };
short k_gtmain_split_hud_p1_pos_rect[4] = { 64, 4, 98, 28 };
extern int g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
void draw_race_position();

void draw_player_race_position(int ot, int car)
{
    unsigned char kind;

    kind = *(unsigned char *)&g_gtmain_active_event_kind;
    if (kind != 1 && (kind != 3 || *(unsigned char *)&g_gtmain_active_stage_phase != 2)) {
        draw_race_position(ot, 0x40, 0x10, (int)k_gtmain_hud_pos_rect_1p, car);
    }
}
