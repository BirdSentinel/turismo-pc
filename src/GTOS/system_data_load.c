typedef struct {
    int before_counts_padding[3];
    short n0, n1, n2, n3, n4, after_counts_padding;
    char *p18, *p1c, *p20, *p24, *p28, *p2c, *p30, *p34, *p38, *p3c, *p40, *p44;
} SceneBuf;
SceneBuf *cd_load_file_retry(int, int, int, int);
char *pstr_skip(char *, int);
char *phalf_list_skip(char *, int);

int system_data_load(int a0, int a1, int a2)
{
    register SceneBuf *s __asm__("$17") = cd_load_file_retry(a0, a1, a2, 0);
    register unsigned int p __asm__("$3");
    int n1, n2, n3, n4;

    p = ((unsigned int)s + 75) & -4;
    {
        int n0 = s->n0;
        s->p18 = (char *)p;
        p = (unsigned int)pstr_skip((char *)p, n0) + 3;
        p &= -4;
        s->p1c = (char *)p;
        p = (p + n0 * 16 + 3) & -4;
        {
            register int str_count __asm__("$5") = n0;
            register char *str_ptr __asm__("$4");
            __asm__ volatile("" : "=r"(str_count) : "0"(str_count));
            n1 = s->n1;
            __asm__ volatile("" : "=r"(n1) : "0"(n1));
            str_ptr = (char *)p;
            __asm__ volatile("" : "=r"(str_ptr) : "0"(str_ptr));
            s->p20 = (char *)p;
            p = (unsigned int)pstr_skip(str_ptr, str_count) + 3;
            p &= -4;
        }
    }
    {
        int sz;
        s->p24 = (char *)p;
        __asm__ volatile("" : "=r"(n1) : "0"(n1));
        sz = n1 * 6 + 32;
        __asm__("" : "=r"(sz) : "0"(sz));
        p = (p + sz + 3) & -4;
        s->p28 = (char *)p;
        p = (unsigned int)phalf_list_skip((char *)p, n1) + 3;
        p &= -4;
        {
            register int str_count __asm__("$5") = n1;
            register char *str_ptr __asm__("$4");
            __asm__ volatile("" : "=r"(str_count) : "0"(str_count));
            n2 = s->n2;
            __asm__ volatile("" : "=r"(n2) : "0"(n2));
            str_ptr = (char *)p;
            __asm__ volatile("" : "=r"(str_ptr) : "0"(str_ptr));
            s->p2c = (char *)p;
            p = (unsigned int)pstr_skip(str_ptr, str_count) + 3;
            p &= -4;
        }
    }
    {
        s->p30 = (char *)p;
        __asm__ volatile("" : "=r"(n2) : "0"(n2));
        p = (p + n2 * 2 + 3) & -4;
    }
    {
        n3 = s->n3;
        s->p34 = (char *)p;
        p = (unsigned int)pstr_skip((char *)p, n3) + 3;
        p &= -4;
        s->p38 = (char *)p;
        p = (p + n3 * 8 + 3) & -4;
        {
            register int str_count __asm__("$5") = n3;
            register char *str_ptr __asm__("$4");
            __asm__ volatile("" : "=r"(str_count) : "0"(str_count));
            n4 = s->n4;
            __asm__ volatile("" : "=r"(n4) : "0"(n4));
            str_ptr = (char *)p;
            __asm__ volatile("" : "=r"(str_ptr) : "0"(str_ptr));
            s->p3c = (char *)p;
            p = (unsigned int)pstr_skip(str_ptr, str_count) + 3;
            p &= -4;
        }
    }
    {
        register int ret __asm__("$2") = 1;
        __asm__ volatile("" : "=r"(ret) : "0"(ret));
        s->p40 = (char *)p;
        __asm__ volatile("" : "=r"(n4) : "0"(n4));
        p = (p + n4 * 8 + 3) & -4;
        s->p44 = (char *)p;
        return ret;
    }
}
