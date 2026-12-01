#ifdef VERSION_US
#define SAVE_LOAD_RETURN_TO_MENU save_load_return_to_menu_us
#else
#define SAVE_LOAD_RETURN_TO_MENU save_load_return_to_menu
#endif
#include "mc_request.h"
#include "save_load_state.h"

typedef struct {
    int top_left, bottom_right;
} SaveLoadBoxHalf;

typedef struct {
    SaveLoadBoxHalf lo;
    SaveLoadBoxHalf hi;
} SaveLoadBoxPair;

typedef struct {
    char *name;
    SaveLoadBoxPair *rect;
} SaveLoadPageEntry;

extern const char load_htm[];
extern const char save_htm[];
extern const char load_confirm_htm[];
extern const char save_confirm_htm[];
extern const char save_overwrite_htm[];
extern const char load_loading_htm[];
extern const char save_saving_htm[];
extern const char save_complete_htm[];
extern const char save_formatting_htm[];
extern const char load_nocard_htm[];
extern const char save_nocard_htm[];
extern const char load_cardbreak_htm[];
extern const char save_cardbreak_htm[];
extern const char load_format_htm[];
extern const char save_format_htm[];
extern const char load_error_htm[];
extern const char save_error_htm[];
extern const char save_full_htm[];
extern const char save_formaterror_htm[];
extern const char load_notfound_htm[];
extern SaveLoadBoxPair g_mc_rect_0;
extern SaveLoadBoxPair g_mc_rect_1;
extern SaveLoadBoxPair g_mc_rect_2;
#if defined(VERSION_US) || defined(VERSION_EU)
extern SaveLoadBoxPair g_mc_rect_3;
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
SaveLoadPageEntry k_gtmenu_west_load_page_entries[13] = {
    { (char *)load_htm, &g_mc_rect_0 },
    { (char *)load_confirm_htm, &g_mc_rect_1 },
    { (char *)save_overwrite_htm, &g_mc_rect_2 },
    { (char *)load_loading_htm, &g_mc_rect_1 },
    { (char *)save_complete_htm, &g_mc_rect_1 },
    { (char *)save_formatting_htm, &g_mc_rect_0 },
    { (char *)load_nocard_htm, &g_mc_rect_0 },
    { (char *)load_cardbreak_htm, &g_mc_rect_1 },
    { (char *)load_format_htm, &g_mc_rect_3 },
    { (char *)load_error_htm, &g_mc_rect_1 },
    { (char *)save_full_htm, &g_mc_rect_1 },
    { (char *)save_formaterror_htm, &g_mc_rect_0 },
    { (char *)load_notfound_htm, &g_mc_rect_1 },
};
SaveLoadPageEntry k_gtmenu_west_save_page_entries[13] = {
    { (char *)save_htm, &g_mc_rect_0 },
    { (char *)save_confirm_htm, &g_mc_rect_1 },
    { (char *)save_overwrite_htm, &g_mc_rect_2 },
    { (char *)save_saving_htm, &g_mc_rect_1 },
    { (char *)save_complete_htm, &g_mc_rect_1 },
    { (char *)save_formatting_htm, &g_mc_rect_0 },
    { (char *)save_nocard_htm, &g_mc_rect_0 },
    { (char *)save_cardbreak_htm, &g_mc_rect_1 },
    { (char *)save_format_htm, &g_mc_rect_1 },
    { (char *)save_error_htm, &g_mc_rect_1 },
    { (char *)save_full_htm, &g_mc_rect_1 },
    { (char *)save_formaterror_htm, &g_mc_rect_0 },
    { (char *)load_notfound_htm, &g_mc_rect_1 },
};
struct SaveLoadPulseState {
    unsigned char step;
    unsigned char level;
    short direction;
};
struct SaveLoadPulseState g_gtmenu_west_mc_pulse_state = { 5, 100, -1 };
asm("\t.globl\tg_gtmenu_saveload_pulse_state\ng_gtmenu_saveload_pulse_state = g_gtmenu_west_mc_pulse_state\n"
    "\t.globl\tg_gtmenu_saveload_pulse_phase\ng_gtmenu_saveload_pulse_phase = g_gtmenu_west_mc_pulse_state + 1\n");
