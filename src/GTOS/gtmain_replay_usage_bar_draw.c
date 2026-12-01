typedef struct {
    char name[34];
    unsigned short sectors;
    char metadata[16];
} ReplayUsageEntry;

typedef struct {
    unsigned char count;
    unsigned char pad;
    unsigned short used_sectors;
    unsigned short total_sectors;
    unsigned short reserved;
    ReplayUsageEntry items[1];
} ReplayUsage;

typedef union {
    struct { short left, top, right, bottom; } edge;
    unsigned int words[2];
} UsageBox;

extern char *g_gtmain_mc_replay_header_ptr;
extern short g_gtmain_replay_need_sectors;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_mc_need_sector_fmt[];
extern char g_gtmain_str_mc_sector_free_fmt[];
#define NEED_FORMAT g_gtmain_str_mc_need_sector_fmt
#define FREE_FORMAT g_gtmain_str_mc_sector_free_fmt
#else
extern char g_jp_str_80093338[];
extern char g_jp_str_80093348[];
#define NEED_FORMAT g_jp_str_80093338
#define FREE_FORMAT g_jp_str_80093348
#endif

extern int menu_palette_color_gtmain(int, int);
extern int menu_gray_color(int);
extern int crt_sprintf_gtos_alias(char *, const char *, ...);
extern void font_set_mode(int);
extern void font_set_tint(unsigned int);
extern void font_set_face(int);
extern int font_string_width(int, char *);
extern int font_print_string();
extern void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);
extern void *add_tpage_prim(unsigned int *, unsigned short);
extern int draw_rect_outline(unsigned int *, unsigned int *, unsigned int);

void gtmain_replay_usage_bar_draw(unsigned int *ot, int x, int y, int alpha, int index, int saving)
{
    UsageBox rect;
    char text[256];
    UsageBox box;
    ReplayUsage *list = (ReplayUsage *)g_gtmain_mc_replay_header_ptr;
    int used = list->used_sectors;
    int total = list->total_sectors;
    int width = used * 288 / total;
    int count = list->count;
    int first, last;
    int left, right;
    int p, q;

    font_set_mode(0);
    font_set_tint(menu_palette_color_gtmain(6, (alpha >> 1) - (alpha >> 3)));
    font_set_face(1);
    if (saving) {
        int need_width;
        crt_sprintf_gtos_alias(text, NEED_FORMAT, g_gtmain_replay_need_sectors);
        need_width = font_string_width(1, text);
        need_width -= 136;
        font_print_string(ot, x - need_width, y, text);
    }
    crt_sprintf_gtos_alias(text, FREE_FORMAT, count, total - used, total);
    font_print_string(ot, x - (font_string_width(1, text) >> 1), y + 9, text);

    if (saving) {
        if (index >= count)
            first = used;
        else
            first = used - list->items[index].sectors;
        last = first + g_gtmain_replay_need_sectors;
        if (last <= total) {
            left = first * 288 / total;
            right = last * 288 / total;
            if (index <= count) {
                int offset;
                q = y + 19;
                offset = left - 144;
                p = (x + offset) + (right - left) - 1;
                first = x + offset;
                last = y + 20;
                box.edge.left = first; box.edge.top = q; box.edge.right = p; box.edge.bottom = last;
                rect = box;
                draw_rect_poly(ot, rect.words, ((alpha << 7) & 0xff00) | ((alpha & 0xff) << 16) | 0x02000000);
            }
        }
    }
    add_tpage_prim(ot, 544);
    if (index < count) {
        last = used;
        right = last * 288 / total;
        first = last - list->items[index].sectors;
        left = first * 288 / total;
        if (index <= count) {
            int offset;
            q = y + 19;
            offset = left - 144;
            p = (x + offset) + (right - left) - 1;
            first = x + offset;
            last = y + 20;
            box.edge.left = first; box.edge.top = q; box.edge.right = p; box.edge.bottom = last;
            rect = box;
            draw_rect_poly(ot, rect.words, 0x02000000);
            add_tpage_prim(ot, 512);
        }
    }
    if (width > 0) {
        last = x - 144; q = y + 19; p = width + x - 145; first = y + 20;
        box.edge.left = last; box.edge.top = q; box.edge.right = p; box.edge.bottom = first;
        rect = box;
        draw_rect_poly(ot, rect.words, menu_palette_color_gtmain(4, alpha));
    }
    p = x - 145; first = y + 18; last = x + 144; q = y + 21;
    box.edge.left = p; box.edge.top = first; box.edge.right = last; box.edge.bottom = q;
    rect = box;
    draw_rect_outline(ot, rect.words, menu_gray_color(alpha >> 2));
    draw_rect_poly(ot, rect.words, menu_gray_color(1));
    add_tpage_prim(ot, 544);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
const char replay_missing_car[4] = "...";
#endif
