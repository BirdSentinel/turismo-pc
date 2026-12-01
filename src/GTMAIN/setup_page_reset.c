/* Puts a setup page's cursor back on its first item: the page's `selected` byte (struct SetupPage,
   setup_page_select.c). */
void setup_page_reset(int page)
{
    *(char *)(page + 1) = 0;
}
