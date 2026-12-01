/* The selected row's highlight: a shaded bar whose level pulses between 0 and 128. */
typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) Box24F80;

static int bar_pulse_step = 1;
static int bar_pulse_level = 0x7f;
void *draw_filled_rect();

void draw_selection_bar(int ot, int x, int y, int w, int slow)
{
    short h = 30;
    short step;
    short x2, y2;
    Box24F80 rect;

    if (x >= 641 || (unsigned int)y >= 481) {
        return;
    }
    if (slow != 0) {
        step = (short)(bar_pulse_step * 2.5);
    } else {
        step = bar_pulse_step * 5;
    }
    x2 = x + w - 1;
    y2 = h + y - 1;
    {
        Box24F80 bounds;
        bounds.x0 = x;
        bounds.y0 = y;
        bounds.x1 = x2;
        bounds.y1 = y2;
        rect = bounds;
    }
    draw_filled_rect(ot, &rect, *(unsigned char *)&bar_pulse_level);
    bar_pulse_level += step;
    if (bar_pulse_level >= 129) {
        bar_pulse_step = -1;
        bar_pulse_level = 128;
    }
    if (bar_pulse_level < 0) {
        bar_pulse_step = 1;
        bar_pulse_level = 0;
    }
}
