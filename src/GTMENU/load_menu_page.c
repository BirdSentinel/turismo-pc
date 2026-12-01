#include "page_background.h"

typedef struct {
    int f0;
    int f4;
} MenuPageDocNode;

typedef struct {
    unsigned char lead_padding[72];
    int has_hit_rects;
    unsigned short font_w;
    unsigned short font_h;
    unsigned short font_dy;
    unsigned char after_font_metrics_padding[10];
    int font_attr;
    unsigned char tail_padding[132];
} MenuPageDocState;

extern MenuPageDocState g_gtmenu_page_doc_list;
extern short g_gtmenu_title_idle_frames;
extern unsigned short g_gtmenu_cur_page_id;
extern char g_gtmenu_cursor_vis_flags[4];

void shop_lists_clear();
void car_list_load_for_page();
void page_invalidate_hit_rects();
void page_widgets_instantiate();
void page_widgets_free();
void flush_menu_frames();
void free_page_nodes();
void free_page_anchors();
int load_menu_resource_by_name();
void delay_pad_input();
void clear_back_page();
void reset_page_layout();
void set_background_state();
void free_link_area_groups();
int alloc_page_node_list();
unsigned char *parse_tag_anchor();
char *parse_tag_area();
int parse_tag_basefont();
char *parse_tag_body();
unsigned char *parse_tag_br();
int parse_tag_caption();
char *parse_tag_div();
int parse_tag_dl();
int parse_tag_font();
char *parse_tag_heading();
unsigned char *parse_tag_frameset();
char *parse_tag_hr();
char *parse_tag_img();
unsigned char *parse_tag_list_item();
int parse_tag_skip_byte();
char *parse_tag_paragraph();
char *parse_tag_table();
char *parse_tag_td();
char *parse_tag_th();
char *parse_tag_tr();
char *parse_tag_ul();
char *parse_tag_ol();
char *parse_tag_map();
int read_page_string();
void append_page_text();
void append_page_tag_node();
int append_page_node();
void set_cursor_visibility();
void reset_cursor_timer();

void load_menu_page(char *page_name)
{
    MenuPageDocNode *doc = *(MenuPageDocNode **)&g_gtmenu_page_doc_list;
    char buf[4096];
    unsigned short len;

    flush_menu_frames();
    if (page_name != 0) {
        char *p;
        unsigned char c;
        reset_page_layout();
        set_background_state(1);
        page_widgets_free();
        if (g_gtmenu_page_doc_list.has_hit_rects != 0) {
            page_invalidate_hit_rects();
        }
        if (g_gtmenu_cur_page_id != 7) {
            shop_lists_clear();
            car_list_load_for_page(g_gtmenu_cur_page_id);
        }
        free_page_anchors();
        free_link_area_groups();
        if (doc != 0) {
            free_page_nodes();
        } else {
            doc = (MenuPageDocNode *)alloc_page_node_list();
            doc->f4 = 0;
            doc->f0 = 0;
            *(MenuPageDocNode **)&g_gtmenu_page_doc_list = doc;
        }
        clear_back_page();
        p = (char *)load_menu_resource_by_name(page_name);
        p += 0x10;
        while (*p != 0) {
            c = *(unsigned char *)p;
            switch (c & 0x7f) {
            case 1: p = (char *)parse_tag_anchor(doc, p); break;
            case 5: p = parse_tag_area(doc, p); break;
            case 9: p = (char *)parse_tag_basefont(p); break;
            case 0xd: p = parse_tag_body(doc, p); break;
            case 0xe: p = (char *)parse_tag_br(doc, p); break;
            case 0xf: p = (char *)parse_tag_caption(doc, p); break;
            case 0x17: p = parse_tag_div(p); break;
            case 0x18: p = (char *)parse_tag_dl(p); break;
            case 0x1b: p = (char *)parse_tag_font(doc, p); break;
            case 0x1c: p = parse_tag_heading(doc, p); break;
            case 0x1e: p = (char *)parse_tag_frameset(doc, p); break;
            case 0x27: p = parse_tag_hr(doc, p); break;
            case 0x29: p = parse_tag_img(doc, p); break;
            case 0x3a: p = (char *)parse_tag_list_item(p); break;
            case 0x34: p = (char *)parse_tag_skip_byte(p); break;
            case 0x35: p = parse_tag_paragraph(doc, p); break;
            case 0x40: p = parse_tag_table(doc, p); break;
            case 0x41: p = parse_tag_td(p); break;
            case 0x44: p = parse_tag_th(p); break;
            case 0x46: p = parse_tag_tr(p); break;
            case 0x49: p = parse_tag_ul(p); break;
            case 0x33: p = parse_tag_ol(p); break;
            case 0x2f: p = parse_tag_map(p); break;
            case 0x42:
                p = (char *)read_page_string(p + 1, buf, &len);
                append_page_text(doc, buf, len);
                break;
            default:
                append_page_tag_node(doc, (unsigned char)*p++);
                break;
            }
        }
        if (g_gtmenu_page_pending_bg_node != 0) {
            append_page_node(doc, g_gtmenu_page_pending_bg_node);
        }
        *(MenuPageDocNode **)&g_gtmenu_page_doc_list = doc;
        g_gtmenu_cursor_vis_flags[0] = 0;
        if (((unsigned char *)g_gtmenu_cursor_vis_flags)[2] != 0) {
            set_cursor_visibility(0, 0);
            reset_cursor_timer();
        }
        if (g_gtmenu_cur_page_id == 0x28f) {
            g_gtmenu_title_idle_frames = 0;
        }
        page_widgets_instantiate();
        delay_pad_input();
    }
}
