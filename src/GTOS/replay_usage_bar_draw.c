typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) Rect;

typedef struct {
    char pad[0x22];
    unsigned short sectors;
    char tail_padding[0x10];
} McSlot;

typedef struct {
    unsigned char file_count;
    unsigned char after_file_count_padding;
    unsigned short used_sectors;
    unsigned short total_sectors;
    unsigned short before_entries_padding;
    McSlot entries[15];
} McInfo;

extern char k_gtos_jp_mc_need_sector_fmt[];
extern char k_gtos_jp_mc_files_free_sector_fmt[];
extern short g_gtos_replay_need_sectors;
extern char *g_gtos_replay_header_ptr;

int menu_palette_color(int, int);
int pack_gray_rgb(int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(unsigned int);
int font_string_width_gtos(int, char *);
void bmp_font_draw_string(int, int, int, char *);
void *add_rect_outline();
int crt_sprintf_gtos_alias(char *, const char *, ...);

void replay_usage_bar_draw(int ot, int x, int y, int fade, int sel, int mode)
{
    Rect rect;
    char buf[256];
    McInfo *mc = (McInfo *)g_gtos_replay_header_ptr;
    int used = mc->used_sectors;
    int total = mc->total_sectors;
    int bar_w = (used * 288) / total;
    int files = mc->file_count;
    int base_used, end_used, x_start, x_end;

    font_set_code(0);
    bmp_font_set_color(menu_palette_color(6, (fade >> 1) - (fade >> 3)));
    bmp_font_select(1);

    if (mode != 0) {
        int need = g_gtos_replay_need_sectors;
        int dx;
        crt_sprintf_gtos_alias(buf, k_gtos_jp_mc_need_sector_fmt, need);
        dx = font_string_width_gtos(1, buf) - 136;
        bmp_font_draw_string(ot, x - dx, y, buf);
    }

    crt_sprintf_gtos_alias(buf, k_gtos_jp_mc_files_free_sector_fmt, files, total - used, total);
    bmp_font_draw_string(ot, x - (font_string_width_gtos(1, buf) >> 1), y + 9, buf);

    if (mode != 0) {
        if (sel >= files)
            base_used = used;
        else
            base_used = used - mc->entries[sel].sectors;
        end_used = base_used + g_gtos_replay_need_sectors;
        if (end_used <= total) {
            x_start = (base_used * 288) / total;
            x_end = (end_used * 288) / total;
            if (sel <= files) {
                int off = x_start - 144;
                int rx = x + off;
                short y0 = y + 19;
                short x1 = rx + (x_end - x_start) - 1;
                short y1 = y + 20;
                Rect t;
                t.x0 = rx;
                t.y0 = y0;
                t.x1 = x1;
                t.y1 = y1;
                rect = t;
                add_rect_f4((unsigned int *)ot, (unsigned int *)&rect, ((fade << 7) & 0xff00) | ((fade & 0xff) << 16) | 0x02000000);
            }
        }
    }

    add_draw_mode((unsigned int *)ot, 0x220);

    if (sel < files) {
        end_used = used;
        x_end = (end_used * 288) / total;
        base_used = end_used - mc->entries[sel].sectors;
        x_start = (base_used * 288) / total;
        if (sel <= files) {
            int off = x_start - 144;
            int rx = x + off;
            short y0 = y + 19;
            short x1 = rx + (x_end - x_start) - 1;
            short y1 = y + 20;
            Rect t;
            t.x0 = rx;
            t.y0 = y0;
            t.x1 = x1;
            t.y1 = y1;
            rect = t;
            add_rect_f4((unsigned int *)ot, (unsigned int *)&rect, 0x02000000);
            add_draw_mode((unsigned int *)ot, 0x200);
        }
    }

    if (bar_w > 0) {
        short x0 = x - 144;
        short y0 = y + 19;
        short x1 = bar_w + x - 145;
        short y1 = y + 20;
        Rect t;
        t.x0 = x0;
        t.y0 = y0;
        t.x1 = x1;
        t.y1 = y1;
        rect = t;
        add_rect_f4((unsigned int *)ot, (unsigned int *)&rect, menu_palette_color(4, fade));
    }

    {
        short x0 = x - 145;
        short y0 = y + 18;
        short x1 = x + 144;
        short y1 = y + 21;
        Rect t;
        t.x0 = x0;
        t.y0 = y0;
        t.x1 = x1;
        t.y1 = y1;
        rect = t;
    }
    add_rect_outline(ot, &rect, pack_gray_rgb(fade >> 2));
    add_rect_f4((unsigned int *)ot, (unsigned int *)&rect, pack_gray_rgb(1));
    add_draw_mode((unsigned int *)ot, 0x220);
}
