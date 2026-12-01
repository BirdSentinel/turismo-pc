extern int fade_frame;

int fade_done(void)
{
    return fade_frame >= 36;
}
