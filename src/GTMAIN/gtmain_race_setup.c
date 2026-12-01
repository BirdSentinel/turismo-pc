/* Mutable defaults copied to and from the race setup work area. */
static unsigned char race_setup_defaults[72] = {
    /* Race boosts and flags. */
    20, 10, 20, 1, 1, 1, 0, 120,
    /* Tire setup. */
    100, 110, 130, 100, 0, 90, 10, 48, 0, 120,
    100, 110, 170, 50, 0, 90, 17, 45, 0, 140,
    100, 100, 120, 100, 0, 90, 17, 45, 0, 150,
    100, 100, 120, 50, 0, 90, 17, 45, 0, 1,
    1, 1,
    /* AI settings. */
    1, 1, 1, 0, 1, 1, 1, 2, 1, 1, 1,
    1, 1, 1, 0, 1, 1, 1, 2, 0, 0, 0,
};

asm("\t.globl g_gtmain_catchup_boost_cfg\ng_gtmain_catchup_boost_cfg = race_setup_defaults\n"
    "\t.globl g_gtmain_lap_record_enable\ng_gtmain_lap_record_enable = race_setup_defaults + 3\n"
    "\t.globl g_gtmain_race_setup_block\ng_gtmain_race_setup_block = race_setup_defaults + 4\n"
    "\t.globl g_gtmain_distance_checkpoint_enable\ng_gtmain_distance_checkpoint_enable = race_setup_defaults + 5\n"
    "\t.globl g_gtmain_race_assist_option\ng_gtmain_race_assist_option = race_setup_defaults + 6\n"
    "\t.globl g_gtmain_ai_assist_cfg_table\ng_gtmain_ai_assist_cfg_table = race_setup_defaults + 48\n"
    "\t.globl g_gtmain_ai_steer_gain_index\ng_gtmain_ai_steer_gain_index = race_setup_defaults + 55\n");

unsigned char g_gtmain_front_tire_grip_mult[4] = { 100, 100, 100, 100 };
