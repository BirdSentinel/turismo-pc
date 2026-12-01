/* Clears the menu mouse state and sets its starting values. */
#include "player_pad.h"

/* Its first words are a PadState's edge fields. */
typedef struct {
    unsigned short edge_mask;
    unsigned short held;
    unsigned short trig;
    unsigned short rel;
    unsigned char pointer_coords[4];
    short repeat_delay;
    unsigned char bounds_storage[14];
    unsigned char sensitivity_levels[3];
    unsigned char active_flag;
} MouseState;

void pad_clear_edges(PadState *);
int crt_memset();

void mouse_state_init(int state)
{
    MouseState *mouse = (MouseState *)state;

    crt_memset(mouse, 0, sizeof(MouseState));
    pad_clear_edges((PadState *)mouse);
    mouse->repeat_delay = 15;
    mouse->sensitivity_levels[0] = 50;
    mouse->sensitivity_levels[1] = 50;
    mouse->sensitivity_levels[2] = 50;
    mouse->active_flag = 1;
}
