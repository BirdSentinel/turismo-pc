#include <sys/types.h>
#include <libapi.h>

unsigned short g_gtos_mc_active_port = 0;
unsigned short g_gtos_mc_poll_state = 0;
unsigned short g_mc_port_state = 3;
static unsigned short g_gtos_mc_dir_loaded = 0;
static unsigned short g_gtos_mc_last_events = 0;
int mc_slot_to_chan();

void mc_select_slot(int slot)
{
    *(short *)&g_gtos_mc_active_port = (short)mc_slot_to_chan(slot);
    *(short *)&g_gtos_mc_dir_loaded = 0;
}

void crt_sprintf_gtos_alias(char *, char *, ...);

char *mc_format_path_gtos(char *a0, char *a1)
{
    int v = g_gtos_mc_active_port;
    crt_sprintf_gtos_alias(a0, "bu%d%d:%s", (v >> 4) & 1, v & 3, a1);
    return a0;
}

extern int g_gtos_mc_open_fd;

int mc_open_file_gtos(int filename, int flags)
{
    int v1;
    int file_path[8];

    mc_format_path_gtos((int)&file_path, filename);
    v1 = open((int)&file_path, flags);
    g_gtos_mc_open_fd = v1;
    return v1;
}

int mc_close_file(void)
{
    close(g_gtos_mc_open_fd);
    return 0;
}

int mc_close_file();
int mc_event_consume();
int mc_event_decode();

static int mc_io_step_inner(void)
{
    int raw_events;
    int state;
    int events;
    int status;

    raw_events = mc_event_consume(0);
    state = g_gtos_mc_poll_state;
    events = raw_events & 0xffff;
    g_gtos_mc_last_events = raw_events;
    switch (state) {
    case 1:
    case 3:
    case 6:
    case 8:
        status = mc_event_decode(events & 0xf0);
        break;
    case 2:
    case 4:
    case 5:
    case 7:
    case 9:
    case 10:
        status = mc_event_decode(events & 0xf);
        break;
    case 0:
        _card_info(g_gtos_mc_active_port);
        state = 1;
    default:
        status = 0;
        break;
    }
    if (status != 0) {
        if (state == 6 || state == 8) {
            state = mc_close_file();
        }
    }
    switch (status) {
    case 0:
        break;
    case 1:
        if (state != 3) {
            if (g_gtos_mc_dir_loaded == 0) {
                _card_load(g_gtos_mc_active_port);
                state = 3;
            } else {
                state = 0;
            }
        } else {
            g_gtos_mc_dir_loaded = 1;
            state = 0;
        }
        break;
    case 4:
        if (state == 1) {
            g_gtos_mc_dir_loaded = 0;
            _card_clear(g_gtos_mc_active_port);
            state = 2;
        } else {
            state = 0;
            status = 5;
        }
        break;
    case 3:
    default:
        state = 0;
        break;
    }
    g_gtos_mc_poll_state = state;
    g_mc_port_state = status;
    return state;
}

static int mc_io_step_inner();

int mc_io_poll(void)
{
    int v1;
    unsigned int v2;

    v1 = mc_io_step_inner();
    v2 = *(unsigned short *)&g_mc_port_state;
    if (v1 == 3 && v2 == 1) {
        v1 = mc_io_step_inner();
    }
    return v1;
}

extern int g_gtos_mc_busy_vsync_cb;
int mc_io_poll();
int VSync();

int mc_io_wait(void)
{
    int v1;

    for (;;) {
        if (mc_io_poll() != 0) {
            v1 = g_gtos_mc_busy_vsync_cb;
            if (v1 != 0) {
                ((int (*)())v1)();
            }
            VSync(0);
            continue;
        }
        break;
    }
    return *(unsigned short *)&g_mc_port_state;
}

static const char k_gtos_mc_format_empty_name[] = "";

int mc_io_format_start(void)
{
    int v1;
    int dev_path[8];

    mc_event_consume(0);
    v1 = mc_format_path_gtos((int)&dev_path, (int)k_gtos_mc_format_empty_name);
    format(v1);
    *(short *)&g_gtos_mc_poll_state = 5;
    return 5;
}

int mc_io_erase_start(int filename)
{
    int v1;
    int file_path[8];

    mc_event_consume(0);
    v1 = mc_format_path_gtos((int)&file_path, filename);
    erase(v1);
    *(short *)&g_gtos_mc_poll_state = 4;
    return 4;
}

static int mc_io_rename_start(int old_name, int new_name)
{
    int v1;
    int v2;
    int old_path[8];
    int new_path[8];

    mc_event_consume(0);
    v1 = mc_format_path_gtos((int)&old_path, old_name);
    v2 = mc_format_path_gtos((int)&new_path, new_name);
    rename(v1, v2);
    *(short *)&g_gtos_mc_poll_state = 7;
    return 7;
}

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

int mc_io_raw_read_start(long block, unsigned char *buf)
{
    g_gtos_mc_poll_state = 9;
    return _card_read(g_gtos_mc_active_port, block, buf);
}

extern unsigned short g_gtos_mc_poll_state;
int mc_open_file_gtos(int, int);
int mc_event_consume();

int mc_io_write_start(int a0, int a1, int a2, int a3)
{
    int r = 0;
    int fd = mc_open_file_gtos(a0, 0x8002);
    if (fd != -1) {
        if (a2 != 0) {
            lseek(fd, a2 << 7, 0);
        }
        mc_event_consume(0);
        write(fd, a1, a3 << 7);
        r = 8;
    }
    return (g_gtos_mc_poll_state = r);
}

int mc_io_raw_write_start(long block, unsigned char *buf)
{
    g_gtos_mc_poll_state = 10;
    return _card_write(g_gtos_mc_active_port, block, buf);
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm(
    "\t.globl\tg_gtos_mc_async_status_west\ng_gtos_mc_async_status_west = g_mc_port_state\n"
);
#endif
