#include "menu_context.h"

/* Steps the menu runner's slide: phases 1-2 slide one offset down and 3-4 the
 * other, each by its own speed, until it passes zero. */
extern char *g_gtmain_menu_runner_ptr;

void menu_step_slide_transition(void)
{
    struct MenuContext *runner = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    int phase = runner->slide;
    if (phase <= MENU_SCREEN_SLIDE_NONE) {
        return;
    }
    if (phase < MENU_SCREEN_SLIDE_DOWN) {
        runner->slide_x -= runner->step_x;
        if (runner->slide_x < 0) {
            runner->slide = MENU_SCREEN_SLIDE_NONE;
        }
    } else if (phase <= MENU_SCREEN_SLIDE_UP) {
        runner->slide_y -= runner->step_y;
        if (runner->slide_y < 0) {
            runner->slide = MENU_SCREEN_SLIDE_NONE;
        }
    }
}

const char menu_escape_debug[20] = "menu escape com.\n";
