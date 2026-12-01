/* realloc for the menu heap: forwards to gtmenu_realloc. */
#ifdef VERSION_EU
void *gtmenu_realloc(void *ptr, unsigned int size);

void *realloc_wrapper_eu(void *ptr, unsigned int size)
{
    return gtmenu_realloc(ptr, size);
}
#endif
