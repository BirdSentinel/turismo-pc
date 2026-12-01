extern char g_gtmain_carinf_lookup_buf[];
char *crt_getenv_csv_field(const char *name, int idx, char *out);

static char *arcade_car_list_entry(int idx)
{
    register const char *name __asm__("$4") = "arcade.car.list";
    register int index __asm__("$5") = idx;
    register char *buf __asm__("$6");

    __asm__("lui %0,%%hi(g_gtmain_carinf_lookup_buf)" : "=r"(buf) : "r"(name), "r"(index));
    __asm__("addiu %0,%0,%%lo(g_gtmain_carinf_lookup_buf)" : "=r"(buf) : "0"(buf));
    return crt_getenv_csv_field(name, index, buf);
}
