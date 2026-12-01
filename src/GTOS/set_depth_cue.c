/* GTE depth cueing: far colour and DQA/DQB, mirrored into the render context. */
void set_depth_cue(int ctx, int far_color, int dqa, int dqb)
{
    int r;
    int g;
    int b;

    r = far_color << 4 & 0xff0;
    g = (unsigned int)far_color >> 4 & 0xff0;
    b = (unsigned int)far_color >> 0xc & 0xff0;
    __asm__ volatile ("ctc2 %0, $21" : : "r"(r));
    __asm__ volatile ("ctc2 %0, $21" : : "r"(g));
    __asm__ volatile ("ctc2 %0, $21" : : "r"(b));
    __asm__ volatile ("ctc2 %0, $27" : : "r"(dqa));
    __asm__ volatile ("ctc2 %0, $28" : : "r"(dqb));
    *(int *)(ctx + 0xc) = r;
    *(int *)(ctx + 0x10) = g;
    *(int *)(ctx + 0x14) = b;
    *(short *)(ctx + 0x22) = dqa;
    *(int *)(ctx + 0x24) = dqb;
}
