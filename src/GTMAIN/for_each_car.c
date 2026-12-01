struct Car {
    char lead_padding[0x1a];
    short kind;
    char pad1c[0xd18];
};
extern short g_gtmain_active_car_count;
extern struct Car g_gtmain_car_slots[];

void for_each_car(void (*player1)(struct Car *), void (*player2)(struct Car *), void (*other)(struct Car *))
{
    struct Car *car = g_gtmain_car_slots;
    int i;
    for (i = 0; i < g_gtmain_active_car_count; i++, car++) {
        switch (car->kind) {
        case 1:
            if (player1 != 0) player1(car);
            break;
        case 2:
            if (player2 != 0) player2(car);
            break;
        default:
            if (other != 0) other(car);
            break;
        }
    }
}
