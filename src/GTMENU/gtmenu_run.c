void gtmenu_cleanup();
void gtmenu_init();
int gtmenu_main_loop();
void heap_init();

void gtmenu_run(void)
{
    heap_init();
    gtmenu_init();
    gtmenu_main_loop();
    gtmenu_cleanup();
}
