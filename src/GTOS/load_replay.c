extern char *g_gtos_replay_header_ptr;
extern char *g_gtos_replay_card_buf_ptr;
unsigned int calc_edc(const unsigned char *, unsigned int);
#ifndef GTOS_REPLAY_JOINED
int printf();
#endif
void load_as_ghost(char *, int);
void load_as_replay(char *, int);

int load_replay(int file, int index, int as_ghost)
{
    char *entry = g_gtos_replay_header_ptr + index * 52;
    char *data = g_gtos_replay_card_buf_ptr + 6016;
    int size = *(unsigned short *)(entry + 42) * 128;
    int edc = *(int *)(entry + 56);

    if (edc != calc_edc(data, size)) {
        printf("    edc error.\n");
        return -1;
    }
    printf("    edc <%d>\n", edc);
    if (as_ghost != 0) {
        printf("load replay as ------------- Ghost\n");
        load_as_ghost(data, size);
    } else {
        printf("load replay as ------------- Replay\n");
        load_as_replay(data, size);
    }
    return 0;
}
