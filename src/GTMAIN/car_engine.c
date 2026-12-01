extern int g_gtmain_car_engine_inst_ptrs;
extern int g_gtmain_car_engine_inst_ptr_1;
void engine_reverb_on();
void engine_sound_init();

void init_car_engine(int car, int bank)
{
    int eng0;
    int off;
    int inst;
    int eng1;
    /* kept: the plain form compiles differently; cause not established */
    int unused[2];

    eng0 = car + 0x848;
    off = bank << 2;
    inst = *(int *)((int)&g_gtmain_car_engine_inst_ptrs + off);
    eng1 = car + 0x870;
    engine_sound_init(eng0, inst, 0, 0);
    engine_reverb_on(eng0);
    engine_sound_init(eng1, *(int *)((int)&g_gtmain_car_engine_inst_ptr_1 + off), 0, 0);
    engine_reverb_on(eng1);
}
