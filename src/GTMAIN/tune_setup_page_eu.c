#ifdef VERSION_EU
extern int g_gtmain_eu_tune_setup_pages;
int tune_setup_page(int index)
{
    return ((int *)&g_gtmain_eu_tune_setup_pages)[index];
}
#endif
