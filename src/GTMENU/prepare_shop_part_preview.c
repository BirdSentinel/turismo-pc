typedef struct {
    unsigned short packed_car_id;
    unsigned short after_id_reserved;
    unsigned short part_04;
    unsigned short part_06;
    unsigned short part_08;
    unsigned short part_0a;
    unsigned short unused_part_slot;
    unsigned short part_0e;
    unsigned short part_10;
    unsigned short part_12;
    unsigned short part_14;
    unsigned short part_16;
    unsigned short part_18;
    unsigned short part_1a;
    unsigned short part_1c;
    unsigned short part_1e;
    unsigned short part_20;
    unsigned short part_22;
    unsigned short part_24;
    unsigned short part_26;
    unsigned short part_28;
    unsigned short part_2a;
    unsigned short part_2c;
    unsigned short pad_2e[25];
} CarData;

typedef struct {
    unsigned char pad_00[14];
    unsigned short count;
    unsigned char pad_10[8];
} PartTableHeader;

typedef struct {
    unsigned char pad_00[8];
    unsigned char is_active;
    unsigned char part_type;
    short found_idx;
    void *entry;
    int pad_10[2];
} ShopPreview;

#if defined(VERSION_US) || defined(VERSION_EU)
#define PART_TAIL_VAR int tail[2]
#else
#define PART_TAIL_VAR int tail[3]
#endif

typedef struct { unsigned char pad[16]; unsigned short car_id; unsigned short after_car_id_padding; int price; int tail[2]; } Part0F;
typedef struct { unsigned char pad[4]; unsigned short car_id; unsigned short after_car_id_padding; int price; int tail[3]; } BrakePartRecord;
typedef struct { unsigned char pad[8]; unsigned char flag; unsigned char after_flag_padding; unsigned short car_id; int before_price_padding; int price; int tail[2]; } BrakeControllerPartRecord;
typedef struct { unsigned char pad[6]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding[3]; int price; PART_TAIL_VAR; } ClutchPartRecord;
typedef struct { unsigned char pad[16]; unsigned short car_id; unsigned char flag; unsigned char after_flag_padding; int price; PART_TAIL_VAR; } ComputerPartRecord;
typedef struct { unsigned char pad[16]; unsigned short car_id; unsigned short after_car_id_padding; int price; int tail[2]; } DisplacementPartRecord;
typedef struct { unsigned char pad[4]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding; int price; PART_TAIL_VAR; } FlywheelPartRecord;
typedef struct { unsigned char lead_padding; unsigned char stage; unsigned char pad[48]; unsigned short car_id; unsigned char after_car_id_padding[4]; int price; PART_TAIL_VAR; } TransmissionPartRecord;
typedef struct { unsigned char pad[16]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding; int price; PART_TAIL_VAR; } IntercoolerPartRecord;
typedef struct { unsigned char lead_padding; unsigned char stage; unsigned short car_id; int price; int tail[3]; } WeightReductionPartRecord;
typedef struct { unsigned char pad[16]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding[5]; int price; PART_TAIL_VAR; } Part1A;
typedef struct { unsigned char pad[16]; unsigned short car_id; unsigned char after_car_id_padding; unsigned char stage; int price; int tail[3]; } Part1B;
typedef struct { unsigned char pad[16]; unsigned short car_id; unsigned short after_car_id_padding; int price; int tail[2]; } Part1C;
typedef struct { unsigned char pad[4]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding; int price; PART_TAIL_VAR; } Part1D;
typedef struct { unsigned char pad[14]; unsigned short car_id; int price; int tail[3]; } Part1E;
typedef struct { unsigned char pad[4]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding; int price; PART_TAIL_VAR; } Part1F;
typedef struct { unsigned char pad[4]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding; int price; PART_TAIL_VAR; } RearStabilizerPartRecord;
typedef struct { unsigned char pad[54]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding[3]; int price; PART_TAIL_VAR; } SuspensionPartRecord;
typedef struct { unsigned char pad[4]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding; int price; PART_TAIL_VAR; } TirePartRecord;
typedef struct { unsigned char pad[26]; unsigned short car_id; unsigned char after_car_id_padding[15]; unsigned char stage; int price; PART_TAIL_VAR; } TurboPartRecord;

