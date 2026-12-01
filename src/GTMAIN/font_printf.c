#include <stddef.h>
#include <stdarg.h>

void font_draw_char();
void font_set_pos();
void font_set_ot();
void fmt_vformat();

void font_printf(int a0, int a1, int a2, char *fmt, ...)
{
    va_list ap;

    font_set_ot(a0);
    font_set_pos(a1, a2);
    va_start(ap, fmt);
    fmt_vformat(font_draw_char, fmt, ap);
    va_end(ap);
}
