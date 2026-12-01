struct Slot {
    int f0;
    int f4;
    int f8;
    int f12;
    signed char f16;
    char pad[3];
};
struct TexHdr {
    char pad[14];
    short count;
};
extern signed char k_gtos_arcade_car_slot_map[][4];
extern struct Slot g_gtos_carcade_slots[][4];
extern signed char g_gtos_car_preview_ready[];
extern signed char g_gtos_car_preview_stage[];
extern unsigned char g_gtos_ui_blink_phase;
extern struct TexHdr g_gtos_p1_car_tex_buf;
extern struct TexHdr g_gtos_p2_car_tex_buf;
extern struct TexHdr g_gtos_p1_car_model_buf;
extern struct TexHdr g_gtos_p2_car_model_buf;
void lz77_decompress(void *, int, int);
void load_texture_page();
void load_car_clut(void *, int, int);
void car_model_relocate(void *, int);

void carcade_upload_car_step(int a0, int a1, int a2)
{
    int idx = k_gtos_arcade_car_slot_map[a0][a1];
    struct TexHdr *buf;
    int tp, cx, cy, n, i;

    if (g_gtos_carcade_slots[a2][idx].f16 == 0) {
        g_gtos_car_preview_ready[a2] = 0;
        return;
    }
    switch (g_gtos_car_preview_stage[a2]) {
    case 0:
        g_gtos_car_preview_stage[a2] = 1;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    {
        signed char *p = &g_gtos_car_preview_stage[a2];
        (*p)++;
        break;
    }
    case 5:
    {
        struct Slot *sl;
        if (a2 == 0) {
            if (g_gtos_ui_blink_phase & 1) {
                break;
            }
            buf = &g_gtos_p1_car_tex_buf;
        } else {
            if ((g_gtos_ui_blink_phase & 1) == 0) {
                break;
            }
            buf = &g_gtos_p2_car_tex_buf;
        }
        sl = (struct Slot *)((char *)g_gtos_carcade_slots + (idx * 20 + a2 * 80));
        lz77_decompress(buf, sl->f0, sl->f4);
        g_gtos_car_preview_stage[a2] = 6;
        break;
    }
    case 6:
        if (a2 == 0) {
            if (g_gtos_ui_blink_phase & 1) {
                break;
            }
            buf = &g_gtos_p1_car_tex_buf;
            tp = 21;
            cx = 384;
        } else {
            if ((g_gtos_ui_blink_phase & 1) == 0) {
                break;
            }
            buf = &g_gtos_p2_car_tex_buf;
            tp = 23;
            cx = 512;
        }
        cy = 256;
        load_texture_page(buf, tp);
        n = buf->count;
        for (i = 0; i < n; i++) {
            load_car_clut(buf, (cx >> 4) | (cy << 6), i);
            cy += 4;
        }
        g_gtos_car_preview_stage[a2] = 7;
        break;
    case 7:
    {
        struct Slot *sl;
        if (a2 == 0) {
            if (g_gtos_ui_blink_phase & 1) {
                break;
            }
            buf = &g_gtos_p1_car_model_buf;
            tp = 21;
        } else {
            if ((g_gtos_ui_blink_phase & 1) == 0) {
                break;
            }
            buf = &g_gtos_p2_car_model_buf;
            tp = 23;
        }
        sl = (struct Slot *)((char *)g_gtos_carcade_slots + (idx * 20 + a2 * 80));
        lz77_decompress(buf, sl->f8, sl->f12);
        g_gtos_car_preview_stage[a2] = 8;
        car_model_relocate(buf, tp);
        break;
    }
    }
    g_gtos_car_preview_ready[a2] = 1;
}
