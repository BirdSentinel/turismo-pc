#include "scroll_menu.h"

extern struct ScrollMenu tune_file_menu;
extern char *tune_file_help[];
void scroll_menu_draw();
void tune_help_text_draw();
void draw_car_course_names();
void tune_part_sprites_draw();

int tune_file_draw(int ot, int x, int y, int fb_y, int shade)
{
    scroll_menu_draw(ot, &tune_file_menu, x + 0x4a, y + 0x50, fb_y, shade, 0, 0);
    tune_help_text_draw(ot, tune_file_help[tune_file_menu.selected], x, y, shade);
    draw_car_course_names(ot, x, y, shade);
    tune_part_sprites_draw(ot, x, y, shade);
    return 0;
}
