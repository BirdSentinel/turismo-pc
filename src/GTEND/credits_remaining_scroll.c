extern int g_gtend_credits_total_height;
extern int credits_scroll;

int credits_remaining_scroll(void)
{
    int cur = credits_scroll - 240;
    int v = g_gtend_credits_total_height - cur;

    if (v < 0) {
        v = 0;
    }
    return v;
}
