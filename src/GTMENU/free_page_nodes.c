struct PageDocNode {
    int pad;
    struct PageDocNode *next;
};
struct PageDocNodeList {
    struct PageDocNode *head;
    struct PageDocNode *tail;
};
extern struct PageDocNodeList *g_gtmenu_page_doc_list;
void free_page_node(struct PageDocNode *);

void free_page_nodes(void)
{
    struct PageDocNodeList *l = g_gtmenu_page_doc_list;
    struct PageDocNode *p = l->head;
    struct PageDocNode *next;

    while (p != 0) {
        next = p->next;
        free_page_node(p);
        p = next;
    }
    l->tail = 0;
    l->head = 0;
}
