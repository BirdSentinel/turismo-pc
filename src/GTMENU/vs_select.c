/* Local view of the VS screen state: its leading bytes up to the 2PBATTLE selection. */
struct VsState {
    char lead_before_selection_padding[10];
    short selection;
};
extern char *g_gtmenu_hovered_link_cmd;
static char *vs_selection_commands[11] = {
    "VS_C1", "VS_C2", "VS_C3", "VS_C4", "VS_C5",
    "VS_C6", "VS_C7", "VS_C8", "VS_C9", "VS_CA", "NONE",
};
extern struct VsState *g_gtmenu_vs_state_ptr;
int gtmenu_strcasecmp(char *, char *);

void vs_set_selection(void)
{
    char *command = g_gtmenu_hovered_link_cmd;

    if (command != 0) {
        int i;
        for (i = 0; i < 10; i++) {
            if (gtmenu_strcasecmp(command, vs_selection_commands[i]) == 0) {
                break;
            }
        }
        g_gtmenu_vs_state_ptr->selection = i;
    }
}
