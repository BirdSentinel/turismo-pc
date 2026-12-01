typedef struct {
    unsigned char lead_padding[0x10];
    int flags;
    unsigned char after_flags_padding[0x10];
    int f24;
    int link_color;
    int f2C;
    int f30;
    int cur_color;
    int f38;
    unsigned char pad3C[0x1C];
    unsigned short left;
    unsigned short right;
    unsigned short f5C;
    unsigned short bottom;
    unsigned char after_bottom_padding[0x18];
    int f78;
    unsigned char pad7C[0x34];
    int fB0;
} PageLayout;

typedef struct {
    unsigned short left, right, f4, bottom;
} PageBounds;

extern PageLayout g_gtmenu_page_layout;
extern PageBounds g_gtmenu_page_default_bounds;

void reset_page_layout(void)
{
    g_gtmenu_page_layout.left = g_gtmenu_page_default_bounds.left;
    g_gtmenu_page_layout.right = g_gtmenu_page_default_bounds.right;
    g_gtmenu_page_layout.f5C = g_gtmenu_page_default_bounds.f4;
    g_gtmenu_page_layout.bottom = g_gtmenu_page_default_bounds.bottom;
    g_gtmenu_page_layout.f38 = 0x00808080;
    g_gtmenu_page_layout.f24 = 0x80;
    g_gtmenu_page_layout.f30 = 0;
    g_gtmenu_page_layout.link_color = 0x00800000;
    g_gtmenu_page_layout.f2C = 0x00800080;
    g_gtmenu_page_layout.cur_color = 0;
    g_gtmenu_page_layout.flags = 0;
    g_gtmenu_page_layout.fB0 = 0;
    g_gtmenu_page_layout.f78 = 0;
}