#else
SaveLoadPageEntry g_gtmenu_mc_load_pages_jp[13] = {
    { (char *)load_htm, &g_mc_rect_0 },
    { (char *)load_confirm_htm, &g_mc_rect_1 },
    { (char *)save_overwrite_htm, &g_mc_rect_2 },
    { (char *)load_loading_htm, &g_mc_rect_1 },
    { (char *)save_complete_htm, &g_mc_rect_1 },
    { (char *)save_formatting_htm, &g_mc_rect_0 },
    { (char *)load_nocard_htm, &g_mc_rect_0 },
    { (char *)load_cardbreak_htm, &g_mc_rect_1 },
    { (char *)load_format_htm, &g_mc_rect_1 },
    { (char *)load_error_htm, &g_mc_rect_1 },
    { (char *)save_full_htm, &g_mc_rect_1 },
    { (char *)save_formaterror_htm, &g_mc_rect_0 },
    { (char *)load_notfound_htm, &g_mc_rect_1 },
};
SaveLoadPageEntry g_gtmenu_mc_save_pages_jp[13] = {
    { (char *)save_htm, &g_mc_rect_0 },
    { (char *)save_confirm_htm, &g_mc_rect_1 },
    { (char *)save_overwrite_htm, &g_mc_rect_2 },
    { (char *)save_saving_htm, &g_mc_rect_1 },
    { (char *)save_complete_htm, &g_mc_rect_1 },
    { (char *)save_formatting_htm, &g_mc_rect_0 },
    { (char *)save_nocard_htm, &g_mc_rect_0 },
    { (char *)save_cardbreak_htm, &g_mc_rect_1 },
    { (char *)save_format_htm, &g_mc_rect_1 },
    { (char *)save_error_htm, &g_mc_rect_1 },
    { (char *)save_full_htm, &g_mc_rect_1 },
    { (char *)save_formaterror_htm, &g_mc_rect_0 },
    { (char *)load_notfound_htm, &g_mc_rect_1 },
};
struct SaveLoadPulseState {
    unsigned char step;
    unsigned char level;
    short direction;
    int tail_padding;
};
struct SaveLoadPulseState g_gtmenu_saveload_pulse_state = { 5, 100, -1, 0 };
asm("\t.globl\tg_gtmenu_saveload_pulse_phase\ng_gtmenu_saveload_pulse_phase = g_gtmenu_saveload_pulse_state + 1\n");
#endif
void load_menu_page(char *);
void load_menu_page(char *);
void menu_play_sfx_gtmenu(int);

int save_load_set_page_gtmenu(int page)
{
    SaveLoadPageEntry *tbl;

    g_gtmenu_saveload_state.page = page;
#if defined(VERSION_US) || defined(VERSION_EU)
    tbl = k_gtmenu_west_save_page_entries;
    if (g_gtmenu_saveload_state.mode == 0) {
        tbl = k_gtmenu_west_load_page_entries;
    }
#else
    tbl = g_gtmenu_mc_save_pages_jp;
    if (g_gtmenu_saveload_state.mode == 0) {
        tbl = g_gtmenu_mc_load_pages_jp;
    }
#endif
    tbl += page;
    *(SaveLoadBoxHalf *)g_gtmenu_saveload_state.box[0] = tbl->rect->lo;
    *(SaveLoadBoxHalf *)g_gtmenu_saveload_state.box[1] = tbl->rect->hi;
    g_gtmenu_saveload_state.wait = 4;
    g_gtmenu_saveload_state.ok_sound = 5;
    g_gtmenu_saveload_state.cursor = 0;
    g_gtmenu_saveload_state.cancel_sound = 3;
#if defined(VERSION_US) || defined(VERSION_EU)
    load_menu_page(tbl->name);
    if (page == 2) {
        menu_play_sfx_gtmenu(6);
    }
#else
    if (page == 2) {
        g_gtmenu_saveload_state.ok_sound = 6;
    }
    load_menu_page(tbl->name);
#endif
}

int save_load_goto_slot_select(void)
{
    return save_load_set_page_gtmenu(0);
}

