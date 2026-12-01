int read_pad0_state(void);
int gtos_pad_update(void);

#if defined(VERSION_US) || defined(VERSION_EU)
int rng_next(int);
extern int g_gtos_frame_lcg_rng_seed;
#endif

typedef struct {
    unsigned char header_padding[4];
    unsigned short pressed;
} GtosControllerInputState;

int opening_movie_check_skip(void)
{
    GtosControllerInputState *pad;

    gtos_pad_update();
    pad = (GtosControllerInputState *)read_pad0_state();
#if defined(VERSION_US) || defined(VERSION_EU)
    rng_next((int)&g_gtos_frame_lcg_rng_seed);
#endif
    if (pad->pressed & 8) {
        return 1;
    }
    return 0;
}
