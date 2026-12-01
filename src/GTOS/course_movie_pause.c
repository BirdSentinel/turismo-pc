/* Course-select preview movie: stops it; the Japanese build also holds the course id tables. */
#include <sys/types.h>
#include <stdio.h>
extern char g_gtos_preview_movie_active;
void movie_abort();

void course_movie_pause(void)
{
    g_gtos_preview_movie_active = 0;
    movie_abort();
    printf("movie stop\n");
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
char *k_gtos_course_id_strs_normal[9] = {
    "testline", "mountain", "short", "shortway", "autumn", "test_in2", "highway", "circuit", 0
};
char *k_gtos_course_id_strs_hifi[4] = {
    "hifi_shortway", "hifi_highway", "hifi_outbahn", 0
};
#endif