signed char g_gtmenu_part_already_owned = 0;
extern int g_gtmenu_part_unavailable;
extern int g_gtmenu_part_buy_blocked;
extern char g_gtmenu_part_preview_car_visible;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_us_loc_str_buf[];
extern char k_gtmenu_unknown_spec_str[];
asm(
    "\t.data\n"
    "\t.globl\tg_gtmenu_part_unavailable\ng_gtmenu_part_unavailable = g_gtmenu_part_already_owned + 1\n"
    "\t.globl\tg_gtmenu_part_buy_blocked\ng_gtmenu_part_buy_blocked = g_gtmenu_part_already_owned + 2\n"
    "\t.globl\tg_gtmenu_part_preview_car_visible\ng_gtmenu_part_preview_car_visible = g_gtmenu_part_already_owned + 3\n"
    "\t.space\t3\n"
    "\t.globl\tg_gtmenu_tune_preview_visible\ng_gtmenu_tune_preview_visible:\n"
    "\t.byte\t0, 0\n"
    "\t.globl\tg_gtmenu_tune_preview_rot_step\ng_gtmenu_tune_preview_rot_step:\n"
    "\t.half\t5\n"
    "\t.globl\tg_gtmenu_part_preview_livery_idx\ng_gtmenu_part_preview_livery_idx:\n"
#ifdef VERSION_US
    "\t.globl\tg_gtmenu_us_tune_car_ready\ng_gtmenu_us_tune_car_ready = g_gtmenu_part_preview_livery_idx\n"
#endif
    "\t.word\t0\n"
    "\t.globl\tk_gtmenu_aspiration_names\nk_gtmenu_aspiration_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x5c4, g_gtmenu_us_loc_str_buf + 0x5cc, g_gtmenu_us_loc_str_buf + 0x5d2\n"
    "\t.globl\tk_gtmenu_engine_layout_names\nk_gtmenu_engine_layout_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x5f5, g_gtmenu_us_loc_str_buf + 0x5f8, g_gtmenu_us_loc_str_buf + 0x5eb, g_gtmenu_us_loc_str_buf + 0x5ee\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x5f1, g_gtmenu_us_loc_str_buf + 0x5fb, g_gtmenu_us_loc_str_buf + 0x604, g_gtmenu_us_loc_str_buf + 0x60b\n"
    "\t.globl\tk_gtmenu_valvetrain_names\nk_gtmenu_valvetrain_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x612, g_gtmenu_us_loc_str_buf + 0x617, g_gtmenu_us_loc_str_buf + 0x61c, g_gtmenu_us_loc_str_buf + 0x620\n"
    "\t.globl\tk_gtmenu_suspension_names\nk_gtmenu_suspension_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x508, g_gtmenu_us_loc_str_buf + 0x51b, g_gtmenu_us_loc_str_buf + 0x532, g_gtmenu_us_loc_str_buf + 0x548\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x559, g_gtmenu_us_loc_str_buf + 0x571, g_gtmenu_us_loc_str_buf + 0x588, g_gtmenu_us_loc_str_buf + 0x59c\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x5b2, k_gtmenu_unknown_spec_str, g_gtmenu_us_loc_str_buf + 0x631\n"
    "\t.globl\tk_gtmenu_part_clutch_names\nk_gtmenu_part_clutch_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x6a4, g_gtmenu_us_loc_str_buf + 0x6ac, g_gtmenu_us_loc_str_buf + 0x6b4, g_gtmenu_us_loc_str_buf + 0x75d\n"
    "\t.globl\tk_gtmenu_part_flywheel_names\nk_gtmenu_part_flywheel_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x63e, g_gtmenu_us_loc_str_buf + 0x658, g_gtmenu_us_loc_str_buf + 0x67a\n"
    "\t.globl\tk_gtmenu_part_gearkit_names\nk_gtmenu_part_gearkit_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x85d, g_gtmenu_us_loc_str_buf + 0x869, g_gtmenu_us_loc_str_buf + 0x87b\n"
    "\t.globl\tk_gtmenu_part_intercooler_names\nk_gtmenu_part_intercooler_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x726, g_gtmenu_us_loc_str_buf + 0x73f\n"
    "\t.globl\tk_gtmenu_part_weight_red_names\nk_gtmenu_part_weight_red_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x7fd, g_gtmenu_us_loc_str_buf + 0x818, g_gtmenu_us_loc_str_buf + 0x833\n"
    "\t.globl\tk_gtmenu_part_muffler_names\nk_gtmenu_part_muffler_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x6ee, g_gtmenu_us_loc_str_buf + 0x6f8, g_gtmenu_us_loc_str_buf + 0x705\n"
    "\t.globl\tk_gtmenu_part_na_tune_names\nk_gtmenu_part_na_tune_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x7ba, g_gtmenu_us_loc_str_buf + 0x7c2, g_gtmenu_us_loc_str_buf + 0x7cb\n"
    "\t.globl\tk_gtmenu_part_propshaft_names\nk_gtmenu_part_propshaft_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x6ce\n"
    "\t.globl\tk_gtmenu_part_racemod_names\nk_gtmenu_part_racemod_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x88a\n"
    "\t.globl\tk_gtmenu_part_stabilizer_names\nk_gtmenu_part_stabilizer_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x797, g_gtmenu_us_loc_str_buf + 0x79f, g_gtmenu_us_loc_str_buf + 0x7a6\n"
    "\t.globl\tk_gtmenu_part_suspension_names\nk_gtmenu_part_suspension_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x6ee, g_gtmenu_us_loc_str_buf + 0x6f8, g_gtmenu_us_loc_str_buf + 0x631\n"
    "\t.globl\tk_gtmenu_part_turbine_names\nk_gtmenu_part_turbine_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x7d5, g_gtmenu_us_loc_str_buf + 0x7df, g_gtmenu_us_loc_str_buf + 0x7e9, g_gtmenu_us_loc_str_buf + 0x7f3\n"
    "\t.globl\tk_gtmenu_part_tire_names\nk_gtmenu_part_tire_names:\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x8b6, g_gtmenu_us_loc_str_buf + 0x8c8, g_gtmenu_us_loc_str_buf + 0x8da, g_gtmenu_us_loc_str_buf + 0x8ec\n"
    "\t.word\tg_gtmenu_us_loc_str_buf + 0x8fe, g_gtmenu_us_loc_str_buf + 0x90e, g_gtmenu_us_loc_str_buf + 0x91e, g_gtmenu_us_loc_str_buf + 0x92e\n"
    "\t.text\n");
