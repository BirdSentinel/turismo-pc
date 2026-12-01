typedef struct {
    unsigned char before_count_padding[90];
    short count;
    int ids[100];
    unsigned char cars[100][96];
} TradeGarageState;

typedef struct {
    int lead_reserved;
    void *car;
    unsigned char before_cost_padding[64];
    long long cost1;
    union {
        long long cost2;
        int id;
    } u50;
} TradeShopSelection;

extern short g_gtmenu_garage_car_count;
extern TradeGarageState g_gtmenu_gtos_player_state;
extern TradeShopSelection g_gtmenu_trade_selected_car;
int credits_get(void);
long long __divdi3(long long, long long);
void credits_set(int);
void crt_memcpy(void *, void *, int);
void parts_mark_traded_owned(void *);

#ifdef VERSION_US
int get_player_credits_us(void);
void set_player_credits_us(int);
#else
#endif

int trade_buy_car(void)
{
    int idx = g_gtmenu_garage_car_count;
    TradeGarageState *g = &g_gtmenu_gtos_player_state;
    long long money;
    long long cost;

    if (idx >= 100) {
        return 7;
    }
#ifdef VERSION_US
    money = (long long)get_player_credits_us() * 100;
#else
    money = (long long)credits_get() * 100;
#endif
    cost = g_gtmenu_trade_selected_car.cost1 + g_gtmenu_trade_selected_car.u50.cost2;
    if (money < cost) {
        return 6;
    }
#ifdef VERSION_US
    set_player_credits_us((int)__divdi3(money - cost, 100));
#else
    credits_set((int)__divdi3(money - cost, 100));
#endif
    g->ids[idx] = g_gtmenu_trade_selected_car.u50.id;
    crt_memcpy(g->cars[idx], g_gtmenu_trade_selected_car.car, 96);
    parts_mark_traded_owned(g_gtmenu_trade_selected_car.car);
    g->count++;
    return 5;
}