static int save_load_goto_error(void)
{
    return save_load_set_page_gtmenu(9);
}

struct SaveLoadCursorView {
    short cursor;
    short mode;
    short page;
    short slot;
    char card_request[4];
};

extern struct SaveLoadCursorView g_gtmenu_saveload_cursor;
extern int g_gtmenu_saveload_mode;

void save_load_handle_card_status_gtmenu(int card_status, int next_page, int next_cursor)
{
    switch (card_status) {
    case 3:
        next_page = 6;
        next_cursor = (*(short *)&g_gtmenu_saveload_mode == 1);
        break;
    case 2:
        next_page = 7;
        next_cursor = 0;
        break;
    case 5:
        next_page = 8;
        next_cursor = (*(short *)&g_gtmenu_saveload_mode == 1);
        break;
    }
    save_load_set_page_gtmenu(next_page);
    *(short *)&g_gtmenu_saveload_cursor = next_cursor;
}

typedef struct {
    short channel;
    short state;
    short status;
    short ready_flag;
    short checking;
} SaveLoadCardRequestView;

extern SaveLoadCardRequestView g_gtmenu_saveload_mc_req;

void save_load_poll_card_gtmenu(void)
{
    if (mc_request_poll(&g_gtmenu_saveload_mc_req) == 3) {
        g_gtmenu_saveload_mc_req.checking = 1;
        g_gtmenu_saveload_mc_req.ready_flag = 1;
    }
}

struct SaveLoadCardStatusView {
    short status;
    short pending_flag;
    short checking;
};

extern struct SaveLoadCardStatusView g_gtmenu_saveload_mc_status;

int save_load_check_card_inserted(void)
{
    int card_status;
    int inserted;

    card_status = *(short *)&g_gtmenu_saveload_mc_status;
    if (card_status == 1 || card_status == 5) {
        save_load_set_page_gtmenu(0);
        inserted = 1;
    } else {
        inserted = 0;
    }
    return inserted;
}

extern int g_gtmenu_saveload_page;
void save_load_handle_card_status_gtmenu();

int save_load_check_card_ready(void)
{
    int card_status;

    g_gtmenu_saveload_mc_status.pending_flag = 0;
    card_status = g_gtmenu_saveload_mc_status.status;
    if (card_status != 0) {
        g_gtmenu_saveload_mc_status.checking = 0;
    }
    switch (card_status) {
    case 0:
        return g_gtmenu_saveload_mc_status.checking;
    case 5:
        if (*(short *)&g_gtmenu_saveload_page != 8) {
            g_gtmenu_saveload_mc_status.checking = 1;
            save_load_handle_card_status_gtmenu(card_status, 1, 0);
            break;
        }
    case 1:
        return 0;
    case 3:
        g_gtmenu_saveload_mc_status.checking = 1;
    case 2:
        save_load_handle_card_status_gtmenu(card_status, 1, 0);
        break;
    }
    return 1;
}

extern int g_gtmenu_saveload_buf_ptr;
extern int g_gtmenu_unlock_flags;
int game_day_get();
void save_state_reset();
#if defined(VERSION_US) || defined(VERSION_EU)
int sound_apply_volume_options();
#endif
void save_load_buffer();

static void save_load_apply_loaded_data(void)
{
#ifdef VERSION_US
    extern void apply_loaded_save_us();
    apply_loaded_save_us(g_gtmenu_saveload_buf_ptr + 0x200);
#else
    save_load_buffer(g_gtmenu_saveload_buf_ptr + 0x200);
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    sound_apply_volume_options();
#endif
    if (game_day_get() == 0) {
        save_state_reset();
        g_gtmenu_unlock_flags |= 0x10c40037;
    }
}

extern int g_gtmenu_mc_last_result;
extern int g_gtmenu_saveload_mode;
static int save_load_goto_error();
static void save_load_apply_loaded_data();
int SAVE_LOAD_RETURN_TO_MENU();
int save_checksum_ok();

extern char k_gtmenu_mc_save_icon_data[];
void save_pack_buffer();
unsigned short jis_to_sjis(unsigned short jis_code);
void * pslz_decompress();
#if defined(VERSION_US) || defined(VERSION_EU)
int crt_memset();
int strlen();

