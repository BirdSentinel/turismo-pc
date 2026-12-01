extern int cd_pending_cmd;
int cd_is_idle(void)
{
    return (unsigned char)(*(unsigned char *)&cd_pending_cmd == 0);
}
