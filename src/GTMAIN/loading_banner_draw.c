#include <sys/types.h>
extern char g_gtmain_eu_str_loading[];
int font_set_face();
int font_set_tint();
int font_string_width();
int font_print_string();
u_long *video_ot_last_tag();

int draw_loading_banner(void)
{
    int v1;
    int v2;
    u_long *v3;

    v1 = (int)g_gtmain_eu_str_loading;
    v2 = font_string_width(3, v1);
    font_set_face(3);
    font_set_tint(0x808080);
    v3 = video_ot_last_tag(0);
    return font_print_string(v3, 0x140 - v2 >> 1, 0x6c, v1);
}
