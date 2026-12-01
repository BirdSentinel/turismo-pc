extern signed char g_gtos_carcade_stream_busy;
void cd_read_stop();

void carcade_abort_read(void)
{
    cd_read_stop();
    g_gtos_carcade_stream_busy = 0;
}
