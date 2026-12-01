struct CarInputPhysState {
    unsigned char lead_padding[0x10];
    unsigned short f10;
    unsigned short f12;
    unsigned short f14;
    unsigned short f16;
    unsigned short f18;
    unsigned char before_gear_padding[6];
    unsigned char f20;
};
struct AiAssistConfig {
    unsigned char f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, fa;
};
extern struct AiAssistConfig g_gtmain_ai_assist_cfg_table[];
void car_apply_player_input(struct CarInputPhysState *, int, int *, int);
void car_apply_abs(struct CarInputPhysState *);
void car_apply_tcs(struct CarInputPhysState *);

void car_update_player_controls(struct CarInputPhysState *a0, int a1, int a2)
{
    car_apply_player_input(a0, a1, (int *)0x1f8001fc + a2, a2);
    a0->f12 = a0->f10;
    a0->f16 = a0->f14;
    a0->f18 = a0->f14;
    if (g_gtmain_ai_assist_cfg_table[a2].f6 != 0) {
        car_apply_abs(a0);
    }
    if (a0->f20 == 0 || g_gtmain_ai_assist_cfg_table[a2].f5 != 0) {
        car_apply_tcs(a0);
    }
}
