typedef struct {
    char before_speed_padding[76];
    short speed;
    short rpm;
    char before_max_rpm_padding[2268];
    short max_rpm_round;
} DisplayInput;

typedef struct {
    unsigned int rgb;
    short xy[2];
} NeedleVertex;

typedef struct {
    unsigned int tag;
    NeedleVertex vertices[4];
} NeedleQuad;

extern unsigned int *g_gtmain_prim_alloc_ptr;
#if defined(VERSION_US)
extern unsigned char g_gtmain_us_speed_unit_flag;
#define speedUnit g_gtmain_us_speed_unit_flag
#elif defined(VERSION_EU)
extern unsigned char g_gtmain_eu_speed_unit_flag;
#define speedUnit g_gtmain_eu_speed_unit_flag
#endif

int rotate_meter_point(short *, int, int, int);
struct GraphState;
void draw_tachometer_dial(unsigned int *, int, int, struct GraphState *);
void draw_gear(int, int, int, int, unsigned char *);
void font_printf(int, int, int, char *, ...);
void font_set_face(int);
void font_set_tint(int);
int font_print_string(int, int, int, int);

void draw_meter(int ctx, int x, int y, char *car)
{
    unsigned int *ot = (unsigned int *)ctx;
    DisplayInput *input = (DisplayInput *)car;
    NeedleQuad *quad;
    short angle;
    int speed;
    unsigned int link;
    short box[4];
    int top;

    angle = input->rpm * 2298 / input->max_rpm_round + 1399;
    quad = (NeedleQuad *)g_gtmain_prim_alloc_ptr;
    quad->tag = 0x08000000;
    quad->vertices[0].rgb = 0x388080ff;
    quad->vertices[0].xy[0] = 601;
    quad->vertices[0].xy[1] = 9;
    quad->vertices[1].rgb = 0x80;
    quad->vertices[1].xy[0] = 601;
    quad->vertices[1].xy[1] = -9;
    quad->vertices[2].rgb = 0x8080ff;
    quad->vertices[2].xy[0] = -156;
    quad->vertices[2].xy[1] = 24;
    quad->vertices[3].rgb = 0x80;
    quad->vertices[3].xy[0] = -156;
    quad->vertices[3].xy[1] = -24;
    rotate_meter_point(quad->vertices[0].xy, angle, x, y);
    rotate_meter_point(quad->vertices[1].xy, angle, x, y);
    rotate_meter_point(quad->vertices[2].xy, angle, x, y);
    rotate_meter_point(quad->vertices[3].xy, angle, x, y);
    {
        unsigned int *q = (unsigned int *)quad;
        unsigned int addr = (unsigned int)q << 8;
        __asm__ ("lwl %0, 2(%1)" : "=r"(link) : "r"(ot), "m"(*ot));
        __asm__ ("swl %1, 2(%2)" : "=m"(*ot) : "r"(addr), "r"(ot));
        __asm__ ("swl %1, 2(%2)" : "=m"(*q) : "r"(link), "r"(q));
    }
    quad++;
    g_gtmain_prim_alloc_ptr = (unsigned int *)quad;
    draw_tachometer_dial(ot, x, y, (struct GraphState *)car);
    speed = input->speed;
    if (speed < 0)
        speed = -speed;
    font_set_tint(0x4080);
    font_set_face(2);
    font_printf(ctx, x + 26, y + 48, "%3d", speed);
    font_set_face(1);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ctx, x + 42, y + 66, (int)(!speedUnit ? "km/h" : "mph"));
#else
    font_print_string(ctx, x + 42, y + 66, (int)"km/h");
#endif
    top = y + 28;
    box[0] = x + 47;
    box[2] = x + 63;
    box[1] = top;
    box[3] = y + 44;
    draw_gear(ctx, x + 50, top, (int)box, (unsigned char *)car);
}
