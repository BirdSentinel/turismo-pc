struct ListItem {
    signed char f0;
    unsigned char f1;
    char pad[6];
};
extern signed char g_gtos_replay_delete_chord;
extern struct ListItem *g_gtos_replay_list_items;
extern char *k_gtos_replay_mc_action_table[][5];
#if defined(VERSION_US) || defined(VERSION_EU)
int kanji_string_width_west(int);
void draw_kanji_string_west(int, int, int, int);
#else
int kanji_string_width(char *);
void draw_kanji_string(int, int, int, char *);
#endif

void replay_item_prompt_draw(int a0, int a1, int a2, int a3, int a4)
{
    char *str;
    if ((a4 == 0) & (g_gtos_replay_delete_chord != 0)) {
        a4 = 1;
    }
    str = k_gtos_replay_mc_action_table[g_gtos_replay_list_items[a3].f1][a4];
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_kanji_string_west(a0, a1 - (kanji_string_width_west((int)str) >> 1), a2, (int)str);
#else
    draw_kanji_string(a0, a1 - (kanji_string_width(str) >> 1), a2, str);
#endif
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_tune_empty[];
extern char g_rpl_mc_str_0[], g_rpl_mc_str_1[], g_rpl_mc_str_2[], g_rpl_mc_str_3[], g_rpl_mc_str_4[], g_rpl_mc_str_5[], g_rpl_mc_str_6[], g_rpl_mc_str_7[], g_rpl_mc_str_8[];

char g_gtos_replay_list_menu_state[16] = { 0, 0, 0, 4, 0, 0, 0, 0, 0, 36, 4, 1, 0, 0, 0, 0 };
asm("\t.globl\tg_gtos_replay_list_menu_cursor\ng_gtos_replay_list_menu_cursor = g_gtos_replay_list_menu_state + 1\n");

char *k_gtos_replay_mc_action_table[6][5] = {
    { (char *)g_rpl_mc_str_0, (char *)g_rpl_mc_str_1, (char *)g_rpl_mc_str_2, (char *)g_rpl_mc_str_3, (char *)g_rpl_mc_str_3 },
    { (char *)g_rpl_mc_str_4, (char *)g_rpl_mc_str_1, (char *)g_rpl_mc_str_2, g_tune_empty, (char *)g_rpl_mc_str_5 },
    { (char *)g_rpl_mc_str_6, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_rpl_mc_str_4, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7 },
    { (char *)g_rpl_mc_str_8, (char *)g_rpl_mc_str_8, (char *)g_rpl_mc_str_8, g_tune_empty, g_tune_empty },
};
#endif
