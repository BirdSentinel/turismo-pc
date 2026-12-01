typedef struct {
    unsigned char before_dirty_padding[90];
    unsigned short dirty;
} CarwashCarRecord;

extern const char g_map_htm[];
extern char *g_gtmenu_hovered_link_cmd;
extern short carwash_spin;
extern short carwash_frames;
extern unsigned short g_gtmenu_cur_page_id;
int credits_get(void);
int strcmp(char *, char *);
int garage_get_current_car(void);
CarwashCarRecord *garage_get_car(int);
void menu_play_sfx_gtmenu(int);
long long __divdi3(long long, long long);
void credits_set(int);
void confirm_open(int, int, unsigned short, int);
void carwash_close(void);

#ifdef VERSION_US
int get_player_credits_us(void);
void set_player_credits_us(int);
#else
#endif

int carwash_command(void)
{
    char *s = g_gtmenu_hovered_link_cmd;
#ifdef VERSION_US
    long long money = (long long)get_player_credits_us() * 100;
#else
    long long money = (long long)credits_get() * 100;
#endif
    int ret = 0;

    if (strcmp(s, "CAR_WASH") == 0) {
        if (garage_get_current_car() >= 0) {
            CarwashCarRecord *car = garage_get_car(garage_get_current_car());
            if (car->dirty != 0) {
                if (money >= 5000) {
                    int m;
                    menu_play_sfx_gtmenu(7);
                    money -= 5000;
                    carwash_spin = 400;
                    carwash_frames = 225;
                    m = (int)__divdi3(money, 100);
                    car->dirty = 0;
#ifdef VERSION_US
                    set_player_credits_us(m);
#else
                    credits_set(m);
#endif
                    ret = 1;
                } else {
                    menu_play_sfx_gtmenu(6);
                    confirm_open(15, 0, g_gtmenu_cur_page_id, 2);
                }
            } else {
                menu_play_sfx_gtmenu(6);
            }
        } else {
            menu_play_sfx_gtmenu(6);
        }
    } else if (strcmp(s, (char *)g_map_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        ret = 1;
        carwash_close();
    }
    return ret;
}
