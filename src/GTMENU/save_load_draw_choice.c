typedef struct {
    int a, b;
} SaveLoadOptionBox;

extern SaveLoadOptionBox g_gtmenu_saveload_opt_boxes[];
extern int g_gtmenu_saveload_pulse_state;

void pulse_box(int, SaveLoadOptionBox *, void *);
void darken_box(int, SaveLoadOptionBox *, int);

void save_load_draw_choice(int a0, int a1)
{
    pulse_box(a0, &g_gtmenu_saveload_opt_boxes[a1], &g_gtmenu_saveload_pulse_state);
    darken_box(a0, &g_gtmenu_saveload_opt_boxes[a1 ^ 1], 128);
}
