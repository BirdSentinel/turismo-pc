#include <sys/types.h>
#include <libapi.h>

int g_gtmain_pad_repeat_timing = 0x00000a1e;
#ifdef VERSION_EU
asm("\t.globl\tg_gtmain_eu_key_repeat_delay\ng_gtmain_eu_key_repeat_delay = g_gtmain_pad_repeat_timing\n"
    "\t.globl\tg_gtmain_eu_key_repeat_rate\ng_gtmain_eu_key_repeat_rate = g_gtmain_pad_repeat_timing + 1\n");
#endif
static unsigned short g_gtmain_mc_selected_port = 0;
static unsigned short g_gtmain_mc_state_machine = 0;
unsigned short g_gtmain_mc_last_status = 3;
static unsigned short g_gtmain_mc_card_loaded_flag = 0;
static unsigned short g_gtmain_mc_last_raw_events = 0;
static unsigned short g_gtmain_mc_state_pad_u16 = 0;
unsigned short k_gtmain_dualshock_act_align_0 = 0x0100;
static unsigned short k_gtmain_dualshock_act_align_1 = 0xffff;
static unsigned short k_gtmain_dualshock_act_align_2 = 0xffff;
static unsigned short k_gtmain_dualshock_act_align_pad = 0;
extern int g_gtmain_mc_open_fd;
extern int g_gtmain_mc_done_callback;
extern const char k_gtmain_mc_format_path_seed[];

int mc_port_to_channel();
void crt_sprintf_gtos_alias(char *, char *, int, int, char *);
int mc_read_event_flags();
int mc_decode_event_status();

void mc_select_port(int port)
{
    *(short *)&g_gtmain_mc_selected_port = (short)mc_port_to_channel(port);
    *(short *)&g_gtmain_mc_card_loaded_flag = 0;
}

static const char s_bu_fmt[16] = "bu%d%d:%s";

char *mc_format_path_gtmenu(char *a0, char *a1)
{
    int v = g_gtmain_mc_selected_port;
    crt_sprintf_gtos_alias(a0, (char *)s_bu_fmt, (v >> 4) & 1, v & 3, a1);
    return a0;
}

int mc_open_file_gtmenu(int filename, int open_flags)
{
    int v1;
    int path_buf[8];

    mc_format_path_gtmenu((char *)&path_buf, (char *)filename);
    v1 = open((int)&path_buf, open_flags);
    g_gtmain_mc_open_fd = v1;
    return v1;
}

int mc_close_file(void)
{
    close(g_gtmain_mc_open_fd);
    return 0;
}

static int mc_poll_state_gtmain(void)
{
    int raw_events;
    int state;
    int events;
    int status;

    raw_events = mc_read_event_flags(0);
    state = g_gtmain_mc_state_machine;
    events = raw_events & 0xffff;
    g_gtmain_mc_last_raw_events = raw_events;
    switch (state) {
    case 1:
    case 3:
    case 6:
    case 8:
        status = mc_decode_event_status(events & 0xf0);
        break;
    case 2:
    case 4:
    case 5:
    case 7:
    case 9:
    case 10:
        status = mc_decode_event_status(events & 0xf);
        break;
    case 0:
        _card_info(g_gtmain_mc_selected_port);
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
            if (g_gtmain_mc_card_loaded_flag == 0) {
                _card_load(g_gtmain_mc_selected_port);
                state = 3;
            } else {
                state = 0;
            }
        } else {
            g_gtmain_mc_card_loaded_flag = 1;
            state = 0;
        }
        break;
    case 4:
        if (state == 1) {
            g_gtmain_mc_card_loaded_flag = 0;
            _card_clear(g_gtmain_mc_selected_port);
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
    g_gtmain_mc_state_machine = state;
    g_gtmain_mc_last_status = status;
    return state;
}

int mc_step(void)
{
    int v1;
    unsigned int v2;

    v1 = mc_poll_state_gtmain();
    v2 = *(unsigned short *)&g_gtmain_mc_last_status;
    if (v1 == 3 && v2 == 1) {
        v1 = mc_poll_state_gtmain();
    }
    return v1;
}

int mc_wait(void)
{
    int v1;

    for (;;) {
        if (mc_step() != 0) {
            v1 = g_gtmain_mc_done_callback;
            if (v1 != 0) {
                ((int (*)())v1)();
            }
            VSync(0);
            continue;
        }
        break;
    }
    return *(unsigned short *)&g_gtmain_mc_last_status;
}

int mc_start_format(void)
{
    int v1;
    int path_buf[8];

    mc_read_event_flags(0);
    v1 = (int)mc_format_path_gtmenu((char *)&path_buf, (char *)k_gtmain_mc_format_path_seed);
    format(v1);
    *(short *)&g_gtmain_mc_state_machine = 5;
    return 5;
}

int mc_start_erase(int filename)
{
    int v1;
    int path_buf[8];

    mc_read_event_flags(0);
    v1 = (int)mc_format_path_gtmenu((char *)&path_buf, (char *)filename);
    erase(v1);
    *(short *)&g_gtmain_mc_state_machine = 4;
    return 4;
}

static int mc_start_rename(int old_name, int new_name)
{
    int v1;
    int v2;
    int old_path_buf[8];
    int new_path_buf[8];

    mc_read_event_flags(0);
    v1 = (int)mc_format_path_gtmenu((char *)&old_path_buf, (char *)old_name);
    v2 = (int)mc_format_path_gtmenu((char *)&new_path_buf, (char *)new_name);
    rename(v1, v2);
    *(short *)&g_gtmain_mc_state_machine = 7;
    return 7;
}

int mc_start_read(int a0, int a1, int a2, int a3)
{
    int r = 0;
    int fd = mc_open_file_gtmenu(a0, 0x8001);
    if (fd != -1) {
        if (a2 != 0) {
            lseek(fd, a2 << 7, 0);
        }
        mc_read_event_flags(0);
        read(fd, a1, a3 << 7);
        r = 6;
    }
    return (g_gtmain_mc_state_machine = r);
}

int mc_start_read_sector(long block, unsigned char *buf)
{
    g_gtmain_mc_state_machine = 9;
    return _card_read(g_gtmain_mc_selected_port, block, buf);
}

int mc_start_write(int a0, int a1, int a2, int a3)
{
    int r = 0;
    int fd = mc_open_file_gtmenu(a0, 0x8002);
    if (fd != -1) {
        if (a2 != 0) {
            lseek(fd, a2 << 7, 0);
        }
        mc_read_event_flags(0);
        write(fd, a1, a3 << 7);
        r = 8;
    }
    return (g_gtmain_mc_state_machine = r);
}

int mc_start_write_sector(long block, unsigned char *buf)
{
    g_gtmain_mc_state_machine = 10;
    return _card_write(g_gtmain_mc_selected_port, block, buf);
}
asm("\t.globl\tmc_select_slot\nmc_select_slot = mc_select_port\n");
asm("\t.globl\tmc_io_poll\nmc_io_poll = mc_step\n");
