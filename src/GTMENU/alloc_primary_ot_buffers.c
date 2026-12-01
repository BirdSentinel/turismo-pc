struct PrimaryOtPoolCfg {
    int count;
    void *a;
    void *b;
};
extern struct PrimaryOtPoolCfg g_gtmenu_ot_pool_cfg;
void *heap_alloc(int);

void alloc_primary_ot_buffers(void)
{
    g_gtmenu_ot_pool_cfg.a = heap_alloc(g_gtmenu_ot_pool_cfg.count * 4);
    g_gtmenu_ot_pool_cfg.b = heap_alloc(g_gtmenu_ot_pool_cfg.count * 4);
}
