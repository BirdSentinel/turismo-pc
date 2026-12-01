#include <stddef.h>
#include <stdarg.h>

void font_putc_mono();
void font_set_pos();
void font_begin_ot();
void fmt_vformat();

void font_printf_mono(int a0, int a1, int a2, char *fmt, ...)
{
    va_list ap;

    font_begin_ot(a0);
    font_set_pos(a1, a2);
    va_start(ap, fmt);
    fmt_vformat(font_putc_mono, fmt, ap);
    va_end(ap);
}
