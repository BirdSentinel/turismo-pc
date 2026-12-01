int part_format_name();
void menu_font_select();
void menu_font_set_color();
int menu_font_draw_text();
int get_front_ot();
#if defined(VERSION_US) || defined(VERSION_EU)
int crt_strcpy();
#else
void crt_sprintf_gtos_alias();
#endif

struct FittedPartQuery {
    int f0;
    char before_kind_padding[5];
    char kind;
    short idx;
    char padc[12];
};

#ifdef VERSION_EU
#define PART_LIST_Y 116
#else
#define PART_LIST_Y 100
#endif

void car_spec_draw_fitted_parts(unsigned short *car)
{
    int ot = get_front_ot();
    int x;
    short y;
    char buf[64];
    struct FittedPartQuery q;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    char s_brake[] = "\203u\203\214\201[\203L";
    char s_na[] = "NA\203`\203\205\201[\203\223";
    char s_clutch[] = "\203N\203\211\203b\203`";
    char s_mission[] = "\203~\203b\203V\203\207\203\223";
    char s_flywheel[] = "\203t\203\211\203C\203z\203C\201[\203\213";
    char s_turbine[] = "\203^\201[\203r\203\223\203L\203b\203g";
    char s_susp[] = "\203T\203X\203y\203\223\203V\203\207\203\223\203L\203b\203g";
    char s_stab[] = "\203X\203^\203r\203\211\203C\203U\201[";
    char s_front[] = "\203t\203\215\203\223\203g";
    char s_rear[] = "\203\212\203A";
    char s_tire[] = "\203^\203C\203\204";
#endif

    menu_font_set_color(0x7f7f7f);
    menu_font_select(0);
    x = 100;
    y = PART_LIST_Y;
    if (car[0x1a / 2] != 0) {
        q.kind = 0x1a;
        q.idx = car[0x1a / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x06 / 2] != 0) {
        q.kind = 0x10;
        q.idx = car[0x06 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_brake);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x08 / 2] != 0) {
        q.kind = 0x11;
        q.idx = car[0x08 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x0e / 2] != 0) {
        q.kind = 0x14;
        q.idx = car[0x0e / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x1e / 2] != 0) {
        q.kind = 0x1c;
        q.idx = car[0x1e / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x04 / 2] != 0) {
        q.kind = 0x0f;
        q.idx = car[0x04 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x1c / 2] != 0) {
        q.kind = 0x1b;
        q.idx = car[0x1c / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_na);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x10 / 2] != 0) {
        q.kind = 0x15;
        q.idx = car[0x10 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x14 / 2] != 0) {
        q.kind = 0x17;
        q.idx = car[0x14 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_mission);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x0a / 2] != 0) {
        q.kind = 0x12;
        q.idx = car[0x0a / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_clutch);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x12 / 2] != 0) {
        q.kind = 0x16;
        q.idx = car[0x12 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_flywheel);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x20 / 2] != 0) {
        q.kind = 0x1d;
        q.idx = car[0x20 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x16 / 2] != 0) {
        q.kind = 0x18;
        q.idx = car[0x16 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x2c / 2] != 0) {
        q.kind = 0x23;
        q.idx = car[0x2c / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", s_turbine, part_format_name(&q, 1));
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x28 / 2] != 0) {
        q.kind = 0x21;
        q.idx = car[0x28 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_susp);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (y > 320) {
        x = 328;
        y = PART_LIST_Y;
    }
    if (car[0x24 / 2] != 0) {
        q.kind = 0x1f;
        q.idx = car[0x24 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s%s%s", s_front, s_stab, ": ", part_format_name(&q, 1));
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x26 / 2] != 0) {
        q.kind = 0x20;
        q.idx = car[0x26 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s%s%s", s_rear, s_stab, ": ", part_format_name(&q, 1));
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (y > 320) {
        x = 328;
        y = PART_LIST_Y;
    }
    if (car[0x2a / 2] != 0) {
        q.kind = 0x22;
        q.idx = car[0x2a / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s%s", s_tire, ": ", part_format_name(&q, 1));
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x18 / 2] != 0) {
        q.kind = 0x19;
        q.idx = car[0x18 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
    }
}
