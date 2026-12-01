struct LinkAreaGroupNode {
    struct LinkAreaGroupNode *next;
};
struct LinkAreaGroupList {
    struct LinkAreaGroupNode *head;
    struct LinkAreaGroupNode *tail;
};
extern struct LinkAreaGroupList g_gtmenu_link_group_list;

void append_link_area_group(struct LinkAreaGroupNode *node)
{
    if (g_gtmenu_link_group_list.tail != 0) {
        g_gtmenu_link_group_list.tail->next = node;
        g_gtmenu_link_group_list.tail = node;
    } else {
        struct LinkAreaGroupList *l = &g_gtmenu_link_group_list;
        __asm__("" : "=r"(l) : "0"(l));
        l->tail = node;
        l->head = node;
    }
}
