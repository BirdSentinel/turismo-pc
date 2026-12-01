#include <stdio.h>

struct Garage {
    char before_count_padding[14];
    short count;
    int ids[100];
    struct { unsigned short flags; char d[94]; } records[100];
};

extern struct Garage g_gtmain_garage_header;
extern char g_gtmain_car_param_db_buf[];
int find_car_index_by_code(int);
int car_paint_count(int);
int random_next(int *);
struct CarInfDbHeader *load_carinf_db(int);
void reset_loaded_course(void);
int db_find_car_entry(int, int, int);
void *crt_memcpy(void *, const void *, unsigned int);
typedef struct { char d[108]; } Rec;
typedef struct { char d[412]; int id; char e[32]; } Car;
#if defined(VERSION_US) || defined(VERSION_EU)
int timer_seed_west(void);
#endif

int garage_add_car(char *name)
{
    struct Garage *g;
    char *tbl;
    int seed;
    int n;
    int count;
    int idx;
    unsigned short *src;
    Rec *r;
    Car *cars;

#if defined(VERSION_US) || defined(VERSION_EU)
    seed = timer_seed_west();
#else
    seed = *(volatile unsigned short *)0x1f801120;
#endif
    n = car_paint_count(find_car_index_by_code((int)name));
    n = (unsigned int)random_next(&seed) % n;
    g = &g_gtmain_garage_header;
    count = g->count;
    if (count >= 100) {
        return 0;
    }
    tbl = g_gtmain_car_param_db_buf;
    load_carinf_db((int)tbl);
    reset_loaded_course();
    idx = db_find_car_entry((int)name, (int)tbl, 0);
    if (idx < 0) {
        printf("Garage add: %s not found\n", name);
        idx = 0;
    }
    r = (Rec *)(tbl + *(int *)(tbl + 16) + 24);
    src = (unsigned short *)&r[idx];
    crt_memcpy(&g->records[count], src, 96);
    g->records[count].flags |= n << 12;
    cars = (Car *)(tbl + *(int *)(tbl + 172)) - 1;
    g->ids[count] = cars[*src & 0xfff].id;
    g->count++;
    return 1;
}
