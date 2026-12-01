extern char g_gtend_disp[];

struct EndState {
    unsigned char leading[248];
    int buffer;
    int otherBuffer;
    int flag;
};
int disp_set_mask(int);
void disp_apply_envs(void);
void disp_wait_vsync(void);
void DrawSync(int);

void disp_swap_buffers(int mode)
{
    struct EndState *state = (struct EndState *)g_gtend_disp;
    int other = state->otherBuffer;
    int current = state->buffer;

    state->buffer = other;
    state->otherBuffer = current;
    switch (mode) {
    case 2:
        DrawSync(0);
        /* fall through */
    case 1:
        disp_wait_vsync();
        break;
    }
    disp_apply_envs();
    if (state->flag == 0)
        disp_set_mask(1);
}
