/* Trade screen: the number of cars in the garage read from the other memory card. */
#include "garage_save.h"

extern char *g_gtmenu_trade_save_buf_ptr;

int trade_garage_count(void)
{
    return ((GarageSave *)(g_gtmenu_trade_save_buf_ptr + 0x200))->count;
}
