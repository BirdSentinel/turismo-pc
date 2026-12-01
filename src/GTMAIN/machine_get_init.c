#include "machine_get.h"

void printf(char *);

#if defined(VERSION_US) || defined(VERSION_EU)
const char g_empty_machine_text[4] = "";
static const char machine_get_init_text[20] = "machine get init.\n";
#ifdef VERSION_US
const char k_gtmain_us_mc_dialog_empty_hdr[4] = "";
#else
const char k_gtmain_eu_mc_dialog_empty_hdr[4] = "";
#endif
#endif

int machine_get_init(void)
{
    machine_get_state->frames = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    printf((char *)machine_get_init_text);
#else
    printf("machine get init.\n");
#endif
    return 0;
}
