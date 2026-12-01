extern short g_gtmenu_ascii_font_id;
extern unsigned char g_gtmenu_ascii_font_state[];
int menu_font_line_height(int);
int measure_kerned_string(void *, char *);
int strlen(char *);

int menu_font_measure_text(int a0, char *a1)
{
    char buf[2048];
    register unsigned char *font __asm__("$21");
    int total = 0;
    int mode = 0;
    int half;
    int k;

    half = menu_font_line_height(g_gtmenu_ascii_font_id) / 2;
    font = g_gtmenu_ascii_font_state;
    __asm__("" : "=r"(font) : "0"(font));
    if (a1 == 0) {
        return 0;
    }
    for (k = 0; *a1 != 0; a1++, k++) {
        unsigned char c = *a1;
        if ((unsigned int)(c - 0x80) < 0x18) {
            if (mode == 0) {
                buf[k] = 0;
                total += measure_kerned_string(font, buf);
                mode = 1;
                k = 0;
            }
            buf[k++] = *a1++;
        } else {
            if (mode != 0) {
                buf[k] = 0;
                total += strlen(buf) * half;
                mode = 0;
                k = 0;
            }
        }
        {
            register unsigned char ch __asm__("$3") = *a1;
            buf[k] = ch;
            __asm__ volatile ("" : : "r"(a1));
        }
    }
    buf[k] = 0;
    if (mode != 0) {
        total += strlen(buf) * half;
    } else {
        total += measure_kerned_string(font, buf);
    }
    return total;
}
