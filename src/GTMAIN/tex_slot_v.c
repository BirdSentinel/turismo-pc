/* The v coordinate of a loaded texture's image. */
#include "tex_table.h"

extern int g_gtmain_tex_slot_array_ptr;

int tex_slot_v(int slot)
{
    return ((struct TexSlot *)g_gtmain_tex_slot_array_ptr)[slot].v;
}
