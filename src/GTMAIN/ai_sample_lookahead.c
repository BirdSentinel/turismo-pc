int course_line_sample();
int course_line_sample_open();

typedef struct {
    char lead_padding[0x3c];
    int pos_x, pos_y;
    char between_pos_and_track_padding[0x70c - 0x44];
    int track_pos;
    char before_line_mode_padding[0x778 - 0x710];
    unsigned char line_mode, line_hint;
} Car;

int ai_sample_lookahead(Car *car, int ahead, int *dx_out, int *dy_out)
{
    int i = 0;
    int point[2];
    int *yp = point + 1;
    int line = car->line_mode, partial_line = 4;
    int step = 0x10000;
    int hint = car->line_hint;
    /* kept: the plain form compiles differently; cause not established */
    register int dx __asm__("$5");
    register int dy __asm__("$4");
    register int ax __asm__("$3");
    int ay, min;

    for (;;) {
        int pos = ahead + car->track_pos;
        if (line != partial_line) {
            course_line_sample(line, hint, pos, point, yp);
        } else {
            course_line_sample_open(line, hint, pos, point, yp);
        }
        dx = point[0];
        ax = car->pos_x;
        dx -= ax;
        dy = point[1];
        dy -= car->pos_y;
        ax = -dx;
        ay = -dy;
        if (ax < 0) {
            ax = dx;
        }
        min = ax;
        if (ay < 0) {
            ay = -ay;
        }
        if (ay < min) {
            min = ay;
        }
        ax += ay;
        ax -= min >> 1;
        ax = ax < 0x5000;
        if (ax) {
            if (i < 9) {
                ahead += step;
            }
            ++i;
            if (i < 10) {
                continue;
            }
        }
        break;
    }
    *dx_out = dx;
    *dy_out = dy;
    return ahead;
}
