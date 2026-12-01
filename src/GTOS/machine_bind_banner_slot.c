struct Ent { int f0; char *f4; int f8; };
extern char g_gtos_car_banner_sprites[][16];
void machine_bind_banner_slot(struct Ent *a0, char *a1, int a2, int a3)
{
    register unsigned int off __asm__("$2") = a2 * 12;
    register char *base __asm__("$3");
    register char *res __asm__("$7");
    __asm__("addu %0, %0, %1" : "=r"(off) : "r"(a0), "0"(off));
    base = (char *)g_gtos_car_banner_sprites;
    __asm__("" : "=r"(base) : "0"(base));
    res = (char *)(a3 << 4) + (unsigned int)base;
    __asm__("" : "=r"(res) : "0"(res));
    ((struct Ent *)off)->f4 = res;
    a1[a2 * 4] = 0;
}
