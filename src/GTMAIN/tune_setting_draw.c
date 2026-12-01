struct TuneSpriteEntry {
    int f0;
    int f4;
    int f8;
    int fc;
};
extern struct TuneSpriteEntry g_gtmain_tune_diagram_sprites[];
void add_sprite_prim(int, int, int, int, int);

void tune_diagram_sprite_draw(int a0, int a1, int a2, int a3, int a4)
{
    int xy = (a1 & 0xffff) | (a2 << 16);
    struct TuneSpriteEntry *s = &g_gtmain_tune_diagram_sprites[a3];
    add_sprite_prim(a0, xy, s->fc, s->f8, a4);
}

typedef struct {
    char b[96];
} TuneCarRecordSnapshot;

typedef struct {
    short lead_padding;
    short mid_padding;
    short before_limit_padding;
    unsigned short f6;
    short f8;
} TuneSliderItem;

typedef struct {
    short x;
    short y;
    signed char spr;
    signed char mode;
} TuneDiagramPartRow;

typedef struct {
    int buf_f0[2];
    int buf_e8[27];
    int buf_7c[15];
} TuneDynoWorkBuf;

extern int g_gtmain_setup_selected_category;
extern int g_gtmain_active_slider_menu;
extern char g_gtmain_active_slider_selected_idx[];
extern TuneSliderItem *g_gtmain_active_slider_items_ptr;

