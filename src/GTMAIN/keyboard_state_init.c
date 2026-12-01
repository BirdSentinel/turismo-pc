/* On-screen keyboard state and its text buffer. */
#include "keyboard_input.h"

void gtmain_keyboard_state_init(KbState *kb, int max_len, int width, char *str)
{
    *str = 0;
    kb->pos = 0;
    kb->len = 0;
    kb->str = str;
    kb->col = 0;
    kb->row = KEYBOARD_FIRST_CHAR_ROW;
    kb->max_len = max_len;
    kb->width = width;
}
