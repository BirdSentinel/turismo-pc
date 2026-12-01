/* Trade screen: enter a step, loading its page and taking its two boxes from the page table. */
struct TradePageBox {
    int a;
    int b;
};
struct TradePageEntry {
    char *name;
    struct TradePageBox *pairs;
};
/* The trade screen's state: the step is also the index into g_gtmenu_trade_page_table. */
struct TradeState {
    short delay;
    short option;
    short state;
    short after_state_padding;
    int before_boxes_padding;
    struct TradePageBox boxes[2];
};
extern struct TradeState g_gtmenu_trade_input_delay;
extern struct TradePageEntry g_gtmenu_trade_page_table[];
void load_menu_page(char *);

void trade_set_page(int state)
{
    /* kept: the plain form compiles differently; cause not established */
    register short *s __asm__("$3") = &g_gtmenu_trade_input_delay.state;
    struct TradePageEntry *page;

    __asm__("" : "=r"(s) : "0"(s));
    *s = state;
    page = &g_gtmenu_trade_page_table[state];
    *(struct TradePageBox *)((char *)s + 8) = page->pairs[0];
    *(struct TradePageBox *)((char *)s + 16) = page->pairs[1];
    s[-1] = 0;
    s[-2] = 4;
    load_menu_page(page->name);
}
