/* Car-spec page, specs view: a ruled table of the car's dimensions, mass, output, torque,
   suspension, tyres and engine, with the row labels on the left. */
#include "car_db.h"
#include "menu_box.h"

/* The tuned car's spec record (build_tuned_car_spec, 0x182 bytes): lengths in mm, mass in kg.
   A tyre is shown as width/aspect rim, width = tire_width * 10 + 5 mm and aspect =
   tire_aspect * 5; [0] is the front, [1] the rear. */
typedef struct {
    unsigned char before_width_padding[12];
    short width;
    short height;
    short wheelbase;
    unsigned char before_tread_padding[2];
    short tread_front;
    short tread_rear;
    unsigned char before_mass_padding[66];
    short mass;
    unsigned char pad5C[10];
    unsigned char tire_rim[2];
    unsigned char tire_width[2];
    unsigned char tire_aspect[2];
    unsigned char pad6C[278];
} TunedCarSpec;

extern char car_spec_mode;
extern int g_gtmenu_car_spec_record;
extern int car_spec_power; /* unsigned short[4]: power, its rpm, torque, its rpm */

void menu_font_select(int);
void menu_font_set_color(int);
int menu_font_draw_text();
int get_front_ot(void);
int rotor_count(char *);
void *draw_rect_outline(void *, const void *, unsigned int);
void crt_sprintf_gtos_alias();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char *k_gtmenu_aspiration_names[];
extern char *k_gtmenu_engine_layout_names[];
extern char *k_gtmenu_valvetrain_names[];
extern char *k_gtmenu_suspension_names[];
extern char *k_gtmenu_unit_kg_ptr;
extern char *k_gtmenu_unit_lb_ptr;
extern char *k_gtmenu_unit_cc_ptr;
extern char *k_gtmenu_unit_cuin_ptr;
extern char *k_gtmenu_unit_kgm_ptr;
extern char *k_gtmenu_unit_lbft_ptr;
extern char *k_gtmenu_unit_mm_ptr;
extern char *k_gtmenu_unit_in_ptr;
extern int g_gtmenu_lang_unit_mode;
extern char g_gtmenu_loc_spec_labels[];
int convert_ps_to_hp(int);
int convert_torque_units(int);
int convert_weight_units(int);
int convert_length_units(int);
int convert_displacement_units(int);
#endif

#ifdef VERSION_EU
#define SPEC_Y_OFFSET 16
#else
#define SPEC_Y_OFFSET 0
#endif

#define MENU_BOX(l, t, r, b) ({ struct MenuBox _box; _box.left = (l); _box.top = (t); _box.right = (r); _box.bottom = (b); _box; })

