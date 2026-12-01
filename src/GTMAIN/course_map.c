extern char g_gtmain_car_slots[];
extern short g_gtmain_active_car_count;
extern int g_gtmain_hud_minimap_hide_flag;
void *draw_rect_poly();
void *add_tpage_prim();
void *add_sprite_prim();

/* The 0xd34-byte car record as the course map reads it: x and z are the
   high halves of the world position words at 0x8b4 and 0x8bc. */
typedef struct {
    char lead_padding[12];
    unsigned int flags;
    char before_x_padding[2214];
    short x;
    char between_x_and_z_padding[6];
    short z;
    char tail_padding[1140];
} MapCar;

typedef struct {
    short x0, y0, x1, y1;
} MapRect;

typedef struct {
    MapRect outline;
    MapRect fill;
} MapMarker;

void draw_course_map(int ot, int x, int y)
{
    MapMarker markers[6];
    int i, active;

    if (*(unsigned char *)&g_gtmain_hud_minimap_hide_flag == 0) {
        x -= 16;
        i = 0;
        active = 0;
        if (i < g_gtmain_active_car_count) {
            MapCar *cars = (MapCar *)g_gtmain_car_slots;
            MapMarker *map = markers;
            do {
                MapCar *car = (MapCar *)(i * sizeof(*cars) + (unsigned int)cars);
                MapMarker *marker = &map[i];
                if (car->flags & 1) {
                    int dx, dy, sx, sy;
                    active++;
                    dx = (car->x * 163 >> 12) + 48;
                    sx = x + dx;
                    dy = (car->z * 163 >> 12) - 48;
                    sy = y - dy;
                    marker->outline.x0 = sx - 2;
                    marker->outline.y0 = sy - 2;
                    marker->outline.x1 = sx + 1;
                    marker->outline.y1 = sy + 1;
                    marker->fill.x0 = sx - 1;
                    marker->fill.y0 = sy - 1;
                    marker->fill.x1 = sx;
                    marker->fill.y1 = sy;
                }
            } while (++i < g_gtmain_active_car_count);
        }
        draw_rect_poly(ot, &markers[0].fill, 0xff);
        draw_rect_poly(ot, &markers[0].outline, 0);
        for (i = 1; i < active; i++) {
            draw_rect_poly(ot, &markers[i].fill, 0xff00);
        }
        for (i = 1; i < active; i++) {
            draw_rect_poly(ot, &markers[i].outline, 0);
        }
        add_sprite_prim(ot, (x & 0xffff) | ((y + 16) << 16), 0x181a1080, 0x500060, 0x808080);
        add_tpage_prim(ot, 0x206);
    }
}
