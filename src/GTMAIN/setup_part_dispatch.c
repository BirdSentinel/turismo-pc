struct SetupPartSyncEntry {
    short f0;
    short pad;
    void *f4;
    void *f8;
};

extern int setup_load_suspension();
extern int setup_apply_suspension();
#if defined(VERSION_US) || defined(VERSION_EU)
extern int setup_load_front_stabilizer_west();
#else
extern int setup_load_front_stabilizer();
#endif
extern int setup_load_rear_stabilizer();
extern int setup_apply_front_stabilizer();
extern int setup_apply_rear_stabilizer();
extern int setup_load_brake();
extern int setup_apply_brake();
extern int setup_load_turbo();
extern int setup_apply_turbo();
extern int setup_load_gear_ratios();
extern int setup_apply_gear_ratios();
extern int setup_load_aero();
extern int setup_apply_aero();
struct SetupPartSyncEntry k_gtmain_setup_part_sync_table[8] = {
    { 33, 0, (void *)&setup_load_suspension, (void *)&setup_apply_suspension },
#if defined(VERSION_US) || defined(VERSION_EU)
    { 31, 0, (void *)&setup_load_front_stabilizer_west, (void *)&setup_apply_front_stabilizer },
    { 32, 0, (void *)&setup_load_rear_stabilizer, (void *)&setup_apply_rear_stabilizer },
#else
    { 31, 0, (void *)&setup_load_front_stabilizer, (void *)&setup_apply_front_stabilizer },
    { 32, 0, (void *)&setup_load_rear_stabilizer, (void *)&setup_apply_rear_stabilizer },
#endif
    { 17, 0, (void *)&setup_load_brake, (void *)&setup_apply_brake },
    { 35, 0, (void *)&setup_load_turbo, (void *)&setup_apply_turbo },
    { 23, 0, (void *)&setup_load_gear_ratios, (void *)&setup_apply_gear_ratios },
    { 30, 0, (void *)&setup_load_aero, (void *)&setup_apply_aero },
    { -1, 0, (void *)&setup_load_aero, (void *)&setup_apply_aero },
};
extern short g_gtmain_tune_active_part_id;
void setup_invoke_handler(void *);

void setup_load_all_pages(void)
{
    struct SetupPartSyncEntry *p = k_gtmain_setup_part_sync_table;
    for (;;) {
        int id = p->f0;
        if (id < 0) {
            break;
        }
        g_gtmain_tune_active_part_id = id;
        setup_invoke_handler(p->f4);
        p++;
    }
}

extern struct SetupPartSyncEntry k_gtmain_setup_part_sync_table[];
void printf(char *);

void setup_apply_part_defaults(int a0)
{
    struct SetupPartSyncEntry *p = k_gtmain_setup_part_sync_table;
    for (;;) {
        int id = p->f0;
        if (id < 0) {
            break;
        }
        g_gtmain_tune_active_part_id = a0;
        if (a0 == id) {
            setup_invoke_handler(p->f8);
        }
        p++;
    }
    printf("status change ok.\n\n");
}
