/* GTMAIN championship race car/course/prize tables (0x80090870..0x800912B7 + .rdata strings). */

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_arcade_class_a_cars[49] = {
    "hnsnn", "hnsrn", "hnssn", "siprn", "hnsbn", "nv22n",
    "mlnon", "sipbn", "tsonn", "tspnn", "sipan", "afa7n",
    "afd7n", "afb7n", "sipsn", "sipdn", "afo7n", "hnsxn",
    "mgtmn", "mgntn", "mgotn", "mgttn", "mlnnn", "tcegn",
    "tmr2n", "sipwn", "siptn", "tspon", "nr02n", "tchvn",
    "afx7n", "nv34n", "slgan", "slgbn", "slgwn", "nr34n",
    "nzxsn", "nr33n", "nn32n", "nr32n", "nv33n", "sipcn",
    "nzx2n", "nv12n", "slgnn", "tm2vn", "sipzn", "cc67n",
    0,
};
#else
char *g_gtmain_arcade_class_a_cars[48] = {
    "siprn", "hnsrn", "sipan", "sipbn", "hnsnn", "afa7n",
    "sipdn", "mlnon", "hnssn", "afd7n", "sipzn", "afo7n",
    "afb7n", "sipsn", "mlnnn", "hnsxn", "hnsbn", "siptn",
    "slgbn", "afx7n", "nr02n", "slgan", "tm2vn", "tmr2n",
    "tchvn", "nr32n", "tsonn", "nv12n", "nv22n", "nn32n",
    "tspnn", "tcegn", "tspon", "nzxsn", "nr33n", "nr34n",
    "slgnn", "nv33n", "nv34n", "slgwn", "nzx2n", "sipcn",
    "sipwn", "mgtmn", "mgotn", "mgttn", "mgntn", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_arcade_class_b_cars[40] = {
    "mgaln", "tsoan", "mecln", "tsoon", "nplon", "nt33n",
    "ns15n", "ns14n", "tsgtn", "acoen", "afc7n", "ns23n",
    "tsorn", "tsprn", "n18nn", "hpnen", "hinrn", "n180n",
    "hpnvn", "hprvn", "afr7n", "mftnn", "nt32n", "nzx3n",
    "nzxvn", "mfton", "mftxn", "ssvxn", "ssv4n", "ns13n",
    "hinsn", "acosn", "tchsn", "n432n", "tmrln", "mgnon",
    "mgton", "mgoon", "tm2sn", 0,
};
#else
char *g_gtmain_arcade_class_b_cars[40] = {
    "mgaln", "nplon", "nt33n", "hinrn", "tsoan", "afc7n",
    "tsoon", "ns14n", "ns15n", "ns23n", "mftnn", "mecln",
    "mfton", "mftxn", "nt32n", "acoen", "n180n", "n18nn",
    "hpnvn", "afr7n", "hinsn", "nzx3n", "hpnen", "tsorn",
    "nzxvn", "ns13n", "tsprn", "hprvn", "tsgtn", "n432n",
    "acosn", "tmrln", "tchsn", "mgnon", "mgoon", "mgton",
    "tm2sn", "ssvxn", "ssv4n", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_arcade_class_c_cars[46] = {
    "hcvon", "nm32n", "mftgn", "texvn", "tceln", "mftrn",
    "hpren", "mmgon", "hcrxn", "hcvrn", "nq14n", "nq15n",
    "hacsn", "nprin", "mmgrn", "hdesn", "arodn", "aminn",
    "amisn", "altsn", "npron", "amivn", "tlevn", "hcfon",
    "tstln", "ttrnn", "amian", "tlvon", "ttron", "hdern",
    "hcvnn", "nq23n", "hcfnn", "hdegn", "mgagn", "n18sn",
    "nq13n", "hacwn", "an16n", "as16n", "av16n", "hdeln",
    "ademn", "adgln", "adlxn", 0,
};
#else
char *g_gtmain_arcade_class_c_cars[45] = {
    "hcvrn", "mmgon", "hcrxn", "mmgrn", "hcvon", "tlevn",
    "ttrnn", "mftgn", "hcvnn", "hdern", "hcfon", "hdesn",
    "hcfnn", "nm32n", "mftrn", "tstln", "hacsn", "texvn",
    "tceln", "tlvon", "ttron", "altsn", "nq14n", "hacwn",
    "nq15n", "aminn", "amivn", "amisn", "amian", "hpren",
    "hdeln", "nq23n", "nprin", "hdegn", "nq13n", "npron",
    "an16n", "av16n", "as16n", "mgagn", "n18sn", "ademn",
    "adgln", "adlxn", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_ff_cup_opponent_cars[14] = {
    "hinrn", "hpnvn", "mecln", "hcrxn", "mftnn", "hcvon",
    "tlevn", "nprin", "hcvrn", "tstln", "altsn", "hdesn",
    "tceln", 0,
};
#else
char *g_gtmain_ff_cup_opponent_cars[14] = {
    "hinrn", "hcvrn", "mftnn", "mecln", "hpnvn", "hcrxn",
    "hcvon", "tlevn", "hdesn", "tstln", "tceln", "altsn",
    "nprin", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_fr_cup_opponent_cars[13] = {
    "tspnn", "afd7n", "ns15n", "ns14n", "tspon", "ns23n",
    "nzxsn", "n180n", "n18nn", "afc7n", "ttron", "tlvon",
    0,
};
#else
char *g_gtmain_fr_cup_opponent_cars[13] = {
    "afd7n", "tspnn", "tspon", "nzxsn", "afc7n", "ns14n",
    "ns15n", "ns23n", "n180n", "n18nn", "tlvon", "ttron",
    0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_4wd_cup_opponent_cars[11] = {
    "mgtmn", "siprn", "mlnon", "sipcn", "nr34n", "mlnnn",
    "tcegn", "nplon", "slgan", "ssvxn", 0,
};
#else
char *g_gtmain_4wd_cup_opponent_cars[11] = {
    "siprn", "mlnon", "mlnnn", "slgan", "nplon", "tcegn",
    "nr34n", "sipcn", "mgtmn", "ssvxn", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_normal_cup_opponent_cars[9] = {
    "hnsrn", "tspnn", "afd7n", "nv34n", "nn32n", "mlnon",
    "tchvn", "hcvnn", 0,
};
#else
char *g_gtmain_normal_cup_opponent_cars[9] = {
    "hnsrn", "mlnon", "afd7n", "tchvn", "nn32n", "tspnn",
    "nv34n", "hcvnn", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_tuned_cup_opponent_cars[7] = {
    "hnsnn", "t-rdn", "sipbn", "afa7n", "nr34n", "mlnnn",
    0,
};
#else
char *g_gtmain_tuned_cup_opponent_cars[7] = {
    "sipbn", "hnsnn", "afa7n", "mlnnn", "t-rdn", "nr34n",
    0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_lightweight_cup_cars[13] = {
    "hinrn", "hcvon", "hcvrn", "tlvon", "ttron", "tlevn",
    "ttrnn", "h-rxn", "mmgrn", "ademn", "mmgon", "tstln",
    0,
};
#else
char *g_gtmain_lightweight_cup_cars[13] = {
    "hinrn", "hcvrn", "mmgon", "h-rxn", "mmgrn", "hcvon",
    "tlevn", "ttrnn", "tstln", "tlvon", "ttron", "ademn",
    0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_us_jp_cup_opponent_cars[12] = {
    "sipxr", "nr32r", "dvprr", "ccrvr", "ccrcr", "dvpgr",
    "mgntr", "ccamr", "mlnnr", "n-00r", "dcphn", 0,
};
#else
char *g_gtmain_us_jp_cup_opponent_cars[12] = {
    "sipxr", "dvprr", "dvpgr", "n-00r", "ccrvr", "ccrcr",
    "dcphn", "mlnnr", "nr32r", "ccamr", "mgntr", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_uk_jp_cup_opponent_cars[12] = {
    "afa7r", "vgrfr", "afd7r", "tspnr", "hnsnr", "tspor",
    "vcrbr", "vgr5r", "ld7cr", "ld7vr", "acoer", 0,
};
#else
char *g_gtmain_uk_jp_cup_opponent_cars[12] = {
    "vgr5r", "vcrbr", "vgrfr", "hnsnr", "afa7r", "afd7r",
    "tspnr", "tspor", "ld7cr", "ld7vr", "acoer", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_uk_us_cup_opponent_cars[12] = {
    "dvpgr", "ccrvr", "ccrcr", "dvprr", "vgrfr", "vcrbr",
    "ld7cr", "ld7vr", "ccamr", "vgr5r", "dcphn", 0,
};
#else
char *g_gtmain_uk_us_cup_opponent_cars[12] = {
    "vgr5r", "vcrbr", "vgrfr", "dvprr", "dvpgr", "ccrvr",
    "ccrcr", "dcphn", "ccamr", "ld7cr", "ld7vr", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_mega_speed_opponent_cars[10] = {
    "nv34n", "mgntn", "tspnn", "hnssn", "tsoan", "tspon",
    "tmr2n", "nzx2n", "acoen", 0,
};
#else
char *g_gtmain_mega_speed_opponent_cars[10] = {
    "hnssn", "tmr2n", "tspnn", "tspon", "nv34n", "tsoan",
    "nzx2n", "acoen", "mgntn", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_sunday_cup_opponent_cars[10] = {
    "tstln", "tmrln", "hcfon", "tlevn", "ademn", "mmgon",
    "hcvnn", "mmgrn", "nq15n", 0,
};
#else
char *g_gtmain_sunday_cup_opponent_cars[10] = {
    "mmgon", "mmgrn", "tlevn", "hcvnn", "hcfon", "tstln",
    "tmrln", "nq15n", "ademn", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_clubman_cup_opponent_cars[11] = {
    "sipcn", "tmr2n", "n18nn", "ns15n", "nt33n", "mftnn",
    "mecln", "hinrn", "hpnvn", "hcvrn", 0,
};
#else
char *g_gtmain_clubman_cup_opponent_cars[11] = {
    "tmr2n", "nt33n", "hinrn", "sipcn", "ns15n", "hcvrn",
    "mftnn", "mecln", "n18nn", "hpnvn", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_gt_cup_opponent_cars[9] = {
    "hnsnn", "vgr5n", "dvpgn", "mgtmn", "tspnn", "nv34n",
    "sipbn", "mlnnn", 0,
};
#else
char *g_gtmain_gt_cup_opponent_cars[9] = {
    "vgr5n", "dvpgn", "sipbn", "hnsnn", "mlnnn", "tspnn",
    "nv34n", "mgtmn", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_world_cup_opponent_cars[13] = {
    "mgntr", "sipxr", "nr32r", "tcegr", "tsplr", "hnslr",
    "nl33r", "mlnnr", "npror", "hacsr", "texvr", "altsr",
    0,
};
#else
char *g_gtmain_world_cup_opponent_cars[14] = {
    "sipxr", "nl33r", "hnslr", "tsplr", "mlnnr", "nr32r",
    "tcegr", "mgntr", "hcvor", "hacsr", "texvr", "altsr",
    "npror", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_gv300_enduro_cars[13] = {
    "nr32r", "mgntr", "hnslr", "tsplr", "sipxr", "nl33r",
    "tcegr", "mlnnr", "npror", "texvr", "hacsr", "altsr",
    0,
};
#else
char *g_gtmain_gv300_enduro_cars[14] = {
    "sipxr", "nl33r", "hnslr", "tsplr", "mlnnr", "nr32r",
    "tcegr", "mgntr", "hcvor", "hacsr", "texvr", "altsr",
    "npror", 0,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtmain_ssr11_enduro_cars[21] = {
    "mgntr", "nr32r", "tsplr", "hnslr", "nl33r", "sipxr",
    "tcegr", "npror", "mlnnr", "texvr", "hacsr", "altsr",
    0, "tspnn", "afd7n", "nv34n", "hnsrn", "nn32n",
    "mlnon", "tchvn", "hcvnn",
};
#else
char *g_gtmain_ssr11_enduro_cars[22] = {
    "sipxr", "nl33r", "hnslr", "tsplr", "mlnnr", "nr32r",
    "tcegr", "mgntr", "hcvor", "hacsr", "texvr", "altsr",
    "npror", 0, "hnsrn", "mlnon", "afd7n", "tchvn",
    "nn32n", "tspnn", "nv34n", "hcvnn",
};
#endif

static const char prize_car_t_eln[8] = "t-eln";
static const char prize_car_n_13n[8] = "n-13n";
static const char prize_car_n_18n[8] = "n-18n";
static const char prize_car_m_nnn[8] = "m-nnn";
static const char prize_car_s_v4n[8] = "s-v4n";
static const char prize_car_t_ron[8] = "t-ron";
static const char prize_car_n_32n[8] = "n-32n";
static const char prize_car_s_pbn[8] = "s-pbn";
static const char prize_car_t_pnn[8] = "t-pnn";
static const char prize_car_h_vrn[8] = "h-vrn";
static const char prize_car_a_ian[8] = "a-ian";
static const char prize_car_d_pgr[8] = "d-pgr";
static const char prize_car_m_tor[8] = "m-tor";
static const char prize_car_v_rbr[8] = "v-rbr";
static const char prize_car_h_err[8] = "h-err";
static const char prize_car_d_phr[8] = "d-phr";
static const char prize_car_a_a7r[8] = "a-a7r";
static const char prize_car_l_7cn[8] = "l-7cn";
static const char prize_car_t_oan[8] = "t-oan";
static const char prize_car_a_emn[8] = "a-emn";
static const char prize_car_c_30n[8] = "c-30n";
static const char prize_car_t_hvr[8] = "t-hvr";
static const char prize_car_t_plr[8] = "t-plr";
static const char prize_car_n_15r[8] = "n-15r";
static const char prize_car_n_33n[8] = "n-33n";

char *g_gtmain_champ_prize_car_table[48] = {
    0, 0, 0, 0, (char *)prize_car_t_eln, "h-rxn",
    0, (char *)prize_car_n_18n, (char *)prize_car_n_13n, 0, (char *)prize_car_s_v4n, (char *)prize_car_m_nnn,
    0, (char *)prize_car_n_32n, (char *)prize_car_t_ron, 0, (char *)prize_car_t_pnn, (char *)prize_car_s_pbn,
    0, (char *)prize_car_a_ian, (char *)prize_car_h_vrn, 0, (char *)prize_car_m_tor, (char *)prize_car_d_pgr,
    0, (char *)prize_car_h_err, (char *)prize_car_v_rbr, 0, (char *)prize_car_a_a7r, (char *)prize_car_d_phr,
    0, (char *)prize_car_t_oan, (char *)prize_car_l_7cn, 0, (char *)prize_car_a_emn, 0,
    (char *)prize_car_c_30n, 0, (char *)prize_car_t_hvr, 0, 0, (char *)prize_car_t_plr,
    0, (char *)prize_car_n_15r, 0, (char *)prize_car_n_33n, 0, 0,
};

static const char race_course_outbahn[8] = "outbahn";
static const char race_course_short[8] = "short";
static const char race_course_rev_test_in2[16] = "rev_test_in2";
static const char race_course_rev_circuit[12] = "rev_circuit";
static const char race_course_test_in2[12] = "test_in2";
static const char race_course_rev_short[12] = "rev_short";
static const char race_course_rev_highway[12] = "rev_highway";
static const char race_course_circuit[8] = "circuit";
static const char race_course_rev_mountain[16] = "rev_mountain";
static const char race_course_rev_outbahn[12] = "rev_outbahn";
static const char race_course_rev_autumn[12] = "rev_autumn";
static const char race_course_rev_shortway[16] = "rev_shortway";
static const char race_course_rev_testline[16] = "rev_testline";
static const char race_course_rev_mini[12] = "rev_mini";
static const char race_course_shortway[12] = "shortway";
static const char race_course_testline[12] = "testline";
static const char race_course_highway[8] = "highway";
static const char race_course_speed[8] = "speed";
static const char race_course_mini[8] = "mini";
static const char race_course_mountain[12] = "mountain";
static const char race_course_autumn[8] = "autumn";

char *g_gtmain_ff_cup_courses[4] = { (char *)race_course_rev_test_in2, (char *)race_course_short, (char *)race_course_outbahn, 0 };

char *g_gtmain_fr_cup_courses[4] = { (char *)race_course_rev_short, (char *)race_course_test_in2, (char *)race_course_rev_circuit, 0 };

char *g_gtmain_4wd_cup_courses[4] = { (char *)race_course_rev_mountain, (char *)race_course_circuit, (char *)race_course_rev_highway, 0 };

char *g_gtmain_normal_cup_courses[6] = { (char *)race_course_rev_testline, (char *)race_course_rev_circuit, (char *)race_course_rev_shortway, (char *)race_course_rev_autumn, (char *)race_course_rev_outbahn, 0 };

char *g_gtmain_tuned_cup_courses[6] = { (char *)race_course_rev_mini, (char *)race_course_rev_short, (char *)race_course_rev_shortway, (char *)race_course_rev_test_in2, (char *)race_course_outbahn, 0 };

char *g_gtmain_lightweight_cup_courses[4] = { (char *)race_course_rev_mini, (char *)race_course_shortway, (char *)race_course_rev_test_in2, 0 };

char *g_gtmain_us_jp_cup_courses[6] = { (char *)race_course_rev_mountain, (char *)race_course_highway, (char *)race_course_testline, (char *)race_course_rev_short, (char *)race_course_outbahn, 0 };

char *g_gtmain_uk_jp_cup_courses[6] = { (char *)race_course_rev_mountain, (char *)race_course_highway, (char *)race_course_testline, (char *)race_course_rev_short, (char *)race_course_outbahn, 0 };

char *g_gtmain_uk_us_cup_courses[6] = { (char *)race_course_rev_mountain, (char *)race_course_highway, (char *)race_course_testline, (char *)race_course_rev_short, (char *)race_course_outbahn, 0 };

char *g_gtmain_megaspeed_sunday_courses[8] = {
    (char *)race_course_testline, (char *)race_course_speed, (char *)race_course_rev_testline, 0, (char *)race_course_mini, (char *)race_course_testline,
    (char *)race_course_short, 0,
};

char *g_gtmain_clubman_cup_courses[4] = { (char *)race_course_autumn, (char *)race_course_shortway, (char *)race_course_mountain, 0 };

char *g_gtmain_gt_cup_courses[5] = { (char *)race_course_circuit, (char *)race_course_test_in2, (char *)race_course_highway, (char *)race_course_mountain, 0 };

char *g_gtmain_world_enduro_spot_courses[23] = {
    (char *)race_course_testline, (char *)race_course_mountain, (char *)race_course_circuit, (char *)race_course_highway, (char *)race_course_test_in2, (char *)race_course_outbahn,
    0, (char *)race_course_circuit, 0, (char *)race_course_outbahn, 0, (char *)race_course_rev_outbahn,
    0, (char *)race_course_testline, 0, (char *)race_course_short, 0, (char *)race_course_mini,
    0, (char *)race_course_mountain, 0, (char *)race_course_test_in2, 0,
};

int g_gtmain_ff_cup_purse[9] = { 1500, 5000, 2000, 1500, 1000, 500, 300, 10000, 0 };

int g_gtmain_fr_cup_purse[9] = { 1500, 5000, 2000, 1500, 1000, 500, 300, 10000, 0 };

int g_gtmain_4wd_cup_purse[9] = { 1500, 5000, 2000, 1500, 1000, 500, 300, 10000, 0 };

int g_gtmain_normal_cup_purse[9] = { 10000, 50000, 30000, 20000, 10000, 5000, 1000, 100000, 0 };

int g_gtmain_tuned_cup_purse[9] = { 10000, 50000, 10000, 5000, 4000, 2000, 500, 100000, 0 };

int g_gtmain_lightweight_cup_purse[9] = { 2000, 5000, 3000, 2500, 2000, 1000, 500, 10000, 0 };

int g_gtmain_us_jp_cup_purse[9] = { 3000, 10000, 7000, 5000, 2000, 1000, 500, 20000, 0 };

int g_gtmain_uk_jp_cup_purse[9] = { 3000, 10000, 7000, 5000, 2000, 1000, 500, 20000, 0 };

int g_gtmain_uk_us_cup_purse[9] = { 3000, 10000, 7000, 5000, 2000, 1000, 500, 20000, 0 };

int g_gtmain_mega_speed_cup_purse[9] = { 5000, 15000, 10000, 5000, 2000, 1000, 500, 30000, 0 };

int g_gtmain_sunday_cup_purse[9] = { 1500, 3000, 1000, 500, 400, 300, 200, 15000, 0 };

int g_gtmain_clubman_cup_purse[9] = { 2500, 7000, 5000, 2000, 1000, 700, 500, 20000, 0 };

int g_gtmain_gt_cup_purse[9] = { 5000, 10000, 7000, 3000, 2000, 1000, 500, 25000, 0 };

int g_gtmain_world_cup_purse[9] = { 10000, 20000, 10000, 5000, 3000, 2000, 1000, 50000, 0 };

int g_gtmain_gv300_enduro_purse[9] = { 20000, 300000, 200000, 150000, 100000, 50000, 10000, 0, 0 };

int g_gtmain_ssr11_enduro_purses[18] = {
    20000, 150000, 100000, 50000, 30000, 20000, 10000, 0,
    0, 20000, 150000, 100000, 50000, 30000, 20000, 10000,
    0, 0,
};

int g_gtmain_spot_race_1_purse[9] = { 500, 1000, 500, 400, 300, 200, 100, 0, 0 };

int g_gtmain_spot_race_2_purse[9] = { 500, 1000, 500, 400, 300, 200, 100, 0, 0 };

int g_gtmain_spot_race_3_purse[9] = { 500, 1000, 500, 400, 300, 200, 100, 0, 0 };

int g_gtmain_spot_race_4_purse[9] = { 500, 1000, 500, 400, 300, 200, 100, 0, 0 };

int g_gtmain_spot_race_5_purse[9] = { 500, 1000, 500, 400, 300, 200, 100, 0, 0 };

