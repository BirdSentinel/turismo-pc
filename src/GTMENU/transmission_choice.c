#if defined(VERSION_US) || defined(VERSION_EU)
/* One box per slot: x0, y0, x1, y1. */
#ifdef VERSION_EU
short at_boxes[8] = { 273, 253, 353, 269, 273, 438, 353, 454 };
short mt_boxes[8] = { 353, 253, 433, 269, 353, 438, 433, 454 };
#else
short at_boxes[8] = { 273, 237, 353, 253, 273, 422, 353, 438 };
short mt_boxes[8] = { 353, 237, 433, 253, 353, 422, 433, 438 };
#endif
extern char g_gtmenu_loc_trans_at_mt_labels[];
int draw_choice_pair();

void draw_transmission_choice(int obj, int idx, int ot, int steady)
{
    int choice = *(short *)(obj + idx * 2 + 0xc);

    draw_choice_pair(obj, choice, ot, (int)&at_boxes[idx * 4], (int)&mt_boxes[idx * 4], (int)g_gtmenu_loc_trans_at_mt_labels, (int)(g_gtmenu_loc_trans_at_mt_labels + 13), steady ? 0 : *(short *)(obj + 0x56b4));
}
#endif
