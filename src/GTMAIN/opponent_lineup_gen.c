extern unsigned short g_gtmain_ai_car_packed_ids[];
extern int g_gtmain_race_rng_seed;

static void pack_opponent_entries(int *a0, int *a1, int a2, int a3)
{
    int i;
    for (i = 0; i < a2; i++) {
        g_gtmain_ai_car_packed_ids[i] = (a0[i] & 0x1ff) | ((a1[i] & 0x7f) << 9);
    }
    g_gtmain_race_rng_seed = a3;
}

extern int replay_mode;
void clear_opponent_lineup(void);
void pick_opponent_cars(int *, char **, int, void *, int, char ***);
void pick_opponent_car_colors(void *, void *, int, void *, int);

#if defined(VERSION_US) || defined(VERSION_EU)
unsigned int timer_seed_west(void);
#endif

void generate_opponent_lineup(int a0, int a1, int a2, int a3)
{
    int buf1[6];
    int buf2[6];
    int rng_state[2];
    int seed;
    clear_opponent_lineup();
    seed = g_gtmain_race_rng_seed;
    if (replay_mode == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        seed = timer_seed_west();
#else
        seed = *(volatile unsigned short *)0x1f801120;
#endif
    }
    rng_state[0] = seed;
    pick_opponent_cars(buf1, (char **)a0, a1, rng_state, a2, 0);
    pick_opponent_car_colors(buf2, buf1, a1, rng_state, a3);
    pack_opponent_entries(buf1, buf2, a1, seed);
}
