extern const char g_car_code_0[];
extern const char g_car_code_1[];
extern const char g_car_code_2[];
extern const char g_car_code_3[];
extern const char g_car_code_4[];
extern const char g_car_code_5[];
extern const char g_car_code_6[];
extern const char g_car_code_7[];
extern const char g_car_code_8[];
extern const char g_car_code_9[];
extern const char g_car_code_10[];
extern const char g_car_code_11[];
extern const char g_car_code_12[];
extern const char g_car_code_13[];
extern const char g_car_code_14[];
extern const char g_car_code_15[];
extern const char g_car_code_16[];
extern const char g_car_code_17[];
extern const char g_car_code_18[];
extern const char g_car_code_19[];
extern const char g_car_code_20[];
extern const char g_car_code_21[];
extern const char g_car_code_22[];
extern const char g_car_code_23[];
extern const char g_car_code_24[];
extern const char g_car_code_25[];
extern const char g_car_code_26[];
extern const char g_car_code_27[];
extern const char g_car_code_28[];
extern const char g_car_code_29[];
extern const char g_car_code_30[];
extern const char g_car_code_31[];
extern const char g_car_code_32[];
extern const char g_car_code_33[];
extern const char g_car_code_34[];
extern const char g_car_code_35[];
extern const char g_car_code_36[];
extern const char g_car_code_37[];
extern const char g_car_code_38[];
extern const char g_car_code_39[];
extern const char g_car_code_40[];
extern const char g_car_code_41[];
extern const char g_car_code_42[];
extern const char g_car_code_43[];
extern const char g_car_code_44[];
extern const char g_car_code_45[];
extern const char g_car_code_46[];
extern const char g_car_code_47[];
extern const char g_car_code_48[];
extern const char g_car_code_49[];
extern const char g_car_code_50[];
extern const char g_car_code_51[];
extern const char g_car_code_52[];
extern const char g_car_code_53[];
extern const char g_car_code_54[];
extern const char g_car_code_55[];
extern const char g_car_code_56[];
extern const char g_car_code_57[];
extern const char g_car_code_58[];
extern const char g_car_code_59[];
extern const char g_car_code_60[];
extern const char g_car_code_61[];
extern const char g_car_code_62[];
extern const char g_car_code_63[];
extern const char g_car_code_64[];
extern const char g_car_code_65[];
extern const char g_car_code_66[];
extern const char g_car_code_67[];
char *g_gtmenu_lightweight_eligible_cars[69] = {
    (char *)g_car_code_0, (char *)g_car_code_1, (char *)g_car_code_2, (char *)g_car_code_3, (char *)g_car_code_4, (char *)g_car_code_5,
    (char *)g_car_code_6, (char *)g_car_code_7, (char *)g_car_code_8, (char *)g_car_code_9, (char *)g_car_code_10, (char *)g_car_code_11,
    (char *)g_car_code_12, (char *)g_car_code_13, (char *)g_car_code_14, (char *)g_car_code_15, (char *)g_car_code_16, (char *)g_car_code_17,
    (char *)g_car_code_18, (char *)g_car_code_19, (char *)g_car_code_20, (char *)g_car_code_21, (char *)g_car_code_22, (char *)g_car_code_23,
    (char *)g_car_code_24, (char *)g_car_code_25, (char *)g_car_code_26, (char *)g_car_code_27, (char *)g_car_code_28, (char *)g_car_code_29,
    (char *)g_car_code_30, (char *)g_car_code_31, (char *)g_car_code_32, (char *)g_car_code_33, (char *)g_car_code_34, (char *)g_car_code_35,
    (char *)g_car_code_36, (char *)g_car_code_37, (char *)g_car_code_38, (char *)g_car_code_39, (char *)g_car_code_40, (char *)g_car_code_41,
    (char *)g_car_code_42, (char *)g_car_code_43, (char *)g_car_code_44, (char *)g_car_code_45, (char *)g_car_code_46, (char *)g_car_code_47,
    (char *)g_car_code_48, (char *)g_car_code_49, (char *)g_car_code_50, (char *)g_car_code_51, (char *)g_car_code_52, (char *)g_car_code_53,
    (char *)g_car_code_54, (char *)g_car_code_55, (char *)g_car_code_56, (char *)g_car_code_57, (char *)g_car_code_58, (char *)g_car_code_59,
    (char *)g_car_code_60, (char *)g_car_code_61, (char *)g_car_code_62, (char *)g_car_code_63, (char *)g_car_code_64, (char *)g_car_code_65,
    (char *)g_car_code_66, (char *)g_car_code_67, 0,
};

