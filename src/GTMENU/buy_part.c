extern int g_gtmenu_tune_selected_part_ptr;
extern signed char g_gtmenu_part_already_owned;
int part_get_price(int);
int part_install_purchased();
long long __divdi3(long long, long long);

#ifdef VERSION_US
int get_player_credits_us(void);
void set_player_credits_us(int);
#else
int credits_get(void);
void credits_set(int);
#endif

int buy_part(void)
{
#ifdef VERSION_US
    long long money = (long long)get_player_credits_us() * 100;
#else
    long long money = (long long)credits_get() * 100;
#endif
    int ret = 0;
    int price = part_get_price(g_gtmenu_tune_selected_part_ptr);

    if (money >= (long long)price) {
        int fit = part_install_purchased(g_gtmenu_tune_selected_part_ptr);
        if (fit == 0) {
            money -= price;
            __asm__("" : "=r"(money) : "0"(money));
#ifdef VERSION_US
            set_player_credits_us((int)__divdi3(money, 100));
#else
            credits_set((int)__divdi3(money, 100));
#endif
            g_gtmenu_part_already_owned = 1;
        } else if (fit == 1) {
            money -= price;
            __asm__("" : "=r"(money) : "0"(money));
#ifdef VERSION_US
            set_player_credits_us((int)__divdi3(money, 100));
#else
            credits_set((int)__divdi3(money, 100));
#endif
            ret = 1;
            g_gtmenu_part_already_owned = 1;
        } else {
            switch (fit) {
            case -2:
                ret = 4;
                break;
            case -3:
                ret = 5;
                break;
            case -4:
                ret = 6;
                break;
            case -5:
                ret = 7;
                break;
            default:
                ret = 8;
                break;
            }
        }
    } else {
        ret = 2;
    }
    return ret;
}
