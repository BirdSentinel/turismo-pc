/* Race gap text and its display lifetime. */

#include "race_gap.h"
#include "race_timing.h"

extern char gap_text[];
extern int frame_rate;
int format_race_time();
int crt_strcpy();
int crt_memmove();

typedef struct {
    char before_kind_padding[26];
    short kind;
    char tail_padding[3352];
} RaceCar;

extern char g_gtmain_car_slots[];

void race_set_gap(int car_idx, int ms)
{
    int kind;
    int fps;
    int sign;
    int i;
    char *text;

    kind = ((RaceCar *)g_gtmain_car_slots)[car_idx].kind;
    if (kind >= 4)
        return;
    if (kind <= 0)
        return;

    sign = '+';
    if (ms == 0) {
        sign = ' ';
    } else if (ms < 0) {
        sign = '-';
        ms = -ms;
    }
    if (car_idx != 0 && sign == '+') {
        sign = '-';
    }
    if (ms != 0) {
        format_race_time(gap_text + 1, ms);
    } else {
        crt_strcpy(gap_text + 1, "0:00:00");
    }
    for (i = 1; gap_text[i] == ' '; ++i) {
    }
    text = gap_text;
    crt_memmove(text + 1, text + i, 15 - i);
    fps = frame_rate;
    text[0] = sign;
    gap_display_frames = fps * 3;
}
