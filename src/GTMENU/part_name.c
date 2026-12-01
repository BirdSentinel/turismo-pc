#if defined(VERSION_US) || defined(VERSION_EU)
static const char s_part_name_fallback[8] = "????";
extern char *k_gtmenu_part_clutch_names[];
extern char *k_gtmenu_part_flywheel_names[];
extern char *k_gtmenu_part_gearkit_names[];
extern char *k_gtmenu_part_intercooler_names[];
extern char *k_gtmenu_part_weight_red_names[];
extern char *k_gtmenu_part_muffler_names[];
extern char *k_gtmenu_part_na_tune_names[];
extern char *k_gtmenu_part_propshaft_names[];
extern char *k_gtmenu_part_racemod_names[];
extern char *k_gtmenu_part_stabilizer_names[];
extern char *k_gtmenu_part_suspension_names[];
extern char *k_gtmenu_part_turbine_names[];
extern char *k_gtmenu_part_tire_names[];
extern char g_gtmenu_west_part_full_buf[];
asm("\t.bss\n\t.globl\tg_gtmenu_west_part_short_buf\ng_gtmenu_west_part_short_buf:\n\t.space\t128\n\t.rdata\n");
extern char g_gtmenu_west_part_short_buf[];
extern char g_gtmenu_us_loc_str_buf[];
extern char g_gtmenu_loc_part_brake_ctrl[];
extern char g_gtmenu_loc_part_displacement_up[];
extern char g_gtmenu_loc_part_port_polish[];
extern char g_gtmenu_loc_part_brakes[];
extern char g_gtmenu_loc_part_na_tune[];
extern char g_gtmenu_loc_part_clutch[];
extern char g_gtmenu_loc_part_turbo[];
extern char g_gtmenu_loc_part_suspension[];
extern char g_gtmenu_loc_part_tires[];
extern char g_gtmenu_loc_part_driveshaft[];
extern char g_gtmenu_loc_part_muffler[];
extern char g_gtmenu_loc_part_intercooler[];
extern char g_gtmenu_loc_part_computer[];
extern char g_gtmenu_loc_part_front_stab[];
extern char g_gtmenu_loc_part_rear_stab[];
extern char g_gtmenu_loc_part_transmission[];
void *garage_get_car();
int garage_get_current_car();
int car_db_get_table();
unsigned char *string_table_nth();
void crt_sprintf_gtos_alias();
char *crt_strcpy(char *, const char *);

typedef struct {
    unsigned char lead_padding[9];
    unsigned char type;
    unsigned short id;
} PartFormatRequest;

typedef struct {
    unsigned char pad[0x188];
    int make_id;
    int model_id;
    unsigned char tail_padding[0x1a8 - 0x190];
} PartNameCarSpec;

#define PART_IDX(tbl, id_expr, stride, off, field_type) ({ \
    register int _off __asm__("$3") = (id_expr) * (stride); \
    register int _ptr __asm__("$2") = (int)(tbl) + _off; \
    *(field_type *)(_ptr + (off)); \
})

