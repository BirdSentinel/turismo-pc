#include <stddef.h>
#include <stdarg.h>

int font_mono_putc();
void font_set_pos();
void font_set_ot();
int fmt_vformat();

static void font_mono_printf(int a0, int a1, int a2, char *fmt, ...)
{
    va_list ap;

    font_set_ot(a0);
    font_set_pos(a1, a2);
    va_start(ap, fmt);
    fmt_vformat(font_mono_putc, fmt, ap);
    va_end(ap);
}
