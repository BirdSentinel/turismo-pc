struct E52 {
    char pad[40];
    unsigned short next;
    char tail_padding[10];
};
struct Sub {
    struct E52 items[64];
    char pad[8];
    short tbl[1024];
};
int mc_replay_get_block(char *a0, int a1, int a2)
{
    struct Sub *p = (struct Sub *)(a0 + 512);
    int cur = p->items[a1].next;
    int i;
    for (i = 0; i < a2; i++) {
        cur = p->tbl[cur];
        if (cur == -1) {
            return -1;
        }
    }
    return cur;
}
asm("\t.globl\treplay_fat_nth_sector\nreplay_fat_nth_sector = mc_replay_get_block\n");
