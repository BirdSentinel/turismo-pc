#ifndef GTMAIN_KEYBOARD_INPUT_H
#define GTMAIN_KEYBOARD_INPUT_H

#include "keyboard.h"

void gtmain_keyboard_state_init(KbState *kb, int max_len, int width, char *str);
int keyboard_set_text(KbState *kb, const char *str);
int keyboard_input(KbState *kb, unsigned short *pad);

#endif
