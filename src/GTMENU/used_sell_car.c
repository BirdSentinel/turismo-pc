extern int g_gtmenu_used_sell_has_car;
extern short g_gtmenu_used_sell_dealer_id;
long long __divdi3(long long, long long);
int garage_remove_car();
int garage_get_car();
int garage_get_car_price();
void garage_set_current_car();
int garage_get_current_car();
int car_db_get_table();
int car_matches_maker();
int garage_find_car();

#ifdef VERSION_US
int get_player_credits_us(void);
void set_player_credits_us(int);
#else
int credits_get(void);
void credits_set(int);
#endif

int used_sell_car(void)
{
    long long total;
    int car;
    unsigned int value;
    unsigned int bonus;
    int entry;

    car_db_get_table(13);
    bonus = 0;
#ifdef VERSION_US
    total = (long long)get_player_credits_us() * 100;
#else
    total = (long long)credits_get() * 100;
#endif
    if (garage_get_current_car() < 0)
        return 0;
    car = garage_get_car(garage_get_current_car());
    value = garage_get_car_price(garage_get_current_car());
    if (value == 0)
        return 0;
    entry = garage_find_car(car);
    if (car_matches_maker(car, g_gtmenu_used_sell_dealer_id))
        bonus = value / 10;
    total += (value >> 1) + bonus;
    if (total > 200000000000LL)
        total = 200000000000LL;
#ifdef VERSION_US
    set_player_credits_us(__divdi3(total, 100LL));
#else
    credits_set(__divdi3(total, 100LL));
#endif
    garage_remove_car(entry);
    garage_set_current_car(-1);
    g_gtmenu_used_sell_has_car = 0;
    return 1;
}
