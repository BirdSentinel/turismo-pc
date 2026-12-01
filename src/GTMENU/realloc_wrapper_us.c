#ifdef VERSION_US
void *gtmenu_realloc();
void realloc_wrapper_us(void)
{
    gtmenu_realloc();
}
#endif
