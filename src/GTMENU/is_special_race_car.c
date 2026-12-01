
extern const char k_gtmenu_special_race_car_tsplr[];
extern const char k_gtmenu_special_race_car_thvr[];
extern const char k_gtmenu_special_race_car_tplr[];
extern const char k_gtmenu_special_race_car_nl33r[];
extern const char k_gtmenu_special_race_car_n15r[];
extern const char k_gtmenu_special_race_car_mgtlr[];
extern const char k_gtmenu_special_race_car_mtor[];
extern const char k_gtmenu_special_race_car_hnslr[];
extern const char k_gtmenu_special_race_car_herr[];
extern const char k_gtmenu_special_race_car_afn7r[];
extern const char k_gtmenu_special_race_car_aa7r[];
extern const char k_gtmenu_special_race_car_sipxr[];
extern const char k_gtmenu_special_race_car_dpgr[];
extern const char k_gtmenu_special_race_car_dphr[];
extern const char k_gtmenu_special_race_car_vrbr[];
static char *g_gtmenu_special_race_car_codes[16] = {
    (void *)&k_gtmenu_special_race_car_tsplr, (void *)&k_gtmenu_special_race_car_thvr, (void *)&k_gtmenu_special_race_car_tplr, (void *)&k_gtmenu_special_race_car_nl33r,
    (void *)&k_gtmenu_special_race_car_n15r, (void *)&k_gtmenu_special_race_car_mgtlr, (void *)&k_gtmenu_special_race_car_mtor, (void *)&k_gtmenu_special_race_car_hnslr,
    (void *)&k_gtmenu_special_race_car_herr, (void *)&k_gtmenu_special_race_car_afn7r, (void *)&k_gtmenu_special_race_car_aa7r, (void *)&k_gtmenu_special_race_car_sipxr,
    (void *)&k_gtmenu_special_race_car_dpgr, (void *)&k_gtmenu_special_race_car_dphr, (void *)&k_gtmenu_special_race_car_vrbr, 0,
};
char *car_db_get_entry(int);
int strcmp(char *, char *);

int is_special_race_car(unsigned short *a0)
{
    register char **tbl __asm__("$19");
    int found;
    int i;
    register char *s __asm__("$18");

    tbl = g_gtmenu_special_race_car_codes;
    __asm__("" : "=r"(tbl) : "0"(tbl));
    found = 0;
    i = 0;
    s = car_db_get_entry(*a0 & 0xfff);
    while (1) {
        char *entry;
        __asm__("" : "=r"(i) : "0"(i));
        entry = tbl[i];
        if (entry == 0) {
            break;
        }
        if (strcmp(s, entry) == 0) {
            found = 1;
        }
        if (found != 0) {
            break;
        }
        i++;
    }
    return found;
}

