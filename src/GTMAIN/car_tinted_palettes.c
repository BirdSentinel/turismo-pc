struct ImageRect {
    short x, y, w, h;
};

struct ImageEntry {
    unsigned short location;
    unsigned char reserved[6];
    unsigned char data[68];
};

extern short g_gtmain_race_display_img_ready;
extern struct ImageEntry g_gtmain_car_image_entries[];
extern short g_gtmain_active_car_count;
void tint_car_palette();
int course_info_by_index(int);
void DrawSync(int);
void LoadImage(struct ImageRect *, int *);
void StoreImage(struct ImageRect *, int *);

void build_car_tinted_palettes(int course_index)
{
    int src[128];
    int dst[128];
    struct ImageRect rect[2];
    int i;
    unsigned char *colors;
    unsigned int y;
    int x;
    unsigned int location;

    if (g_gtmain_race_display_img_ready == 0) {
        g_gtmain_race_display_img_ready = 1;
        i = 0;
        colors = (unsigned char *)course_info_by_index(course_index);
        if (g_gtmain_active_car_count > 0) {
            do {
                location = g_gtmain_car_image_entries[i].location;
                rect[0].w = 64;
                rect[0].h = 4;
                x = (location & 63) << 4;
                y = location >> 6;
                rect[0].x = x;
                rect[0].y = y;
                StoreImage(rect, src);
                DrawSync(0);
                tint_car_palette(dst, src, colors + 12, g_gtmain_car_image_entries[i].data);
                rect[0].y = y;
                LoadImage(rect, dst);
                DrawSync(0);
                tint_car_palette(dst, src, colors + 8, g_gtmain_car_image_entries[i].data);
                rect[0].y = y + 4;
                LoadImage(rect, dst);
                DrawSync(0);
                tint_car_palette(dst, src, colors + 4, g_gtmain_car_image_entries[i].data);
                rect[0].y = y + 8;
                LoadImage(rect, dst);
                DrawSync(0);
                i++;
            } while (i < g_gtmain_active_car_count);
        }
    }
}
