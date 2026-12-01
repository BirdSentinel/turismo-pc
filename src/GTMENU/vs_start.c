/* Local view of the VS screen state: each player's garage copied from a memory card. */
typedef struct {
    unsigned char before_cars_padding[0x1a0];
    unsigned char cars[100][96];
    unsigned char after_cars_padding[0x428];
} VsGarage;

typedef struct {
    unsigned char before_selection_padding[10];
    short selection;
    short gear_mode[2];
    short car_index[2];
    unsigned char before_garages_padding[16];
    VsGarage garages[2];
} VsState;

extern VsState *g_gtmenu_vs_state_ptr;
extern volatile int g_gtmenu_exit_flags;
void set_game_mode(int, int, const void *, const void *, int);
void gtmenu_set_return_mode(int);
int vs_screen_free(void);

void vs_start_battle(void)
{
    g_gtmenu_vs_state_ptr->garages[0].cars[g_gtmenu_vs_state_ptr->car_index[0]][93] = g_gtmenu_vs_state_ptr->gear_mode[0];
    g_gtmenu_vs_state_ptr->garages[1].cars[g_gtmenu_vs_state_ptr->car_index[1]][93] = g_gtmenu_vs_state_ptr->gear_mode[1];
    set_game_mode(
        2,
        0,
        g_gtmenu_vs_state_ptr->garages[0].cars[g_gtmenu_vs_state_ptr->car_index[0]],
        g_gtmenu_vs_state_ptr->garages[1].cars[g_gtmenu_vs_state_ptr->car_index[1]],
        g_gtmenu_vs_state_ptr->selection
    );
    gtmenu_set_return_mode(5);
    g_gtmenu_exit_flags |= 0x80000002U;
    vs_screen_free();
}