void save_load_build_save_data_west(void)
{
    const unsigned char *title = (const unsigned char *)"\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xe7\xa3\xe1\xa3\xed\xa3\xe5\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1";
    unsigned char *save = (unsigned char *)g_gtmenu_saveload_buf_ptr;
    const unsigned char *name = title;
    int i;
    int code;
    crt_memset(save, 0, 0xa000);
    *(short *)save = 0x4353;
    save[2] = 0x13;
    save[3] = 5;
    i = 0;
    while ((unsigned int)i < strlen(name)) {
        code = (title[i] << 8) | title[i + 1];
        code = jis_to_sjis(code & 0x7f7f);
        code &= 0xffff;
        (save + i)[4] = code >> 8;
        (save + i)[5] = code;
        i += 2;
    }
    pslz_decompress(save + 0x60, k_gtmenu_mc_save_icon_data, 0x1a0);
    save_pack_buffer(g_gtmenu_saveload_buf_ptr + 0x200);
}
#else

unsigned short jis_to_sjis(unsigned short);
void save_load_build_save_data(void)
{
    const unsigned char *title = (const unsigned char *)"\xa3\xc7\xa3\xd4\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf";
    
    unsigned char *save = (unsigned char *)g_gtmenu_saveload_buf_ptr;
    const unsigned char *name = title;
    int i;
    crt_memset(save, 0, 0xa000);
    *(short *)save = 0x4353;
    save[2] = 0x13;
    save[3] = 5;
    i = 0;
    while ((unsigned int)i < strlen(name)) {
        const unsigned char *src = title + i;
        int code = (unsigned short)jis_to_sjis(((src[0] << 8) | src[1]) & 0x7f7f);
        unsigned char *dest = save + i;
        i += 2;
        dest[4] = code >> 8;
        dest[5] = code;
    }
    pslz_decompress(save + 0x60, k_gtmenu_mc_save_icon_data, 0x1a0);
    save_pack_buffer(g_gtmenu_saveload_buf_ptr + 0x200);
}
#endif

void save_load_poll_transfer(void)
{
    unsigned short mc_result;
    int saveload_mode;

    mc_result = *(unsigned short *)&g_gtmenu_mc_last_result;
    if (mc_result != 0) {
        if (mc_result == 1) {
            saveload_mode = *(short *)&g_gtmenu_saveload_mode;
            if (saveload_mode == 0) {
                if (save_checksum_ok(g_gtmenu_saveload_buf_ptr + 0x200) == 0) {
                    save_load_set_page_gtmenu(9);
                } else {
                    save_load_apply_loaded_data();
                    SAVE_LOAD_RETURN_TO_MENU();
                }
            } else {
                save_load_set_page_gtmenu(4);
            }
        } else {
            save_load_goto_error();
        }
    }
}

extern int g_gtmenu_saveload_slot;
int mc_format_slot();

int save_load_format_card(void)
{
    int slot;
    int next_page;

    slot = *(short *)&g_gtmenu_saveload_slot;
    if (mc_format_slot(slot << 2) == 0) {
        next_page = 0xb;
    } else {
        next_page = 1;
    }
    return save_load_set_page_gtmenu(next_page);
}

extern char g_gtmenu_saveload_pulse_phase;
void menu_play_sfx_gtmenu(int);

void save_load_move_slot_gtmenu(int delta)
{
    int next_slot = *(short *)&g_gtmenu_saveload_slot + delta;
    if ((unsigned int)next_slot >= 2) {
        menu_play_sfx_gtmenu(6);
    } else {
        menu_play_sfx_gtmenu(0);
        *(short *)&g_gtmenu_saveload_slot = next_slot;
        g_gtmenu_saveload_pulse_phase = 100;
    }
}


#ifdef VERSION_US
void save_load_recheck_card_us(void)
#elif defined(VERSION_EU)
void save_load_start_check_eu(void)
#else
void save_load_start_check(void)
#endif
{
    short *mc = g_gtmenu_saveload_state.card;

    mc_request_finish(mc);
    mc_request_queue_check(mc, g_gtmenu_saveload_state.slot * 4);
    mc_request_poll(mc);
    g_gtmenu_saveload_state.checking = 1;
    save_load_set_page_gtmenu(1);
}

