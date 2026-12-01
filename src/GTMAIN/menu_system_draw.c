extern char kanji_enabled;
extern int g_gtmain_menu_runner_ptr;
void kanji_cache_init();
int menu_draw_screen();

void menu_system_draw(void)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int v17;
    int v18;
    int v19;
    int v20;
    int v21;

    v1 = kanji_enabled;
    v2 = *(int *)(char *)&g_gtmain_menu_runner_ptr;
    if (v1 != 0) {
        kanji_cache_init();
    }
    v3 = *(char *)(v2 + 0x103);
    switch (v3) {
    case 0:
        v4 = *(int *)(char *)&g_gtmain_menu_runner_ptr;
        v5 = 0;
        v6 = 0;
        v9 = 0;
        menu_draw_screen(v4, v5, v6, v9);
        return;
    case 3:
        v7 = (int)(char *)&g_gtmain_menu_runner_ptr;
        v8 = *(short *)(v2 + 0x108);
        menu_draw_screen(*(int *)v7, 0, 0 - v8, 0);
        v5 = 0;
        v9 = 1;
        v10 = *(short *)(v2 + 0x10c);
        v11 = *(short *)(v2 + 0x108);
        v4 = *(int *)v7;
        v6 = v10 - v11;
        menu_draw_screen(v4, v5, v6, v9);
        return;
    case 4:
        v12 = (int)(char *)&g_gtmain_menu_runner_ptr;
        v13 = *(short *)(v2 + 0x108);
        v14 = *(short *)(v2 + 0x10c);
        menu_draw_screen(*(int *)v12, 0, v13 - v14, 1);
        v4 = *(int *)v12;
        v6 = *(short *)(v2 + 0x108);
        v5 = 0;
        v9 = 0;
        menu_draw_screen(v4, v5, v6, v9);
        return;
    case 1:
        v15 = (int)(char *)&g_gtmain_menu_runner_ptr;
        v16 = *(short *)(v2 + 0x106);
        menu_draw_screen(*(int *)v15, 0 - v16, 0, 0);
        v6 = 0;
        v9 = 1;
        v17 = *(short *)(v2 + 0x10a);
        v18 = *(short *)(v2 + 0x106);
        v4 = *(int *)v15;
        v5 = v17 - v18;
        menu_draw_screen(v4, v5, v6, v9);
        return;
    case 2:
        v19 = (int)(char *)&g_gtmain_menu_runner_ptr;
        v20 = *(short *)(v2 + 0x106);
        v21 = *(short *)(v2 + 0x10a);
        menu_draw_screen(*(int *)v19, v20 - v21, 0, 1);
        v6 = 0;
        v4 = *(int *)v19;
        v5 = *(short *)(v2 + 0x106);
        v9 = 0;
        menu_draw_screen(v4, v5, v6, v9);
        return;
    default:
        return;
    }
}