static const char k_gtmenu_special_race_car_vrbr[8] = "v-rbr";
static const char k_gtmenu_special_race_car_dphr[8] = "d-phr";
static const char k_gtmenu_special_race_car_dpgr[8] = "d-pgr";
static const char k_gtmenu_special_race_car_sipxr[8] = "sipxr";
static const char k_gtmenu_special_race_car_aa7r[8] = "a-a7r";
static const char k_gtmenu_special_race_car_afn7r[8] = "afn7r";
static const char k_gtmenu_special_race_car_herr[8] = "h-err";
static const char k_gtmenu_special_race_car_hnslr[8] = "hnslr";
static const char k_gtmenu_special_race_car_mtor[8] = "m-tor";
static const char k_gtmenu_special_race_car_mgtlr[8] = "mgtlr";
static const char k_gtmenu_special_race_car_n15r[8] = "n-15r";
static const char k_gtmenu_special_race_car_nl33r[8] = "nl33r";
static const char k_gtmenu_special_race_car_tplr[8] = "t-plr";
static const char k_gtmenu_special_race_car_thvr[8] = "t-hvr";
static const char k_gtmenu_special_race_car_tsplr[8] = "tsplr";
#if defined(VERSION_US) || defined(VERSION_EU)
const char g_spec_lbl_0[8] = "LENGTH";
const char g_spec_lbl_1[8] = "WIDTH";
const char g_spec_lbl_2[8] = "HEIGHT";
const char g_spec_lbl_3[8] = "TRED.F";
const char g_spec_lbl_4[8] = "TRED.R";
const char g_spec_lbl_5[12] = "WHEELBASE";
const char g_spec_lbl_6[12] = "CURB WEIGHT";
const char g_spec_lbl_7[8] = "OUTPUT";
const char g_spec_lbl_8[8] = "TORQUE";
const char g_spec_lbl_9[12] = "SUS.STR.F";
const char g_spec_lbl_10[12] = "SUS.STR.R";
const char g_spec_lbl_11[8] = "TIRE.F";
const char g_spec_lbl_12[8] = "TIRE.R";
const char g_spec_lbl_13[16] = "DISPLACEMENT";
const char g_spec_lbl_14[12] = "ENGINE TYPE";
const char g_spec_lbl_15[12] = "ASPIRATION";
const char g_spec_lbl_16[8] = "None";
const char g_spec_lbl_17[4] = "ps";
const char g_spec_lbl_18[4] = "hp";
const char g_spec_lbl_19[4] = "kg";
const char g_spec_lbl_20[4] = "lb";
const char g_spec_lbl_21[4] = "cc";
const char g_spec_lbl_22[8] = "cu.in";
const char g_spec_lbl_23[4] = "kgm";
const char g_spec_lbl_24[4] = "Nm";
const char g_spec_lbl_25[8] = "lb.ft";
const char g_spec_lbl_26[4] = "mm";
const char g_spec_lbl_27[4] = "in";

asm(
    "\t.data\n"
    "\t.ascii\t\"Days\\0\\0\\0\\0\"\n"
    "\t.word\tg_spec_lbl_0, g_spec_lbl_1, g_spec_lbl_2, g_spec_lbl_3\n"
    "\t.word\tg_spec_lbl_4, g_spec_lbl_5, g_spec_lbl_6, g_spec_lbl_7\n"
    "\t.word\tg_spec_lbl_8, g_spec_lbl_9, g_spec_lbl_10, g_spec_lbl_11\n"
    "\t.word\tg_spec_lbl_12, g_spec_lbl_13, g_spec_lbl_14, g_spec_lbl_15\n"
    "\t.word\tg_spec_lbl_16, g_spec_lbl_17, g_spec_lbl_18, g_spec_lbl_18\n"
    "\t.globl\tk_gtmenu_unit_kg_ptr\nk_gtmenu_unit_kg_ptr:\n\t.word\tg_spec_lbl_19\n"
    "\t.globl\tk_gtmenu_unit_lb_ptr\nk_gtmenu_unit_lb_ptr:\n\t.word\tg_spec_lbl_20\n"
    "\t.globl\tk_gtmenu_unit_cc_ptr\nk_gtmenu_unit_cc_ptr:\n\t.word\tg_spec_lbl_21\n"
    "\t.globl\tk_gtmenu_unit_cuin_ptr\nk_gtmenu_unit_cuin_ptr:\n\t.word\tg_spec_lbl_22\n"
    "\t.globl\tk_gtmenu_unit_kgm_ptr\nk_gtmenu_unit_kgm_ptr:\n\t.word\tg_spec_lbl_23\n"
    "\t.globl\tk_gtmenu_unit_nm_ptr\nk_gtmenu_unit_nm_ptr:\n\t.word\tg_spec_lbl_24\n"
    "\t.globl\tk_gtmenu_unit_lbft_ptr\nk_gtmenu_unit_lbft_ptr:\n\t.word\tg_spec_lbl_25\n"
    "\t.globl\tk_gtmenu_unit_mm_ptr\nk_gtmenu_unit_mm_ptr:\n\t.word\tg_spec_lbl_26\n"
    "\t.globl\tk_gtmenu_unit_in_ptr\nk_gtmenu_unit_in_ptr:\n\t.word\tg_spec_lbl_27\n"
    "\t.text\n");
#endif