int part_format_name(PartFormatRequest *part, int short_only)
{
    unsigned char type;
    void *tbl;
    unsigned short *car;
    int car_db;
    PartNameCarSpec *car_tbl;
    int name1, name2;
    int str1_raw, str1, str2;

    type = part->type;
    tbl = car_db_get_table(type);
    car = (unsigned short *)garage_get_car(garage_get_current_car());
    car_db = (int)car_db_get_table(0xd);
    car_tbl = (PartNameCarSpec *)(car_db + 0x18);
    name1 = car_tbl[*car & 0xfff].make_id;
    str1_raw = (int)string_table_nth(*(int *)(((unsigned int)name1 >> 0x10 << 2) + *(int *)(car_db + 0x10) + 4), name1 & 0xffff);
    name2 = car_tbl[*car & 0xfff].model_id;
    {
        int p2 = *(int *)(((unsigned int)name2 >> 0x10 << 2) + *(int *)(car_db + 0x10) + 4);
        str1 = str1_raw + 1;
        str2 = (int)string_table_nth(p2, name2 & 0xffff) + 1;
    }

    switch (type) {
    case 0x1e:
        crt_strcpy(g_gtmenu_west_part_short_buf, k_gtmenu_part_racemod_names[*(unsigned char *)((char *)tbl + (part->id << 5) + 0x34)]);
        break;
    case 0x10:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_brakes, g_gtmenu_loc_part_brakes + 1475);
        break;
    case 0x11:
        crt_strcpy(g_gtmenu_west_part_short_buf, g_gtmenu_loc_part_brake_ctrl);
        break;
    case 0x21:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_suspension, k_gtmenu_part_suspension_names[PART_IDX(tbl, part->id, 72, 0x51, unsigned char)]);
        break;
    case 0x1f:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_front_stab, k_gtmenu_part_stabilizer_names[PART_IDX(tbl, part->id, 20, 0x1f, unsigned char)]);
        break;
    case 0x20:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_rear_stab, k_gtmenu_part_stabilizer_names[PART_IDX(tbl, part->id, 20, 0x1f, unsigned char)]);
        break;
    case 0x17:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_transmission, k_gtmenu_part_gearkit_names[PART_IDX(tbl, part->id, 68, 0x4c, unsigned short)]);
        break;
    case 0x16:
        crt_strcpy(g_gtmenu_west_part_short_buf, k_gtmenu_part_flywheel_names[PART_IDX(tbl, part->id, 20, 0x1f, unsigned char)]);
        break;
    case 0x12:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_clutch, k_gtmenu_part_clutch_names[PART_IDX(tbl, part->id, 24, 0x21, unsigned char)]);
        break;
    case 0x1d:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_driveshaft, k_gtmenu_part_propshaft_names[PART_IDX(tbl, part->id, 20, 0x1f, unsigned char)]);
        break;
    case 0x1a:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_muffler, k_gtmenu_part_muffler_names[PART_IDX(tbl, part->id, 36, 0x2e, unsigned char)]);
        break;
    case 0x14:
        crt_strcpy(g_gtmenu_west_part_short_buf, g_gtmenu_loc_part_computer);
        break;
    case 0x1c:
        crt_strcpy(g_gtmenu_west_part_short_buf, g_gtmenu_loc_part_port_polish);
        break;
    case 0x18:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_intercooler, k_gtmenu_part_intercooler_names[*(unsigned char *)((char *)tbl + (part->id << 5) + 0x2b)]);
        break;
    case 0xf:
        crt_strcpy(g_gtmenu_west_part_short_buf, g_gtmenu_us_loc_str_buf);
        break;
    case 0x1b:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_na_tune, k_gtmenu_part_na_tune_names[PART_IDX(tbl, part->id, 36, 0x38, unsigned char)]);
        break;
    case 0x23:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_turbo, k_gtmenu_part_turbine_names[PART_IDX(tbl, part->id, 56, 0x36, unsigned char)]);
        break;
    case 0x19:
        crt_strcpy(g_gtmenu_west_part_short_buf, k_gtmenu_part_weight_red_names[PART_IDX(tbl, part->id, 20, 0x28, unsigned char)]);
        break;
    case 0x15:
        crt_strcpy(g_gtmenu_west_part_short_buf, g_gtmenu_loc_part_displacement_up);
        break;
    case 0x22:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_tires, k_gtmenu_part_tire_names[PART_IDX(tbl, part->id, 20, 0x1f, unsigned char)]);
        break;
    default:
        crt_strcpy(g_gtmenu_west_part_short_buf, s_part_name_fallback);
        break;
    }
    if (short_only != 0) {
        crt_strcpy(g_gtmenu_west_part_full_buf, g_gtmenu_west_part_short_buf);
    } else {
        crt_sprintf_gtos_alias(g_gtmenu_west_part_full_buf, "%s / %s %s", g_gtmenu_west_part_short_buf, str1, str2);
    }
    return (int)g_gtmenu_west_part_full_buf;
}
#else
extern char g_gtmenu_jp_part_label_buf[];
int car_db_get_base();
int part_row_get_name_ref();
unsigned char *string_table_nth();

typedef struct {
    unsigned char lead_padding[9];
    unsigned char type;
    unsigned short id;
} PartFormatRequest;

int part_format_name(PartFormatRequest *part, int short_only)
{
    char s_f[] = "\x97" "p\x83" "G\x83\x93\x83" "W\x83\x93\x83" "p\x83\x89\x83\x93\x83" "X\x82\xc7\x82\xe8";
    char s_11[] = "\x97" "p\x83" "u\x83\x8c\x81" "[\x83" "L\x83" "R\x83\x93\x83" "g\x83\x8d\x81" "[\x83\x89\x81" "[";
    char s_15[] = "\x97" "p\x83" "{\x83" "A\x83" "A\x83" "b\x83" "v\x83" "L\x83" "b\x83" "g";
    char s_1c[] = "\x97" "p\x83" "|\x81" "[\x83" "g\x83" "|\x83\x8a\x83" "b\x83" "V\x83\x85";
    int v1;
    int v2;
    int v3;
    int *v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;

    v1 = part->type;
    v2 = car_db_get_table(v1);
    v3 = car_db_get_base();
    v4 = (int *)part_row_get_name_ref(v1, part->id + 1, v3);
    v5 = v4[0];
    v6 = (int)string_table_nth(*(int *)(((unsigned int)v5 >> 0x10 << 2) + *(int *)(v2 + 0x10) + 4), v5 & 0xffff);
    v7 = v4[1];
    v8 = *(int *)(((unsigned int)v7 >> 0x10 << 2) + *(int *)(v2 + 0x10) + 4);
    v9 = v6 + 1;
    v10 = (int)string_table_nth(v8, v7 & 0xffff) + 1;
    switch (v1) {
    case 0x11:
        v11 = (int)s_11;
        break;
    case 0x15:
        v11 = (int)s_15;
        break;
    case 0x1c:
        v11 = (int)s_1c;
        break;
    case 0xf:
        v11 = (int)s_f;
        break;
    default:
        v12 = v4[2];
        v11 = (int)string_table_nth(*(int *)(((unsigned int)v12 >> 0x10 << 2) + *(int *)(v2 + 0x10) + 4), v12 & 0xffff) + 1;
        break;
    }
    if (short_only != 0) {
        if (*(unsigned char *)v11 == 0x97 && *(unsigned char *)(v11 + 1) == 0x70) {
            v11 += 2;
        }
        crt_sprintf_gtos_alias((int)g_gtmenu_jp_part_label_buf, (int)"%s", v11);
    } else {
        crt_sprintf_gtos_alias((int)g_gtmenu_jp_part_label_buf, (int)"%s %s%s", v9, v10, v11);
    }
    return (int)g_gtmenu_jp_part_label_buf;
}
#endif
