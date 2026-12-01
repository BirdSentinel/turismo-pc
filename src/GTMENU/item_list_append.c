struct MenuItemLinkNode {
    struct MenuItemLinkNode *prev;
    struct MenuItemLinkNode *next;
};
struct MenuItemLinkList {
    struct MenuItemLinkNode *head;
    struct MenuItemLinkNode *tail;
    int count;
};

void item_list_append(struct MenuItemLinkList *list, struct MenuItemLinkNode *node)
{
    if (list->head != 0 && list->tail != 0) {
        node->prev = list->tail;
        list->tail->next = node;
    } else {
        list->head = node;
    }
    list->tail = node;
    __asm__ volatile("" ::: "memory");
    list->count++;
}
