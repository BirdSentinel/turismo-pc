struct TradePageBox {
    int a;
    int b;
};
struct TradePageEntry {
    char *name;
    struct TradePageBox *pairs;
};
#ifdef VERSION_EU
struct TradePageBox g_trade_pair_0[2] = { { 0x012e008b, 0x01970105 }, { 0x012a0165, 0x019801eb } };
struct TradePageBox g_trade_pair_1[2] = { { 0x01300101, 0x01940171 }, { 0x01300101, 0x01940171 } };
#else
struct TradePageBox g_trade_pair_0[2] = { { 0x011e008b, 0x01870105 }, { 0x011a0165, 0x018801eb } };
struct TradePageBox g_trade_pair_1[2] = { { 0x01200101, 0x01840171 }, { 0x01200101, 0x01840171 } };
#endif
extern const char g_trade_htm_0[];
extern const char g_trade_htm_1[];
extern const char g_trade_htm_2[];
extern const char g_trade_htm_3[];
extern const char g_trade_htm_4[];
extern const char g_trade_htm_5[];
extern const char g_trade_htm_6[];
extern const char g_trade_htm_7[];
extern const char g_trade_htm_8[];
extern const char g_trade_htm_9[];
extern const char g_trade_htm_10[];
extern const char g_trade_htm_11[];
extern const char g_trade_htm_12[];
extern const char g_trade_htm_13[];
struct TradePageEntry g_gtmenu_trade_page_table[15] = {
    { (char *)g_trade_htm_0, g_trade_pair_0 },
    { (char *)g_trade_htm_0, g_trade_pair_0 },
    { (char *)g_trade_htm_1, g_trade_pair_0 },
    { (char *)g_trade_htm_2, g_trade_pair_0 },
    { (char *)g_trade_htm_3, g_trade_pair_0 },
    { (char *)g_trade_htm_4, g_trade_pair_0 },
    { (char *)g_trade_htm_5, g_trade_pair_0 },
    { (char *)g_trade_htm_6, g_trade_pair_0 },
    { (char *)g_trade_htm_7, g_trade_pair_1 },
    { (char *)g_trade_htm_8, g_trade_pair_0 },
    { (char *)g_trade_htm_9, g_trade_pair_0 },
    { (char *)g_trade_htm_10, g_trade_pair_0 },
    { (char *)g_trade_htm_11, g_trade_pair_0 },
    { (char *)g_trade_htm_12, g_trade_pair_0 },
    { (char *)g_trade_htm_13, g_trade_pair_0 },
};
struct TradeTail13ADC {
    unsigned char a;
    unsigned char b;
    short c;
};
struct TradeTail13ADC g_gtmenu_trade_pulse_state = { 5, 100, -1 };
asm("\t.globl\tg_gtmenu_trade_pulse_phase\ng_gtmenu_trade_pulse_phase = g_gtmenu_trade_pulse_state + 1\n");
int scroll_list_render_gtmenu();

void trade_draw_list_widget(int ot, int element)
{
    int v1;

    v1 = *(int *)(element + 8);
    if (v1 != 0) {
        scroll_list_render_gtmenu(ot, v1);
    }
}

static const char g_trade_htm_13[16] = "trade-nocar.htm";
static const char g_trade_htm_12[20] = "trade-nodata.htm";
static const char g_trade_htm_11[24] = "trade-incorrectdata.htm";
static const char g_trade_htm_10[16] = "trade-error.htm";
static const char g_trade_htm_9[20] = "trade-unformat.htm";
static const char g_trade_htm_8[20] = "trade-cardbreak.htm";
static const char g_trade_htm_7[20] = "trade-nocard.htm";
static const char g_trade_htm_6[16] = "trade-full.htm";
static const char g_trade_htm_5[16] = "trade-money.htm";
static const char g_trade_htm_4[16] = "trade-buy.htm";
static const char g_trade_htm_3[20] = "trade-buy-conf.htm";
static const char g_trade_htm_2[16] = "trade-info.htm";
static const char g_trade_htm_1[20] = "trade-loading.htm";
static const char g_trade_htm_0[12] = "trade.htm";
