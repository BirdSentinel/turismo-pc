/* File presence on the selected memory card. */
#include <sys/file.h>
#include "mc_request.h"

int mc_open_file_gtmenu(int, int);
int mc_close_file(void);

int mc_file_exists(void *req, const char *name)
{
    int found;

    if (mc_open_file_gtmenu((int)name, O_RDONLY | O_NOWAIT) != -1) {
        mc_close_file();
        found = 1;
    } else {
        found = 0;
    }
    return found;
}
