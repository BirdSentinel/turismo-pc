typedef struct {
    short x;
    short y;
} TachPoint;

typedef struct {
    TachPoint pts[4];
} TachTick;

typedef struct {
    short redline_rpm;
    short max_rpm;
    short max_rpm_round;
    short num_ticks;
    short redline_idx;
    short padA;
    TachTick ticks[1];
} Tachometer;

int rotate_meter_point(short *, int, int, int);

void init_tachometer(Tachometer *tach)
{
    int thousands;
    int n;
    int mr;
    int last;
    int i;
    int j;
    int tick_pos;

    mr = tach->max_rpm;
    n = mr + 999;
    thousands = n / 1000;
    tach->max_rpm_round = thousands * 1000;
    n = thousands * 4 - 1;
    tach->num_ticks = n;
    tach->redline_idx = tach->redline_rpm / 250;
    last = thousands * 4 - 2;

    for (i = 0; i <= last; i++) {
        tick_pos = i & 3;
        if (tick_pos == 0) {
            tick_pos = 512;
        } else if ((i & 1) == 0) {
            tick_pos = 534;
        } else {
            tick_pos = 556;
        }
        tach->ticks[i].pts[1].x = tick_pos;
        tick_pos = 624;
        tach->ticks[i].pts[2].x = tick_pos;
        tick_pos = 512;
        tach->ticks[i].pts[1].y = 0;
        tach->ticks[i].pts[2].y = 0;
        tach->ticks[i].pts[3].x = tick_pos;
        tach->ticks[i].pts[3].y = 0;
        tick_pos = (i * 2298) / last + 1399;
        for (j = 0; j < 3; j++) {
            rotate_meter_point(&tach->ticks[i].pts[j + 1].x, (short)tick_pos, 0, 0);
        }
        tach->ticks[i].pts[0].x = 416;
        tach->ticks[i].pts[0].y = 0;
        rotate_meter_point(&tach->ticks[i].pts[0].x, (short)tick_pos, 0, 0);
    }
}
