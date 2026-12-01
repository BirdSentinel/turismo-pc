extern unsigned short g_gtos_mc_poll_state;
int mc_open_file_gtos(int, int);
long lseek();
void mc_event_consume(int);
long read();

int mc_io_read_start(int a0, int a1, int a2, int a3)
{
    int r = 0;
    int fd = mc_open_file_gtos(a0, 0x8001);
    if (fd != -1) {
        if (a2 != 0) {
            lseek(fd, a2 << 7, 0);
        }
        mc_event_consume(0);
        read(fd, a1, a3 << 7);
        r = 6;
    }
    return (g_gtos_mc_poll_state = r);
}
