#ifndef GTOS_DISPLAY_H
#define GTOS_DISPLAY_H

/* The display record's global and the buffer a routine acts on. */
#include "disp_state.h"

#define DISP_FRONT 0
#define DISP_BACK 1
#define DISP_BOTH 2

extern DispState g_gtos_disp_state;

#endif
