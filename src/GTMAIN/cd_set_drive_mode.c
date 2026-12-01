/* CD: set the drive mode byte, sending CdlSetmode only when the speed bit changes. */
#include <sys/types.h>
#include <libcd.h>

extern u_char cd_mode[];
void VSync();

void cd_set_drive_mode(u_char mode)
{
    u_char old = cd_mode[0];

    cd_mode[0] = mode;
    if ((old ^ mode) & CdlModeSpeed) {
        CdControl(CdlSetmode, cd_mode, 0);
        VSync(0);
        VSync(3);
    }
}
