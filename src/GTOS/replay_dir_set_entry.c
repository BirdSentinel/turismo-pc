/* Replay directory in the memory-card buffer: fills in the entry for one slot. */
struct ReplayDirEntry {
    char name[32];
    unsigned short first_block;
    unsigned short blocks;
    unsigned short car_id;
    unsigned char exec_mode;
    unsigned char mode_detail;
    unsigned char run_mode;
    unsigned char course;
    short after_course_reserved;
    int time;
    int checksum;
};

int crt_strcpy();

void replay_dir_set_entry(char *card_buf, int slot, int first_block, int blocks, char *name, int car_id, int run_mode,
                          int course, int time, int exec_mode, int mode_detail, int edc)
{
    char *dir = card_buf + 512;
    int off = slot * 52;
    struct ReplayDirEntry *entry = (struct ReplayDirEntry *)(dir + off + 8);

    entry->first_block = first_block;
    entry->blocks = blocks;
    entry->car_id = car_id;
    entry->run_mode = run_mode;
    entry->course = course;
    entry->time = time;
    entry->exec_mode = exec_mode;
    entry->mode_detail = mode_detail;
    entry->checksum = edc;
    crt_strcpy(dir + (off + 8), name);
}
