extern char g_gtmenu_owned_parts_bitfield[];
void *garage_get_car(int);
int garage_get_current_car(void);
int part_weight_stage(short);
#if defined(VERSION_US)
int get_racing_mod_color_us(void);
#define GET_COLOR_800149B4 get_racing_mod_color_us
#elif defined(VERSION_EU)
int get_racing_mod_color_eu(void);
#define GET_COLOR_800149B4 get_racing_mod_color_eu
#else
int get_racing_mod_color(void);
#define GET_COLOR_800149B4 get_racing_mod_color
#endif
void set_part_settings();
int car_part_slot_ptr();

typedef struct {
    unsigned char lead_padding[9];
    unsigned char type;
    unsigned short id;
    unsigned char *data;
} PurchasedPartInstallDesc;

int part_install_purchased(PurchasedPartInstallDesc *part)
{
    int res = 0;
    char *inv = g_gtmenu_owned_parts_bitfield;
    unsigned short *car = (unsigned short *)garage_get_car(garage_get_current_car());

    switch (part->type) {
    case 0x1c:
        if (car[0x0f] != 0) {
            return -1;
        }
        car[0x0f] = part->id + 1;
        set_part_settings(car, part->type, part->data);
        res = 1;
        break;
    case 0x15:
        if (car[0x08] != 0) {
            return -1;
        }
        car[0x08] = part->id + 1;
        set_part_settings(car, part->type, part->data);
        res = 1;
        break;
    case 0x0f:
        if (car[0x02] != 0) {
            return -1;
        }
        car[0x02] = part->id + 1;
        set_part_settings(car, part->type, part->data);
        res = 1;
        break;
    case 0x19:
        {
            int stage = part->data[1];
            int cur_stage = part_weight_stage((short)(car[0x0c] - 1)) - 1;

            if (car[0x11] != 0) {
                return -5;
            }
            if (car[0x0c] != 0) {
                if (stage == 2 && cur_stage == 0) {
                    return -3;
                }
                if (cur_stage >= stage) {
                    return -1;
                }
            } else {
                if (stage == 2) {
                    return -3;
                }
                if (stage == 1) {
                    return -2;
                }
            }
            car[0x0c] = part->id + 1;
            set_part_settings(car, part->type, part->data);
            res = 1;
        }
        break;
    case 0x1e:
        if (car[0x11] != 0) {
            return -1;
        }
#if !defined(VERSION_US) && !defined(VERSION_EU)
        if (part_weight_stage((short)(car[0x0c] - 1)) < 3) {
            return -4;
        }
#endif
        car[0x11] = part->id + 1;
        car[0] = (car[0] & 0xfff) | (GET_COLOR_800149B4() << 12);
        res = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        car[0x0c] = 0;
        set_part_settings(car, part->type, part->data);
#else
        set_part_settings(car, part->type, part->data);
        car[0x0c] = 0;
#endif
        break;
    default:
        if (((((unsigned char *)car_part_slot_ptr(inv, part->type))[part->id >> 3] >> (part->id & 7)) & 1) != 0) {
            return -1;
        }
        break;
    }

    {
        unsigned char *bits = (unsigned char *)car_part_slot_ptr(inv, part->type);
        bits[part->id >> 3] |= 1 << (part->id & 7);
    }
    return res;
}
