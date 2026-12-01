/* Time text: draw a formatted time on an 8-pixel pitch, centring the narrow 1. */
const char glyph_text[4] = " ";
static char narrow_time_char_dx[12] = { 8, 8, 4, 8, 8, 4, 8, 8, 8, 0, 0, 0 };
static char narrow_hours_time_char_dx[12] = { 8, 8, 8, 8, 4, 8, 8, 4, 8, 8, 8, 0 };
int time_has_hours();
int font_print_string();

void draw_time_narrow(int ot, int x, int y, char *str)
{
    char *width = narrow_time_char_dx;
    char *glyph = (char *)glyph_text;
    char *end;
    int one;

    if (time_has_hours(str)) {
        width = narrow_hours_time_char_dx;
    }
    one = '1';
    end = width + 9;
    do {
        char c = *str++;
        *glyph = c;
        if (!c) {
            break;
        }
        if (c == one) {
            font_print_string(ot, x + 2, y, glyph);
        } else {
            font_print_string(ot, x, y, glyph);
        }
        x += *width++;
    } while ((int)width < (int)end);
}
