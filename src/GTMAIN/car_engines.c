extern int g_gtmain_car_engine_inst_ptrs;
void engine_reverb_on();
void engine_sound_init();
void engine_sound_stop();

static void init_ai_car_engine(int car)
{
    int *banks = &g_gtmain_car_engine_inst_ptrs;
    int eng0 = car + 0x848;
    int eng1 = car + 0x870;

    engine_sound_init(eng0, banks[0], 0, 0);
    engine_reverb_on(eng0);
    engine_sound_stop(eng0);
    engine_sound_init(eng1, banks[2], 0, 0);
    engine_reverb_on(eng1);
}

void for_each_car();
void init_player1_engine();
void init_player2_engine();

void init_car_engines(void)
{
    for_each_car(init_player1_engine, init_player2_engine, init_ai_car_engine);
}
