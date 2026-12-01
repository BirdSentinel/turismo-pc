extern int g_gtmenu_page_doc_list;
void free_page_nodes();
void free_page_anchors();
int heap_free();

void page_layout_free(void)
{
    free_page_nodes();
    heap_free(g_gtmenu_page_doc_list);
    free_page_anchors();
}
