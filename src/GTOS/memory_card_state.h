#ifndef GTOS_MEMORY_CARD_STATE_H
#define GTOS_MEMORY_CARD_STATE_H

/* One entry of a card's directory as mc_list_files lists it. */
struct McDirEntry {
    char name[20];
    int attr;
    int size;
    char pad[12];
};

/* One memory-card save or load: its file, its card buffer and, for a replay, which one;
   then the card's directory and the memory-card screen's state. */
struct MemoryCardState {
    char *buf;
    int blocks;
    char mode; /* 0 game, 1 replay, 2 setting */
    char is_load;
    const char *filename;
    char title[64];
    char has_existing_file;
    char before_replay_size_align;
    short replay_size_or_slot;
    short save_progress; /* -1 until the file is written, then sectors written - 1 */
    short replay_index;
    char replay_op;
    char exec_mode;
    char mode_detail;
    unsigned char course;
    short car_id;
    char after_car_id_align[2];
    int time;
    unsigned char run_mode;
    char after_run_mode_align[3];
    struct McDirEntry entries[15];
    short num_files;
    short free_blocks;
    char dirent_buf[0x1e0];
    char state;
    char wait_cnt;
    char port;
    char status;
    char **help_msgs;
    int draw_func;
};

extern char g_gtos_eu_mc_save_area[];
extern struct MemoryCardState g_gtos_eu_mc_op_state;
extern struct MemoryCardState gtos_mc_op_state;
extern int g_gtos_eu_vsync_callback_ptr;

#endif
