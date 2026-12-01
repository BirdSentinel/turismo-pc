/* A tab bar's highlight animation, stepped once per frame. */
struct TabBar {
    char before_animating_padding[14];
    signed char animating;
    unsigned char anim_frame;   /* 0..11 while animating */
};

static int tab_bar_step_anim(struct TabBar *bar)
{
    int frame;

    if (bar->animating != 0) {
        frame = bar->anim_frame + 1;
        bar->anim_frame = frame;
        if ((signed char)frame >= 12) {
            bar->animating = 0;
            bar->anim_frame = 0;
        }
    }
    return -1;
}
