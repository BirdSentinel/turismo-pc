/* The ending movie's per-frame step: counts down to the movie's start, then decodes
   each ready frame into the two VRAM frame areas in turn. */
extern short k_gtend_movie_vram_coords[][2];
extern int movie_area;
extern int g_gtend_movie_vsync;
extern signed char g_gtend_movie_play[];  /* [0] nonzero while playing, [1] frames until it starts */
void ending_movie_begin();
int movie_poll_status();
void movie_decode_and_kick();
int VSync();

void ending_movie_update(void)
{
    if (g_gtend_movie_play[0] != 0) {
        if (g_gtend_movie_play[1] > 0) {
            g_gtend_movie_play[1]--;
            if (g_gtend_movie_play[1] == 0) {
                ending_movie_begin();
            }
        } else {
            switch (movie_poll_status()) {
            case 0:
                movie_decode_and_kick(k_gtend_movie_vram_coords[movie_area][0], k_gtend_movie_vram_coords[movie_area][1]);
                movie_area++;
                if (movie_area == 2) {
                    movie_area = 0;
                }
                break;
            case 1:
                VSync(-1);
                break;
            case 2:
                break;
            }
            g_gtend_movie_vsync = VSync(-1);
        }
    }
}
