/* Car-spec page: the car's name, the page box, then the page's spec text. */
#include "car_db.h"

typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) CarNameRect;

#ifdef VERSION_EU
#define NAME_Y_OFFSET 16
#else
#define NAME_Y_OFFSET 0
#endif

extern int car_spec_mode;
extern char car_spec_page;
extern int car_spec_car;

int get_front_ot(void);
void menu_font_draw_text(int, int, int, char *);
struct PulseState;
int darken_box(int, int, int);
void pulse_box(int, int, struct PulseState *);
void car_spec_draw_fitted_parts(unsigned short *);
void car_spec_draw_specs(unsigned short *, struct CarDbEntry *);
int crt_strcpy(char *, const char *);
int crt_strcat(char *, const char *);

void car_spec_draw(void)
{
    int ot;
    unsigned short *car;
    struct CarDb *db;
    struct CarDbEntry *entry;
    char name[256];
    CarNameRect rect;
    int ofs;

    ot = get_front_ot();
    car = (unsigned short *)car_spec_car;
    db = car_db_get_table(13);
    ofs = (*car & 0xfff) * (int)sizeof(*entry);
    /* kept: the plain form compiles differently; cause not established */
    __asm__("" : "=r"(ofs) : "0"(ofs));
    __asm__("" : "=r"(ofs) : "0"(ofs));
    entry = (struct CarDbEntry *)((char *)db + ofs + 24) - 1;
    /* kept: the plain form compiles differently; cause not established */
    __asm__("" : "=r"(entry) : "0"(entry));
    crt_strcpy(name, car_name_string(db, entry->model_name));
    crt_strcat(name, " ");
    crt_strcat(name, car_name_string(db, entry->suffix_name));
    menu_font_draw_text(ot, 32, 32 + NAME_Y_OFFSET, name);

    {
        CarNameRect bounds;
        bounds.x0 = 546;
        bounds.y0 = 58 + NAME_Y_OFFSET;
        bounds.x1 = 615;
        bounds.y1 = 93 + NAME_Y_OFFSET;
        rect = bounds;
    }
    if (*(char *)&car_spec_mode == 2) {
        pulse_box(ot, (int)&rect, 0);
    } else {
        darken_box(ot, (int)&rect, 255);
    }
    /* kept: the plain form compiles differently; cause not established */
    if (((char *)&car_spec_mode)[1] == 0) {
        car_spec_draw_specs(car, entry);
    } else if (car_spec_page == 1) {
        car_spec_draw_fitted_parts(car);
    }
}
