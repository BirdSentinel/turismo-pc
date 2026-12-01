/* Key grid and text editing for the on-screen keyboard. */
#include "keyboard_input.h"

static int keyboard_grid_char_gtmain(signed char col, signed char row)
{
    int r;
    if (row < KEYBOARD_DONE_ROW) {
        int s = row << 4;
        int t;
        __asm__("" : "=r"(s) : "0"(s));
        t = col + 32;
        __asm__("" : "=r"(t) : "0"(t));
        r = s + t;
    } else {
        r = -1;
    }
    return r;
}

extern char g_gtmain_keyboard_char_measure_buf[];
int menu_step_cursor();
void menu_play_sfx_gtmain(int);
int font_string_width(int, char *);

int keyboard_input(KbState *kb, unsigned short *pad)
{
    int ret;
    int i;
    int buttons;
    int len;
    int pos;
    char *str;

    ret = -1;
    i = 16;
    buttons = pad[2] | pad[4];
    if (kb->width != 0) {
        kb->pos = menu_step_cursor(buttons, kb->pos, kb->len + 1, 0x400, 0x800, 0, 0);
    }
    switch (kb->row) {
    case KEYBOARD_DONE_ROW:
        break;
    case KEYBOARD_LAST_CHAR_ROW:
        i = 15;
    default:
        kb->col = menu_step_cursor(buttons, kb->col, i, 0x80, 0x20, 0, 1);
        break;
    }
    kb->row = menu_step_cursor(buttons, kb->row, KEYBOARD_ROW_COUNT, 0x10, 0x40, 0, 1);
    if (kb->col == 15 && kb->row == KEYBOARD_LAST_CHAR_ROW) {
        kb->col = 14;
    }
    buttons = pad[2];
    len = kb->len;
    pos = kb->pos;
    str = kb->str;
    if (buttons & 8) {
        ret = 0;
    } else {
        if (buttons & 0x6000) {
            int ch = keyboard_grid_char_gtmain(kb->col, kb->row);
            if (ch < 0) {
                ret = 0;
            } else {
                if (len >= kb->max_len) {
                    menu_play_sfx_gtmain(6);
                    return ret;
                }
                g_gtmain_keyboard_char_measure_buf[0] = ch;
                i = font_string_width(KEYBOARD_TEXT_FONT, str) + font_string_width(KEYBOARD_TEXT_FONT, g_gtmain_keyboard_char_measure_buf);
                if (kb->width != 0 && i >= kb->width) {
                    menu_play_sfx_gtmain(6);
                    return ret;
                }
                for (i = len + 1; i > pos; i--) {
                    str[i] = str[i - 1];
                }
                str[pos] = ch;
                kb->pos++;
                kb->len++;
                menu_play_sfx_gtmain(5);
                if (kb->width == 0 && kb->len >= kb->max_len) {
                    kb->col = 7;
                    kb->row = KEYBOARD_DONE_ROW;
                }
            }
        }
        if ((buttons & 0x1000) && kb->width != 0) {
            ret = -2;
        }
        if ((pad[2] | pad[4]) & 0x8000) {
            if (pos == 0) {
                menu_play_sfx_gtmain(6);
            } else {
                i = pos;
                if (pos <= len) {
                    char *p = (char *)(i + (int)str);
                    do {
                        p[-1] = p[0];
                        i++;
                        p++;
                    } while (i <= len);
                }
                kb->pos--;
                kb->len--;
                menu_play_sfx_gtmain(3);
            }
        }
    }
    return ret;
}
asm("\t.globl\tkeyboard_grid_char\nkeyboard_grid_char = keyboard_grid_char_gtmain\n");
