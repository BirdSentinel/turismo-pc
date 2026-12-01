typedef struct {
    int type;
    unsigned int flags : 31;
    signed int active : 1;
} MenuPayload;

typedef struct {
    MenuPayload *data;
    int next;
} MenuNode;

typedef struct {
    unsigned int flags;
    char after_flags_padding[88];
    MenuNode *pending;
} MenuState;

extern char g_gtmenu_page_parse_flags[];

void begin_page_anchor(MenuNode *node)
{
    MenuPayload *data = node->data;
    MenuState *state;

    if (!data->active) {
        data->active = -1;
        state = (MenuState *)g_gtmenu_page_parse_flags;
        state->pending = node;
        state->flags |= 0x100;
    }
}

