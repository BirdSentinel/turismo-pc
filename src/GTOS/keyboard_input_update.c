#include "keyboard.h"

char g_gtmain_kb_measure_char_buf[4] = " ";
int menu_step_value();
void menu_play_sfx(int);
int keyboard_grid_char();
int font_string_width_gtos();

int keyboard_input_update(char *kb_arg, int pad_arg)
{
    int ret;
    int i;
    int buttons;
    int len;
    int pos;
    char *str;

    ret = -1;
    i = 16;
    buttons = ((unsigned short *)pad_arg)[2] | ((unsigned short *)pad_arg)[4];
    if (((KbState *)kb_arg)->width != 0) {
        ((KbState *)kb_arg)->pos = menu_step_value(buttons, ((KbState *)kb_arg)->pos, ((KbState *)kb_arg)->len + 1, 0x400, 0x800, 0, 0);
    }
    switch (((KbState *)kb_arg)->row) {
    case 6:
        break;
    case 5:
        i = 15;
    default:
        ((KbState *)kb_arg)->col = menu_step_value(buttons, ((KbState *)kb_arg)->col, i, 0x80, 0x20, 0, 1);
        break;
    }
    ((KbState *)kb_arg)->row = menu_step_value(buttons, ((KbState *)kb_arg)->row, 7, 0x10, 0x40, 0, 1);
    if (((KbState *)kb_arg)->col == 15 && ((KbState *)kb_arg)->row == 5) {
        ((KbState *)kb_arg)->col = 14;
    }
    buttons = ((unsigned short *)pad_arg)[2];
    len = ((KbState *)kb_arg)->len;
    pos = ((KbState *)kb_arg)->pos;
    str = ((KbState *)kb_arg)->str;
    if (buttons & 8) {
        ret = 0;
    } else {
        if (buttons & 0x6000) {
            int ch = keyboard_grid_char(((KbState *)kb_arg)->col, ((KbState *)kb_arg)->row);
            if (ch < 0) {
                ret = 0;
            } else {
                if (len >= ((KbState *)kb_arg)->max_len) {
                    menu_play_sfx(6);
                    return ret;
                }
                g_gtmain_kb_measure_char_buf[0] = ch;
                i = font_string_width_gtos(2, str) + font_string_width_gtos(2, g_gtmain_kb_measure_char_buf);
                if (((KbState *)kb_arg)->width != 0 && i >= ((KbState *)kb_arg)->width) {
                    menu_play_sfx(6);
                    return ret;
                }
                for (i = len + 1; i > pos; i--) {
                    str[i] = str[i - 1];
                }
                str[pos] = ch;
                ((KbState *)kb_arg)->pos++;
                ((KbState *)kb_arg)->len++;
                menu_play_sfx(5);
                if (((KbState *)kb_arg)->width == 0 && ((KbState *)kb_arg)->len >= ((KbState *)kb_arg)->max_len) {
                    ((KbState *)kb_arg)->col = 7;
                    ((KbState *)kb_arg)->row = 6;
                }
            }
        }
        if ((buttons & 0x1000) && ((KbState *)kb_arg)->width != 0) {
            ret = -2;
        }
        if ((((unsigned short *)pad_arg)[2] | ((unsigned short *)pad_arg)[4]) & 0x8000) {
            if (pos == 0) {
                menu_play_sfx(6);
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
                ((KbState *)kb_arg)->pos--;
                ((KbState *)kb_arg)->len--;
                menu_play_sfx(3);
            }
        }
    }
    return ret;
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm(
    "\t.globl\tg_gtos_keyboard_grid_chars_us\ng_gtos_keyboard_grid_chars_us = g_gtmain_kb_measure_char_buf\n"
#ifdef VERSION_EU
    "\t.globl\tg_gtos_keyboard_grid_chars_eu\ng_gtos_keyboard_grid_chars_eu = g_gtmain_kb_measure_char_buf\n"
#endif
);
#endif
