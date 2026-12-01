/* Hook the sound driver's per-frame step into the VSync list. */
#include "vsync_list.h"

extern struct VSyncNode sound_vsync_node;
void gtmenu_sound_vsync();
void vsync_cb_register();

void sound_vsync_install(void)
{
    sound_vsync_node.fn = gtmenu_sound_vsync;
    sound_vsync_node.prio = -1;
    vsync_cb_register(&sound_vsync_node);
}
