void menu_play_sfx_gtmain(int);
void mc_enter_state(int);

static int mc_handle_choice_transition(int a0, int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (a0 == -2) {
        menu_play_sfx_gtmain(a2);
        mc_enter_state(a1);
    } else if (a0 != -1) {
        if (a0 == 0) {
            menu_play_sfx_gtmain(a4);
            if (a3 < 0) {
                return -1;
            }
            mc_enter_state(a3);
        } else {
            menu_play_sfx_gtmain(a6);
            if (a5 < 0) {
                return -1;
            }
            mc_enter_state(a5);
        }
    }
    return 0;
}
asm("\t.globl\tmc_handle_prompt_answer\nmc_handle_prompt_answer = mc_handle_choice_transition\n");
