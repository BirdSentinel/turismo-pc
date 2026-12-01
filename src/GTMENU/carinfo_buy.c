typedef struct {
    unsigned char lead_padding[388];
    unsigned int price;
} CarInfoBuySpec;

typedef struct {
    unsigned char lead_padding[12];
    CarInfoBuySpec *spec;
    int price;
} CarInfoBuyOffer;

extern CarInfoBuyOffer *carinfo_item;
int credits_get(void);
int car_preview_get_color_gtmenu(int);
int garage_add_car(CarInfoBuyOffer *, signed char);
long long __divdi3(long long, long long);
void credits_set(int);
int garage_get_current_car(void);
int garage_car_count(void);
void garage_set_current_car(int);

int get_player_credits_us(void);
int garage_add_car(CarInfoBuyOffer *, signed char);
void set_player_credits_us(int);
int carinfo_buy_car(void)
{
    CarInfoBuyOffer *car = carinfo_item;
    long long money = (long long)get_player_credits_us() * 100;
    long long price;
    int ret = 0;

    price = (car->price != 0) ? (long long)car->price : (long long)car->spec->price;
    if (money < price) {
        return 2;
    }
    if (garage_add_car(car, (signed char)car_preview_get_color_gtmenu(0)) != 0) {
        ret = 3;
    } else {
        if (car->price != 0) {
            money -= (long long)car->price;
        } else {
            money -= (long long)car->spec->price;
        }
        set_player_credits_us((int)__divdi3(money, 100));
        if (garage_get_current_car() < 0) {
            ret = 1;
            garage_set_current_car(garage_car_count() - 1);
        }
    }
    return ret;
}