#else
asm(
    "\t.data\n"
    "\t.globl\tg_gtmenu_part_unavailable\ng_gtmenu_part_unavailable = g_gtmenu_part_already_owned + 1\n"
    "\t.globl\tg_gtmenu_part_buy_blocked\ng_gtmenu_part_buy_blocked = g_gtmenu_part_already_owned + 2\n"
    "\t.globl\tg_gtmenu_part_preview_car_visible\ng_gtmenu_part_preview_car_visible = g_gtmenu_part_already_owned + 3\n"
    "\t.space\t3\n"
    "\t.globl\tg_gtmenu_part_preview_car_spin\ng_gtmenu_part_preview_car_spin:\n"
    "\t.half\t5\n"
    "\t.globl\tg_gtmenu_part_preview_livery_idx\ng_gtmenu_part_preview_livery_idx:\n"
    "\t.half\t0\n"
    "\t.text\n");
#endif
extern ShopPreview g_gtmenu_tune_part_preview;
extern char g_gtmenu_tune_spec_before[];
extern char g_gtmenu_tune_spec_after[];
extern int g_gtmenu_tune_stats_before;
extern int g_gtmenu_tune_stats_after;
extern int g_gtmenu_tune_selected_part_ptr;
extern char g_gtmenu_owned_parts_bitfield[];
extern short g_gtmenu_cur_maker_id;
extern short g_gtmenu_cur_page_sub_id;

void *garage_get_car();
int garage_get_current_car();
int car_db_get_table();
int car_db_get_base();
int car_matches_maker();
unsigned short compute_car_dyno_and_gears();
void build_tuned_car_spec();
void set_part_settings();
int car_part_slot_ptr();
int crt_memset();
int crt_memcpy();

