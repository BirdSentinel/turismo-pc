extern int g_gtos_arcade_exit_action;
void arcade_xa_start();

int arcade_top_return(void)
{
    int v1;

    v1 = *(char *)&g_gtos_arcade_exit_action;
    if (v1 != 0 && v1 >= 0) {
        if ((unsigned char)(v1 < 3) != 0) {
        arcade_xa_start();
    }
    }
    return -1;
}
