#ifndef MCFILE_H
#define MCFILE_H

struct mc_file {
    char *buf;
    int blocks;
    char mode; /* 0 game data, 1 replay, 2 setting */
    char is_load;
    char *filename;
    char title[64];
    char after_title_gap[2];
    short replay_size;
    char before_replay_op_gap[4];
    char replay_op;
    char exec_mode;
    char mode_detail;
    char course;
    short car_id;
    short after_car_id_align;
    int best_time;
    char run_mode;
    char before_draw_func_gap[0x4AC - 0x65];
    int draw_func;
};

#endif
