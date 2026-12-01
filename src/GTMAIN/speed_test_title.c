extern int g_gtmain_speed_test_title_ptrs;
int set_race_title_text();

void set_speed_test_title(int test_idx)
{
    if ((unsigned char)(test_idx < 3) != 0) {
        if (test_idx >= 0) {
        set_race_title_text(((int *)&g_gtmain_speed_test_title_ptrs)[test_idx]);
    }
    }
}
