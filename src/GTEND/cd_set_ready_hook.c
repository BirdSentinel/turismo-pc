extern int cd_ready_hook;

int cd_set_ready_hook(int hook)
{
    int v1;

    v1 = cd_ready_hook;
    cd_ready_hook = hook;
    return v1;
}
