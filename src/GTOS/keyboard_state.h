#ifndef GTOS_KEYBOARD_STATE_H
#define GTOS_KEYBOARD_STATE_H

#include "keyboard.h"

void keyboard_state_init(KbState *kb, int max_len, int width, char *str);
int kb_set_text(KbState *kb, const char *str);

#endif