void draw_text_in_box(int, int, int, int);
void *draw_rect_outline(void *, const void *, unsigned int);
int ui_pulse_wave(int);
void draw_filled_rect(int, int, int);

void draw_choice_pair(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int c1;
    int c2;

    draw_text_in_box(a2, a3, 0x00808080, a5);
    c2 = 0;
    draw_text_in_box(a2, a4, 0x00808080, a6);
    draw_rect_outline((void *)a2, (const void *)a3, 0x00808080);
    draw_rect_outline((void *)a2, (const void *)a4, 0x00808080);
    c1 = ui_pulse_wave(a7 << 3) & 0xff;
    c1 |= c1 << 8;
    if (a1 != 0) {
        c2 = c1;
        c1 = 0;
    }
    draw_filled_rect(a2, a3, c1);
    draw_filled_rect(a2, a4, c2);
}

static const char g_car_code_67[8] = "adlxr";
static const char g_car_code_66[8] = "adglr";
static const char g_car_code_65[8] = "ademr";
static const char g_car_code_64[8] = "adlxn";
static const char g_car_code_63[8] = "adgln";
static const char g_car_code_62[8] = "ademn";
static const char g_car_code_61[8] = "a-emr";
static const char g_car_code_60[8] = "a-emn";
static const char g_car_code_59[8] = "aminr";
static const char g_car_code_58[8] = "an16r";
static const char g_car_code_57[8] = "aminn";
static const char g_car_code_56[8] = "an16n";
static const char g_car_code_55[8] = "amisr";
static const char g_car_code_54[8] = "amivr";
static const char g_car_code_53[8] = "amisn";
static const char g_car_code_52[8] = "amivn";
static const char g_car_code_51[8] = "as16r";
static const char g_car_code_50[8] = "av16r";
static const char g_car_code_49[8] = "as16n";
static const char g_car_code_48[8] = "av16n";
static const char g_car_code_47[8] = "hcrxr";
static const char g_car_code_46[8] = "hcfor";
static const char g_car_code_45[8] = "hcvor";
static const char g_car_code_44[8] = "hdesr";
static const char g_car_code_43[8] = "hdegr";
static const char g_car_code_42[8] = "hderr";
static const char g_car_code_41[8] = "hdelr";
static const char g_car_code_40[8] = "hcvrr";
static const char g_car_code_39[8] = "hcvnr";
static const char g_car_code_38[8] = "hcfnr";
static const char g_car_code_37[8] = "hinrr";
static const char g_car_code_36[8] = "hinsr";
static const char g_car_code_35[8] = "hcrxn";
static const char g_car_code_34[8] = "hcfon";
static const char g_car_code_33[8] = "hcvon";
static const char g_car_code_32[8] = "hdesn";
static const char g_car_code_31[8] = "hdegn";
static const char g_car_code_30[8] = "hdern";
static const char g_car_code_29[8] = "hdeln";
static const char g_car_code_28[8] = "hcvrn";
static const char g_car_code_27[8] = "hcvnn";
static const char g_car_code_26[8] = "hcfnn";
static const char g_car_code_25[8] = "hinrn";
static const char g_car_code_24[8] = "hinsn";
static const char g_car_code_23[8] = "mmgor";
static const char g_car_code_22[8] = "mmgrr";
static const char g_car_code_21[8] = "mmgon";
static const char g_car_code_20[8] = "mmgrn";
static const char g_car_code_19[8] = "mftnr";
static const char g_car_code_18[8] = "mftxr";
static const char g_car_code_17[8] = "mftgr";
static const char g_car_code_16[8] = "mftor";
static const char g_car_code_15[8] = "mftrr";
static const char g_car_code_14[8] = "mftnn";
static const char g_car_code_13[8] = "mftxn";
static const char g_car_code_12[8] = "mftgn";
static const char g_car_code_11[8] = "mfton";
static const char g_car_code_10[8] = "mftrn";
static const char g_car_code_9[8] = "ttror";
static const char g_car_code_8[8] = "tlvor";
static const char g_car_code_7[8] = "ttron";
static const char g_car_code_6[8] = "tlvon";
static const char g_car_code_5[8] = "ttrnr";
static const char g_car_code_4[8] = "tlevr";
static const char g_car_code_3[8] = "tstlr";
static const char g_car_code_2[8] = "ttrnn";
static const char g_car_code_1[8] = "tlevn";
static const char g_car_code_0[8] = "tstln";