void car_spec_draw_specs(unsigned short *car_record, struct CarDbEntry *car)
{
    int ot;
    TunedCarSpec *spec;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    struct CarDb *db;
#endif
    int rotors;
#if defined(VERSION_US) || defined(VERSION_EU)
    int y_offset;
    const char *u_hp;
    const char *u_wt;
    const char *u_disp;
    const char *u_trq;
    const char *u_len;
#endif
    char buf[256];
    struct MenuBox rect;
    int i;
    short x;
    short y;

    ot = get_front_ot();
    spec = (TunedCarSpec *)g_gtmenu_car_spec_record;
#if defined(VERSION_US) || defined(VERSION_EU)
    car_db_get_table(13);
#else
    db = car_db_get_table(13);
#endif
    rotors = rotor_count(car->code);

#if defined(VERSION_US) || defined(VERSION_EU)
    y_offset = SPEC_Y_OFFSET;
    {
        int imperial = (*(unsigned char *)&g_gtmenu_lang_unit_mode == 0);
        if (imperial) {
            u_hp = g_gtmenu_loc_spec_labels + 0x79C;
            u_wt = k_gtmenu_unit_lb_ptr;
            u_len = k_gtmenu_unit_in_ptr;
            u_trq = k_gtmenu_unit_lbft_ptr;
            u_disp = k_gtmenu_unit_cuin_ptr;
        } else {
            u_hp = g_gtmenu_loc_spec_labels + 0x79C;
            u_wt = k_gtmenu_unit_kg_ptr;
            u_len = k_gtmenu_unit_mm_ptr;
            u_trq = k_gtmenu_unit_kgm_ptr;
            u_disp = k_gtmenu_unit_cc_ptr;
        }
    }

    rect = MENU_BOX(96, 58 + y_offset, 495, 379 + y_offset);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    rect = MENU_BOX(95, 57 + y_offset, 496, 380 + y_offset);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    rect = MENU_BOX(265, 57 + y_offset, 266, 380 + y_offset);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    y = 58 + y_offset;
    x = 96;
    for (i = 1; i < 16; i++) {
        rect = MENU_BOX(x, y + i * 20, x + 399, y + i * 20 + 1);
        draw_rect_outline((void *)ot, &rect, 0x8080);
    }

    menu_font_set_color(0x7f7f7f);
    menu_font_select(0);

    x = 100;
    y = 60;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x0A); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x14); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x1C); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x2B); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x3C); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x48); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x54); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x5E); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x6C); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x7D); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x8E); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x9C); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0xAA); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0xB7); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0xC5);

    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(car->length), u_len);
    x = 270;
    y = 60 + SPEC_Y_OFFSET;
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(spec->width), u_len);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(spec->height), u_len);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(spec->tread_front), u_len);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(spec->tread_rear), u_len);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(spec->wheelbase), u_len);
    menu_font_draw_text(ot, x, y, buf);

    if (car_spec_mode == 2) {
        y += 20;
        crt_sprintf_gtos_alias(buf, "%d%s", convert_weight_units(spec->mass), u_wt);
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
        crt_sprintf_gtos_alias(buf, "%d%s/%drpm", convert_ps_to_hp(((unsigned short *)car_spec_power)[0]), u_hp, ((unsigned short *)car_spec_power)[1]);
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
        crt_sprintf_gtos_alias(buf, "%3.1t%s/%drpm", convert_torque_units(((unsigned short *)car_spec_power)[2]), u_trq, ((unsigned short *)car_spec_power)[3]);
        menu_font_draw_text(ot, x, y, buf);
    } else {
        y += 20;
        crt_sprintf_gtos_alias(buf, "%d%s", convert_weight_units(car->mass), u_wt);
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
        crt_sprintf_gtos_alias(buf, "%d%s/%drpm", convert_ps_to_hp(car->power), u_hp, car->power_rpm);
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
        crt_sprintf_gtos_alias(buf, "%3.1t%s/%drpm", convert_torque_units((unsigned short)(car->torque / 10U)), u_trq, car->torque_rpm);
        menu_font_draw_text(ot, x, y, buf);
    }

    y += 20;
    crt_sprintf_gtos_alias(buf, "%s", k_gtmenu_suspension_names[car->suspension[0]]);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%s", k_gtmenu_suspension_names[car->suspension[1]]);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d/%d %d", spec->tire_width[0] * 10 + 5, spec->tire_aspect[0] * 5, spec->tire_rim[0]);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d/%d %d", spec->tire_width[1] * 10 + 5, spec->tire_aspect[1] * 5, spec->tire_rim[1]);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    if (rotors != 0) {
        crt_sprintf_gtos_alias(buf, "%d%s%c%d", convert_displacement_units(654), u_disp, 'x', rotors);
    } else {
        crt_sprintf_gtos_alias(buf, "%d%s", convert_displacement_units(car->displacement), u_disp);
    }
    menu_font_draw_text(ot, x, y, buf);

    crt_sprintf_gtos_alias(buf, "%s %s", k_gtmenu_valvetrain_names[car->valvetrain], k_gtmenu_engine_layout_names[car->engine_layout]);
    y += 20;
    menu_font_draw_text(ot, x, y, buf);

    crt_sprintf_gtos_alias(buf, "%s", k_gtmenu_aspiration_names[car->aspiration]);
    y += 20;
    menu_font_draw_text(ot, x, y, buf);
