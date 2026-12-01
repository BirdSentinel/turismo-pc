#include "page_background.h"
#include "page_screen.h"

extern struct {
    int img_pos;
    int clut_pos;
} g_gtmenu_bg_img_vram_pos;

char *crt_strcpy(char *, const char *);
int image_ext_flags(char *);
int append_page_node(int, int);
void heap_free(void *);
int load_background_image(int, int, int);

void set_page_background_image(int list, char *name)
{
    PageNode *node;

    node = new_page_node();
    node->data.image = alloc_page_data(sizeof(PageImage));
    node->data.image->type = PAGE_NODE_IMAGE;
    crt_strcpy(node->data.image->name, name);
    node->data.image->flags = image_ext_flags(name) | PAGE_IMAGE_BACKGROUND;
    node->data.image->size.dim.w = g_gtmenu_page_screen_cfg.w;
    node->data.image->size.dim.h = g_gtmenu_page_screen_cfg.h;
    node->next = 0;
    if ((node->data.image->flags & 0x00100000U) != 0) {
        append_page_node(list, (int)node);
        g_gtmenu_page_pending_bg_node = 0;
        __asm__("" : : : "memory");
        node->data.image->size.dim.h = 480;
    } else if ((node->data.image->flags & 0x00010000U) != 0) {
        heap_free(node->data.raw);
        heap_free(node);
        load_background_image((int)name, g_gtmenu_bg_img_vram_pos.clut_pos, g_gtmenu_bg_img_vram_pos.img_pos);
        g_gtmenu_page_pending_bg_node = 0;
    } else {
        g_gtmenu_page_pending_bg_node = node;
    }
}
