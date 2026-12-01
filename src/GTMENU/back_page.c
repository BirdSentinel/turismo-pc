/* The back page: the page a "BP" href names, for the pad handler to load. */
extern char back_page_set;
extern char g_gtmenu_back_page_name[];
int crt_strcpy();

void set_back_page(char *href)
{
    crt_strcpy(g_gtmenu_back_page_name, href + 3);
    back_page_set = 1;
}

char *get_back_page(void)
{
    if (back_page_set != 0) {
        return g_gtmenu_back_page_name;
    }
    return 0;
}

static char back_page_set = 0;

void clear_back_page(void)
{
    back_page_set = 0;
}
