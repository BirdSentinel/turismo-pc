extern unsigned char g_gtmain_replay_ghost_valid_count;
extern char g_gtmain_replay_ghost_buf[];
extern char g_gtmain_replay_primary_buf[];
extern char g_gtmain_car1_spec[];
void crt_memcpy(char *, char *, int);
void reset_loaded_cars(void);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_us_race_finished_flag;
int printf(const char *, ...);
#endif

void update_ghost_replay(unsigned int a0)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int total;
    unsigned char count;

    if (g_gtmain_us_race_finished_flag == 0) {
        return;
    }
    total = *(unsigned int *)g_gtmain_replay_ghost_buf;
    count = g_gtmain_replay_ghost_valid_count;
    if (a0 >= total && count != 0) {
        return;
    }
    printf("ntotal = %08X, total = %08X, count = %d\n", a0, total, count);
#else
    if (a0 == 0 && g_gtmain_replay_ghost_valid_count != 0) {
        return;
    }
#endif
    crt_memcpy(g_gtmain_replay_ghost_buf, g_gtmain_replay_primary_buf, 9044);
    crt_memcpy(g_gtmain_car1_spec, g_gtmain_car1_spec - 386, 386);
    reset_loaded_cars();
}