void save_load_handle_io_result_gtmenu(int io_result)
{
    int next_page;
    switch (io_result) {
    case 1:
        next_page = 12;
        break;
    case 2:
        next_page = 9;
        break;
    case 3:
        next_page = 10;
        break;
    default:
        next_page = 3;
        break;
    }
    save_load_set_page_gtmenu(next_page);
}

#ifdef VERSION_US
const char k_gtmenu_mc_save_filename[20] = "BASCUS-94194GT";
#elif defined(VERSION_EU)
const char k_gtmenu_mc_save_filename[20] = "BESCES-00984GT";
#else
const char k_gtmenu_mc_save_filename[20] = "BISCPS-10045GT";
#endif
int save_load_goto_slot_select();
void save_load_build_save_data_west();

void save_load_confirm_action(void)
{
    void *p;
    int buffer_ptr;

    p = g_gtmenu_saveload_cursor.card_request;
    buffer_ptr = g_gtmenu_saveload_buf_ptr;
    if (g_gtmenu_saveload_cursor.cursor == 0) {
        if (g_gtmenu_saveload_cursor.mode == 0) {
            save_load_handle_io_result_gtmenu(mc_request_read(p, k_gtmenu_mc_save_filename, buffer_ptr, 5));
        } else {
            save_load_build_save_data_west();
            if (g_gtmenu_saveload_cursor.page != 1 || mc_file_exists(p, k_gtmenu_mc_save_filename) == 0) {
                save_load_handle_io_result_gtmenu(mc_request_write(p, k_gtmenu_mc_save_filename, buffer_ptr, 5));
            } else {
                save_load_set_page_gtmenu(2);
                g_gtmenu_saveload_cursor.cursor = 1;
            }
        }
    } else {
        save_load_goto_slot_select();
    }
}

int save_load_retry_or_exit(void)
{
    int cursor;
    int result;

    cursor = *(short *)&g_gtmenu_saveload_cursor;
    if (cursor == 0) {
        result = save_load_goto_slot_select();
    } else {
        result = SAVE_LOAD_RETURN_TO_MENU();
    }
    return result;
}

int save_load_retry_or_exit();

int save_load_confirm_format(void)
{
    int saveload_mode;
    int result;
    int cursor;

    saveload_mode = *(short *)&g_gtmenu_saveload_mode;
    if (saveload_mode == 0) {
        result = save_load_retry_or_exit();
    } else {
        cursor = *(short *)&g_gtmenu_saveload_cursor;
        if (cursor == 0) {
            result = save_load_set_page_gtmenu(5);
        } else {
            result = save_load_goto_slot_select();
        }
    }
    return result;
}

void save_load_move_cursor_gtmenu(int delta)
{
    int next_cursor = *(short *)&g_gtmenu_saveload_cursor + delta;
    if ((unsigned int)next_cursor >= 2) {
        menu_play_sfx_gtmenu(6);
    } else {
        menu_play_sfx_gtmenu(0);
        *(short *)&g_gtmenu_saveload_cursor = next_cursor;
        g_gtmenu_saveload_pulse_phase = 100;
    }
}

typedef struct {
    int type;
    int data_lo;
    int data_hi;
    unsigned int btn;
} SaveLoadMenuEvent;

extern int g_gtmenu_saveload_ok_sfx;
extern short g_gtmenu_saveload_cancel_sfx;

void save_load_dispatch_choice_gtmenu(SaveLoadMenuEvent *evt, void (*on_move)(int), void (*on_ok)(void), void (*on_cancel)(void))
{
    if (evt->type != 24) {
        return;
    }
    if (evt->btn & 0x0080) {
        on_move(-1);
    } else if (evt->btn & 0x0020) {
        on_move(1);
    } else if (evt->btn & 0x9000) {
        menu_play_sfx_gtmenu(g_gtmenu_saveload_cancel_sfx);
        on_cancel();
    } else if (evt->btn & 0x6000) {
        menu_play_sfx_gtmenu(*(short *)&g_gtmenu_saveload_ok_sfx);
        on_ok();
    }
}

