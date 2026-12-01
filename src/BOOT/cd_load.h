#ifndef CD_LOAD_H
#define CD_LOAD_H

/* A file read from CD into memory; state is one of CD_LOAD_*. */
struct CdLoadReq {
    char *filename;
    void *dst;
    unsigned int sector_off;
    unsigned int max_size;
    short state;
    short status;
};

#define CD_LOAD_SEARCH 0
#define CD_LOAD_READ 1
#define CD_LOAD_DONE 2

extern struct CdLoadReq g_boot_cd_load_req;

void cd_load_start(char *filename, void *dst, unsigned int sector_off, unsigned int max_size);
int cd_load_poll(void);

#endif