#if defined(VERSION_US) || defined(VERSION_EU)
/* Position and sprite rows include a mode byte and sentinel. */
TuneDiagramPartRow k_gtmain_diagram_layout_suspension[5] = {
    { 8, 128, 4, 0 },
    { 56, 128, 6, 1 },
    { 128, 128, 8, 0 },
    { 240, 120, 10, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_camber[7] = {
    { 112, 120, 24, 0 },
    { 108, 172, 28, 0 },
    { 132, 124, 27, 0 },
    { 176, 120, 25, 1 },
    { 196, 172, 29, 1 },
    { 172, 124, 26, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_stabilizer[3] = {
    { 76, 96, 12, 0 },
    { 192, 96, 13, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_brake[5] = {
    { 8, 128, 5, 0 },
    { 56, 128, 7, 1 },
    { 128, 128, 9, 0 },
    { 240, 120, 11, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_downforce[5] = {
    { 8, 144, 14, 0 },
    { 56, 112, 15, 1 },
    { 104, 144, 16, 0 },
    { 264, 112, 17, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_empty[1] = {
    { -1, -1, -1, -1 },
};
#else
/* Coordinate and sprite rows for the different part-menu displays. */
TuneDiagramPartRow k_gtmain_diagram_layout_suspension[5] = {
    { 8, 128, 4, 0 },
    { 56, 128, 6, 1 },
    { 128, 128, 8, 0 },
    { 240, 120, 10, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_camber[7] = {
    { 112, 120, 24, 0 },
    { 108, 172, 28, 0 },
    { 132, 124, 27, 0 },
    { 176, 120, 25, 1 },
    { 196, 172, 29, 1 },
    { 172, 124, 26, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_stabilizer[3] = {
    { 76, 96, 12, 0 },
    { 192, 96, 13, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_brake[5] = {
    { 8, 128, 5, 0 },
    { 56, 128, 7, 1 },
    { 128, 128, 9, 0 },
    { 240, 120, 11, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_downforce[5] = {
    { 8, 144, 14, 0 },
    { 56, 112, 15, 1 },
    { 104, 144, 16, 0 },
    { 264, 112, 17, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_empty[1] = {
    { -1, -1, -1, -1 },
};
#endif
static TuneDiagramPartRow *k_gtmain_diagram_layout_table[7] = {
    (void *)&k_gtmain_diagram_layout_suspension, (void *)&k_gtmain_diagram_layout_brake, (void *)&k_gtmain_diagram_layout_camber, (void *)&k_gtmain_diagram_layout_stabilizer,
    (void *)&k_gtmain_diagram_layout_empty, (void *)&k_gtmain_diagram_layout_downforce, (void *)&k_gtmain_diagram_layout_empty,
};
extern char g_gtmain_tune_part_preview_style[];
extern int g_gtmain_tune_help_text_ptr;
extern int g_gtmain_tune_setup_tab_index;
extern char g_gtmain_car_specs[];
extern int g_gtmain_tune_car_record_ptr;

void rebuild_player_car_spec();
int tune_setting_write();
void tune_help_text_draw();
void gear_chart_draw();
void dyno_chart_draw();
void dyno_bounds_update();
void dyno_bounds_reset();
void setting_slider_list_draw();
int car_measure_dyno();
int add_tpage_prim();

int tune_setting_draw(int ot, int origin_x, int origin_y, int screen_state, int shade)
{
    TuneCarRecordSnapshot saved;
    TuneDynoWorkBuf w;
    int half;
    int s0_flag;
    int s4_val;
    int c0, c1;
    unsigned int col0, col1;
    unsigned int hi;

    half = shade >> 1;
    saved = *(TuneCarRecordSnapshot *)g_gtmain_tune_car_record_ptr;

    c0 = shade / 6;
    c1 = shade >> 1;
    s0_flag = *(signed char *)g_gtmain_active_slider_selected_idx;
    s4_val = *(signed char *)&g_gtmain_setup_selected_category;
    if (s0_flag == 0) {
        c0 = c1;
        c1 = shade / 6;
    }
    col0 = (c0 & 0xff) | ((c0 & 0xff) << 8) | ((c0 & 0xff) << 16) | 0x03000000;
    col1 = (c1 & 0xff) | ((c1 & 0xff) << 8) | ((c1 & 0xff) << 16) | 0x03000000;

    hi = *(unsigned char *)g_gtmain_tune_part_preview_style >> 4;
    switch (hi) {
    case 4:
        {
            TuneSliderItem *obj = g_gtmain_active_slider_items_ptr;
            int old_f8 = obj->f8;
            obj->f8 = obj->f6 - 1;
            tune_setting_write(s4_val, *(signed char *)&g_gtmain_tune_setup_tab_index);
            dyno_bounds_reset(w.buf_f0);
            car_measure_dyno(g_gtmain_car_specs, w.buf_7c, w.buf_e8);
            dyno_bounds_update(w.buf_f0, w.buf_7c, w.buf_e8);
            obj->f8 = old_f8;
            tune_setting_write(s4_val, *(signed char *)&g_gtmain_tune_setup_tab_index);
            car_measure_dyno(g_gtmain_car_specs, w.buf_7c, w.buf_e8);
            dyno_chart_draw(ot, origin_x + 176, origin_y + 80, shade, w.buf_f0, shade, origin_x + 140, origin_y + 100, origin_x + 140, origin_y + 132, 1, 1);
            *(TuneCarRecordSnapshot *)g_gtmain_tune_car_record_ptr = saved;
            ot += 4;
            rebuild_player_car_spec();
            half >>= 2;
        }
        break;
    case 6:
        tune_setting_write(s4_val, *(signed char *)&g_gtmain_tune_setup_tab_index);
        gear_chart_draw(ot, origin_x + 176, origin_y + 102, shade, s0_flag, origin_x + 32, origin_y + 110);
        *(TuneCarRecordSnapshot *)g_gtmain_tune_car_record_ptr = saved;
        ot += 4;
        rebuild_player_car_spec();
        half >>= 2;
        break;
    default:
        {
            TuneDiagramPartRow *p = k_gtmain_diagram_layout_table[hi];
            for (;; p++) {
                unsigned int col = col0;
                switch (p->mode) {
                case 0:
                    break;
                case 1:
                    col = col1;
                    break;
                case -1:
                    goto done_loop;
                }
                tune_diagram_sprite_draw(ot, origin_x + p->x, origin_y + p->y, p->spr, col);
            }
        done_loop:;
        }
        break;
    }

    col0 = (half & 0xff) | ((half & 0xff) << 8) | ((half & 0xff) << 16) | 0x03000000;
    switch (*(unsigned char *)g_gtmain_tune_part_preview_style & 0xf) {
    case 0:
        tune_diagram_sprite_draw(ot, origin_x + 56, origin_y + 112, 0, col0);
        break;
    case 1:
        tune_diagram_sprite_draw(ot, origin_x + 56, origin_y + 96, 1, col0);
        break;
    case 2:
        tune_diagram_sprite_draw(ot, origin_x + 112, origin_y + 112, 2, col0);
        tune_diagram_sprite_draw(ot, origin_x + 160, origin_y + 112, 3, col0);
        break;
    case 3:
        tune_diagram_sprite_draw(ot, origin_x + 8, origin_y + 112, 2, col0);
        tune_diagram_sprite_draw(ot, origin_x + 56, origin_y + 112, 3, col0);
        tune_diagram_sprite_draw(ot, origin_x + 104, origin_y + 112, 0, col0);
        break;
    }

    add_tpage_prim(ot, 569);
    setting_slider_list_draw(ot, &g_gtmain_active_slider_menu, origin_x + 16, origin_y + 48, screen_state, shade);
    tune_help_text_draw(ot, g_gtmain_tune_help_text_ptr, origin_x, origin_y, shade);
    return 0;
}