#else
    rect = MENU_BOX(96, 58, 495, 379);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    rect = MENU_BOX(95, 57, 496, 380);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    rect = MENU_BOX(265, 57, 266, 380);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    y = 58;
    x = 96;
    for (i = 1; i < 16; i++) {
        rect = MENU_BOX(x, y + i * 20, x + 399, y + i * 20 + 1);
        draw_rect_outline((void *)ot, &rect, 0x8080);
    }

    menu_font_set_color(0x7f7f7f);
    menu_font_select(0);

    x = 100;
    y = 60;
    menu_font_draw_text(ot, x, y, "LENGTH"); y += 20;
    menu_font_draw_text(ot, x, y, "WIDTH"); y += 20;
    menu_font_draw_text(ot, x, y, "HEIGHT"); y += 20;
    menu_font_draw_text(ot, x, y, "TRED.F"); y += 20;
    menu_font_draw_text(ot, x, y, "TRED.R"); y += 20;
    menu_font_draw_text(ot, x, y, "WHEELBASE"); y += 20;
    menu_font_draw_text(ot, x, y, "MASS"); y += 20;
    menu_font_draw_text(ot, x, y, "OUTPUT"); y += 20;
    menu_font_draw_text(ot, x, y, "TORQUE"); y += 20;
    menu_font_draw_text(ot, x, y, "SUS.STR.F"); y += 20;
    menu_font_draw_text(ot, x, y, "SUS.STR.R"); y += 20;
    menu_font_draw_text(ot, x, y, "TIRE.F"); y += 20;
    menu_font_draw_text(ot, x, y, "TIRE.R"); y += 20;
    menu_font_draw_text(ot, x, y, "DISPLACEMENT"); y += 20;
    menu_font_draw_text(ot, x, y, "ENGINE TYPE"); y += 20;
    menu_font_draw_text(ot, x, y, "ASPIRATION");

    crt_sprintf_gtos_alias(buf, "%dmm", car->length);
    x = 270;
    y = 60;
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dmm", spec->width);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dmm", spec->height);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dmm", spec->tread_front);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dmm", spec->tread_rear);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dmm", spec->wheelbase);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dkg", spec->mass);
    menu_font_draw_text(ot, x, y, buf);

    if (car_spec_mode == 2) {
        unsigned short *p = (unsigned short *)car_spec_power;
        y += 20;
        crt_sprintf_gtos_alias(buf, "%dps/%drpm", p[0], p[1]);
        menu_font_draw_text(ot, x, y, buf);
        p = (unsigned short *)car_spec_power;
        y += 20;
        crt_sprintf_gtos_alias(buf, "%3.1tkgm/%drpm", p[2], p[3]);
        menu_font_draw_text(ot, x, y, buf);
    } else {
        y += 20;
        crt_sprintf_gtos_alias(buf, "%dps/%drpm", car->power, car->power_rpm);
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
        crt_sprintf_gtos_alias(buf, "%3.1tkgm/%drpm", (unsigned short)(car->torque / 10U), car->torque_rpm);
        menu_font_draw_text(ot, x, y, buf);
    }

    y += 20;
    crt_sprintf_gtos_alias(buf, "%s", car_name_string(db, car->suspension_name[0]));
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%s", car_name_string(db, car->suspension_name[1]));
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d/%d %d", spec->tire_width[0] * 10 + 5, spec->tire_aspect[0] * 5, spec->tire_rim[0]);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d/%d %d", spec->tire_width[1] * 10 + 5, spec->tire_aspect[1] * 5, spec->tire_rim[1]);
    menu_font_draw_text(ot, x, y, buf);

    if (rotors != 0) {
        crt_sprintf_gtos_alias(buf, "%dcc%c%c%d", 654, 0x81, 0x7f, rotors);
    } else {
        crt_sprintf_gtos_alias(buf, "%dcc", car->displacement);
    }
    y += 20;
    menu_font_draw_text(ot, x, y, buf);

    {
        const char *valvetrain = car_name_string(db, car->valvetrain_name);
        const char *layout = car_name_string(db, car->engine_layout_name);
        crt_sprintf_gtos_alias(buf, "%s %s", valvetrain, layout);
    }
    y += 20;
    menu_font_draw_text(ot, x, y, buf);

    crt_sprintf_gtos_alias(buf, "%s", car_name_string(db, car->aspiration_name));
    y += 20;
    menu_font_draw_text(ot, x, y, buf);
#endif
}
