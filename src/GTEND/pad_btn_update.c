/* Pad buttons: takes this frame's held buttons and derives the newly pressed and released ones. */
typedef struct {
    unsigned short edge_mask;   /* 0 after pad_btn_clear: no edges on the next update */
    unsigned short held;
    unsigned short pressed;
    unsigned short released;
} PadBtn;

void pad_btn_update(PadBtn *btn, unsigned short held)
{
    unsigned short mask = btn->edge_mask;
    unsigned short prev = btn->held;
    unsigned short changed = prev ^ held;

    btn->edge_mask = 0xffff;
    btn->held = held;
    btn->pressed = mask & (changed & held);
    btn->released = mask & (changed & prev);
}
