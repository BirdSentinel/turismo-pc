#ifndef GTMENU_MC_REQUEST_H
#define GTMENU_MC_REQUEST_H

/* The request occupies three halfwords in the screen state. */
typedef struct {
    short channel;
    short state;
    short status;
} MemoryCardRequest;

enum {
    MC_REQUEST_IDLE,
    MC_REQUEST_CHECK,
    MC_REQUEST_WAIT_CHECK,
    MC_REQUEST_WAIT_READ,
    MC_REQUEST_WAIT_WRITE
};

void mc_request_init(void *req);
void mc_request_clear_state(void *req);
void mc_request_queue_check(void *req, int channel);
int mc_request_poll(void *req);
int mc_file_exists(void *req, const char *name);
int mc_request_read(MemoryCardRequest *mc, const char *name, void *buf, int blocks);
int mc_request_write(MemoryCardRequest *mc, const char *name, void *buf, int blocks);
void mc_request_finish(void *req);

#endif