int save_load_wait_button(int event_ptr, int on_press)
{
    int result;
    int sfx_id;

    if (*(int *)event_ptr == 0x18) {
        result = *(int *)(event_ptr + 0xc) & 0xf000;
        if (result != 0) {
            sfx_id = *(short *)&g_gtmenu_saveload_ok_sfx;
            menu_play_sfx_gtmenu(sfx_id);
            result = ((int (*)())on_press)();
        }
    } else {
        result = 0x18;
    }
    return result;
}

#ifdef VERSION_US
int save_load_wait_exit_us(int event_ptr)
#else
int save_load_wait_exit(int event_ptr)
#endif
{
    return save_load_wait_button(event_ptr, (int)SAVE_LOAD_RETURN_TO_MENU);
}

int save_load_wait_slot_select(int event_ptr)
{
    return save_load_wait_button(event_ptr, (int)save_load_goto_slot_select);
}

#if defined(VERSION_US) || defined(VERSION_EU)
void save_load_update(SaveLoadMenuEvent *evt)
{
    if (g_gtmenu_saveload_state.wait != 0)
        return;

    switch (g_gtmenu_saveload_state.page) {
    case 0:
#ifdef VERSION_US
        save_load_dispatch_choice_gtmenu(evt, save_load_move_slot_gtmenu, save_load_recheck_card_us, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
#else
        save_load_dispatch_choice_gtmenu(evt, save_load_move_slot_gtmenu, save_load_start_check_eu, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
#endif
        break;
    case 1:
    case 2:
        if (!save_load_check_card_ready())
            save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, save_load_confirm_action, (void (*)(void))save_load_goto_slot_select);
        break;
    case 3:
        save_load_poll_transfer();
        break;
    case 4:
#ifdef VERSION_US
        save_load_wait_exit_us((int)evt);
#else
        save_load_wait_exit((int)evt);
#endif
        break;
    case 5:
        save_load_format_card();
        break;
    case 12:
        if (!save_load_check_card_ready())
            save_load_wait_slot_select((int)evt);
        break;
    case 6:
        if (!save_load_check_card_inserted())
            save_load_wait_slot_select((int)evt);
        break;
    case 10:
    case 11:
        save_load_wait_slot_select((int)evt);
        break;
    case 8:
        if (!save_load_check_card_ready())
            save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, (void (*)(void))save_load_confirm_format, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
        break;
    case 7:
    case 9:
        save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, (void (*)(void))save_load_retry_or_exit, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
        break;
    }
}
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
int SAVE_LOAD_RETURN_TO_MENU(void);

void save_load_update(SaveLoadMenuEvent *evt)
{
    if (g_gtmenu_saveload_state.wait != 0)
        return;

    switch (g_gtmenu_saveload_state.page) {
    case 0:
        save_load_dispatch_choice_gtmenu(evt, save_load_move_slot_gtmenu, save_load_start_check, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
        break;
    case 1:
    case 2:
        if (!save_load_check_card_ready())
            save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, save_load_confirm_action, (void (*)(void))save_load_goto_slot_select);
        break;
    case 3:
        save_load_poll_transfer();
        break;
    case 4:
        save_load_wait_exit((int)evt);
        break;
    case 5:
        save_load_format_card();
        break;
    case 12:
        if (!save_load_check_card_ready())
            save_load_wait_slot_select((int)evt);
        break;
    case 6:
        if (!save_load_check_card_inserted())
            save_load_wait_slot_select((int)evt);
        break;
    case 10:
    case 11:
        save_load_wait_slot_select((int)evt);
        break;
    case 8:
        if (!save_load_check_card_ready())
            save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, (void (*)(void))save_load_confirm_format, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
        break;
    case 7:
    case 9:
        save_load_dispatch_choice_gtmenu(evt, save_load_move_cursor_gtmenu, (void (*)(void))save_load_retry_or_exit, (void (*)(void))SAVE_LOAD_RETURN_TO_MENU);
        break;
    }
}
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tsave_load_build_save_data_west\nsave_load_build_save_data_west = save_load_build_save_data\n");
#endif
