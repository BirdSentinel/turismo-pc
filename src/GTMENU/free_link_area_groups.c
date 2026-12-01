struct LinkGroupNode {
    struct LinkGroupNode *next;
};
struct LinkGroupList {
    struct LinkGroupNode *head;
    struct LinkGroupNode *tail;
};
extern struct LinkGroupList g_gtmenu_link_group_list;
void free_link_areas(struct LinkGroupNode *);
void heap_free(struct LinkGroupNode *);

void free_link_area_groups(void)
{
    struct LinkGroupNode *p = g_gtmenu_link_group_list.head;
    struct LinkGroupNode *next;
    struct LinkGroupList *l;

    while (p != 0) {
        next = p->next;
        free_link_areas(p);
        heap_free(p);
        p = next;
    }
    l = &g_gtmenu_link_group_list;
    __asm__("" : "=r"(l) : "0"(l));
    l->tail = 0;
    l->head = 0;
}