int prepare_shop_part_preview(void)
{
    CarData car_before;
    CarData car_after;
    int buf1[16];
    int buf2[16];
    int db_arg;
    signed char already_fitted;
    int item_id;
    int car_key;
    signed char check_upgrade;
    CarData *cur_car;
    short car_id;
    int stage;
    int part_type;
    PartTableHeader *table;
    char *entries;
    int i;
    int found;

    db_arg = car_db_get_base();
    already_fitted = 0;
    item_id = *(unsigned short *)&g_gtmenu_cur_page_sub_id;
    car_key = *(unsigned short *)&g_gtmenu_cur_maker_id;
    check_upgrade = 0;
    g_gtmenu_tune_selected_part_ptr = 0;
    *(char *)&g_gtmenu_part_buy_blocked = 0;

    if (garage_get_current_car() < 0) {
        *(char *)&g_gtmenu_part_unavailable = 1;
        return 0;
    }
    cur_car = (CarData *)garage_get_car(garage_get_current_car());
    car_db_get_table(13);
    if (car_matches_maker(cur_car, car_key) == 0) {
        *(char *)&g_gtmenu_part_unavailable = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        *(char *)&g_gtmenu_part_preview_car_visible = 1;
#endif
        return 0;
    }
    *(char *)&g_gtmenu_part_unavailable = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    *(char *)&g_gtmenu_part_preview_car_visible = 0;
#endif
    crt_memcpy(&car_before, cur_car, 0x60);
    car_before.packed_car_id++;
    crt_memcpy(&car_after, &car_before, 0x60);
    car_id = car_before.packed_car_id & 0xfff;

    stage = 0;
    switch (item_id) {
    case 0x1a: part_type = 0x1a; stage = 0; break;
    case 0x1b: part_type = 0x1a; stage = 1; break;
    case 0x1c: part_type = 0x1a; stage = 2; break;
    case 0x01: part_type = 0x10; break;
    case 0x02: part_type = 0x11; break;
    case 0x1d: part_type = 0x14; break;
    case 0x21: part_type = 0x1c; break;
    case 0x22: part_type = 0x0f; break;
    case 0x1e: part_type = 0x1b; stage = 0; break;
    case 0x1f: part_type = 0x1b; stage = 1; break;
    case 0x20: part_type = 0x1b; stage = 2; break;
    case 0x23: part_type = 0x15; break;
    case 0x0c: part_type = 0x17; stage = 0; break;
    case 0x0d: part_type = 0x17; stage = 1; break;
    case 0x0e: part_type = 0x17; stage = 2; break;
    case 0x0f: part_type = 0x12; stage = 0; break;
    case 0x10: part_type = 0x12; stage = 1; break;
    case 0x11: part_type = 0x12; stage = 2; break;
    case 0x12: part_type = 0x16; stage = 0; break;
    case 0x13: part_type = 0x16; stage = 1; break;
    case 0x14: part_type = 0x16; stage = 2; break;
    case 0x15: part_type = 0x1d; break;
    case 0x24: part_type = 0x18; stage = 0; break;
    case 0x25: part_type = 0x18; stage = 1; break;
    case 0x26: part_type = 0x23; stage = 0; break;
    case 0x27: part_type = 0x23; stage = 1; break;
    case 0x28: part_type = 0x23; stage = 2; break;
    case 0x29: part_type = 0x23; stage = 3; break;
    case 0x03: part_type = 0x21; stage = 0; break;
    case 0x04: part_type = 0x21; stage = 1; break;
    case 0x05: part_type = 0x21; stage = 2; break;
    case 0x06: part_type = 0x1f; stage = 0; break;
    case 0x07: part_type = 0x1f; stage = 1; break;
    case 0x08: part_type = 0x1f; stage = 2; break;
    case 0x09: part_type = 0x20; stage = 0; break;
    case 0x0a: part_type = 0x20; stage = 1; break;
    case 0x0b: part_type = 0x20; stage = 2; break;
    case 0x2d: part_type = 0x22; stage = 0; break;
    case 0x2b: part_type = 0x22; stage = 1; break;
    case 0x2c: part_type = 0x22; stage = 2; break;
    case 0x2a: part_type = 0x22; stage = 3; break;
    case 0x31: part_type = 0x22; stage = 4; break;
    case 0x2f: part_type = 0x22; stage = 5; break;
    case 0x30: part_type = 0x22; stage = 6; break;
    case 0x2e: part_type = 0x22; stage = 7; break;
    case 0x19: part_type = 0x1e; break;
    case 0x16: part_type = 0x19; stage = 0; break;
    case 0x17: part_type = 0x19; stage = 1; break;
    case 0x18: part_type = 0x19; stage = 2; break;
    default:
        return 0;
    }

    table = (PartTableHeader *)car_db_get_table(part_type);
    entries = (char *)table + 0x18;
    crt_memset(&g_gtmenu_tune_part_preview, 0, 0x18);
    i = 0;
    found = -1;
    g_gtmenu_tune_part_preview.is_active = 1;
    g_gtmenu_tune_part_preview.part_type = part_type;
    for (; found < 0 && i < table->count; i++) {
        switch (part_type) {
        case 0x1a: {
            Part1A *p = &((Part1A *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_1a = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x10: {
            BrakePartRecord *p = &((BrakePartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_06 = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x11: {
            BrakeControllerPartRecord *p = &((BrakeControllerPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->flag != 0xff && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_08 = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x14: {
            ComputerPartRecord *p = &((ComputerPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->flag != 0xff && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_0e = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x1c: {
            Part1C *p = &((Part1C *)entries)[i];
            if (p->car_id == (int)car_id && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_1e = part_entry_id; }
                found = i;
                if (cur_car->part_1e != 0) {
                    already_fitted = 1;
                }
            }
            check_upgrade = 1;
            break;
        }
        case 0x0f: {
            Part0F *p = &((Part0F *)entries)[i];
            if (p->car_id == (int)car_id && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_04 = part_entry_id; }
                found = i;
                if (cur_car->part_04 != 0) {
                    already_fitted = 1;
                }
            }
            check_upgrade = 1;
            break;
        }
        case 0x1b: {
            Part1B *p = &((Part1B *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_1c = part_entry_id; }
                car_after.part_2c = 0;
                found = i;
            }
            break;
        }
        case 0x15: {
            DisplacementPartRecord *p = &((DisplacementPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_10 = part_entry_id; }
                found = i;
                if (cur_car->part_10 != 0) {
                    already_fitted = 1;
                }
            }
            check_upgrade = 1;
            break;
        }
        case 0x17: {
            TransmissionPartRecord *p = &((TransmissionPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_14 = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x12: {
            ClutchPartRecord *p = &((ClutchPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_0a = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x16: {
            FlywheelPartRecord *p = &((FlywheelPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_12 = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x1d: {
            Part1D *p = &((Part1D *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_20 = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x18: {
            IntercoolerPartRecord *p = &((IntercoolerPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_16 = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x23: {
            TurboPartRecord *p = &((TurboPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_2c = part_entry_id; }
                car_after.part_1c = 0;
                found = i;
            }
            break;
        }
        case 0x21: {
            SuspensionPartRecord *p = &((SuspensionPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_28 = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x1f: {
            Part1F *p = &((Part1F *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_24 = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x20: {
            RearStabilizerPartRecord *p = &((RearStabilizerPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_26 = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x22: {
            TirePartRecord *p = &((TirePartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_2a = part_entry_id; }
                found = i;
            }
            break;
        }
        case 0x1e: {
            Part1E *p = &((Part1E *)entries)[i];
            if (p->car_id == (int)car_id && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_22 = part_entry_id; }
                found = i;
                if (cur_car->part_22 != 0) {
                    already_fitted = 1;
                }
            }
            check_upgrade = 1;
            break;
        }
        case 0x19: {
            WeightReductionPartRecord *p = &((WeightReductionPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry = p;
                { short part_entry_id = i + 1; car_after.part_18 = part_entry_id; }
                found = i;
                if (cur_car->part_18 != 0) {
                    if (((WeightReductionPartRecord *)entries)[cur_car->part_18 - 1].stage >= stage) {
                        already_fitted = 1;
                    }
                } else if (cur_car->part_22 != 0) {
                    already_fitted = 1;
                }
            }
            check_upgrade = 1;
            break;
        }
        }
    }

    build_tuned_car_spec(&g_gtmenu_tune_spec_before, &car_before, db_arg);
    compute_car_dyno_and_gears(&g_gtmenu_tune_spec_before, buf1, &g_gtmenu_tune_stats_before);
    if (found < 0) {
        *(char *)&g_gtmenu_part_unavailable = 1;
        return 0;
    }
    g_gtmenu_tune_part_preview.found_idx = found;
    set_part_settings(&car_after, part_type, g_gtmenu_tune_part_preview.entry);
    build_tuned_car_spec(&g_gtmenu_tune_spec_after, &car_after, db_arg);
    compute_car_dyno_and_gears(&g_gtmenu_tune_spec_after, buf2, &g_gtmenu_tune_stats_after);
    if (((((unsigned char *)car_part_slot_ptr(g_gtmenu_owned_parts_bitfield, part_type))[found >> 3] >> (found & 7)) & 1) != 0
        && (!check_upgrade || already_fitted)) {
        g_gtmenu_part_already_owned = 1;
    } else {
        g_gtmenu_part_already_owned = 0;
    }
    g_gtmenu_tune_selected_part_ptr = (int)&g_gtmenu_tune_part_preview;
    return 1;
}
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.globl\tk_gtmenu_unknown_spec_str\nk_gtmenu_unknown_spec_str:\n\t.asciiz\t\"???\"\n\t.text\n");
#endif
#ifdef VERSION_EU
asm("\t.globl\tg_gtmenu_eu_tune_car_ready\ng_gtmenu_eu_tune_car_ready = g_gtmenu_part_preview_livery_idx\n");
#endif
