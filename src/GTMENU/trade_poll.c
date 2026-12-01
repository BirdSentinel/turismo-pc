#include "mc_request.h"

#ifdef VERSION_US
const char game_data_file_name[16] = "BASCUS-94194GT";
#elif defined(VERSION_EU)
const char game_data_file_name[16] = "BESCES-00984GT";
#else
const char game_data_file_name[16] = "BISCPS-10045GT";
#endif
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");

extern char g_gtmenu_trade_mc_req[];

void trade_poll_card(void)
{
    mc_request_poll(g_gtmenu_trade_mc_req);
}
