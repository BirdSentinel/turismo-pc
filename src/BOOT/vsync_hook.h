#ifndef BOOT_VSYNC_HOOK_H
#define BOOT_VSYNC_HOOK_H

/* A VSync hook, kept in a list ordered by ascending prio. */
struct VSyncNode {
    struct VSyncNode *prev;
    struct VSyncNode *next;
    void (*fn)(void);
    unsigned int prio;
};

extern struct VSyncNode *g_boot_vsync_list_head;
/* Frames counted by vsync_dispatch since vsync_init. */
extern int g_boot_session_vsync_ticks;
extern int g_boot_global_vsync_ticks;

void vsync_dispatch(void);
void vsync_add_hook(struct VSyncNode *node);
void vsync_remove_hook(struct VSyncNode *node);

#endif
