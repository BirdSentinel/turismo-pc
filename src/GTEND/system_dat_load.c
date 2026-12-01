/* Load system.dat ("@(#)GTENV") into buf and point its table slots at the
   packed tables that follow the header, each starting 4-byte aligned. */

/* The image's header; the counts give each packed table's length. */
typedef struct {
    char id[12];
    short n0, carcode_count, n2, music_count, movie_count, after_movie_count_padding;
    char *p18, *p1c, *p20;
    char *carcode_table, *car_colors, *p2c, *p30, *p34, *p38, *p3c;
    char *movie_clips;      /* (sector offset, sector count) per STREAM.DAT clip */
    char *p44;
} SystemDat;
SystemDat *cd_file_load_retry(char *, void *, int, int);
char *skip_len8_records(char *, int);
char *skip_len8_u16_records(char *, int);

int system_dat_load(char *path, void *buf, int size)
{
    register SystemDat *s __asm__("$17") = cd_file_load_retry(path, buf, size, 0);
    register unsigned int p __asm__("$3");
    int n1, n2, n3, n4;

    p = ((unsigned int)s + 75) & -4;
    {
        int n0 = s->n0;
        s->p18 = (char *)p;
        p = (unsigned int)skip_len8_records((char *)p, n0) + 3;
        p &= -4;
        s->p1c = (char *)p;
        p = (p + n0 * 16 + 3) & -4;
        {
            register int record_count __asm__("$5") = n0;
            register char *table_ptr __asm__("$4");
            __asm__ volatile("" : "=r"(record_count) : "0"(record_count));
            n1 = s->carcode_count;
            __asm__ volatile("" : "=r"(n1) : "0"(n1));
            table_ptr = (char *)p;
            __asm__ volatile("" : "=r"(table_ptr) : "0"(table_ptr));
            s->p20 = (char *)p;
            p = (unsigned int)skip_len8_records(table_ptr, record_count) + 3;
            p &= -4;
        }
    }
    {
        int sz;
        s->carcode_table = (char *)p;
        __asm__ volatile("" : "=r"(n1) : "0"(n1));
        sz = n1 * 6 + 32;
        __asm__("" : "=r"(sz) : "0"(sz));
        p = (p + sz + 3) & -4;
        s->car_colors = (char *)p;
        p = (unsigned int)skip_len8_u16_records((char *)p, n1) + 3;
        p &= -4;
        {
            register int record_count __asm__("$5") = n1;
            register char *table_ptr __asm__("$4");
            __asm__ volatile("" : "=r"(record_count) : "0"(record_count));
            n2 = s->n2;
            __asm__ volatile("" : "=r"(n2) : "0"(n2));
            table_ptr = (char *)p;
            __asm__ volatile("" : "=r"(table_ptr) : "0"(table_ptr));
            s->p2c = (char *)p;
            p = (unsigned int)skip_len8_records(table_ptr, record_count) + 3;
            p &= -4;
        }
    }
    {
        s->p30 = (char *)p;
        __asm__ volatile("" : "=r"(n2) : "0"(n2));
        p = (p + n2 * 2 + 3) & -4;
    }
    {
        n3 = s->music_count;
        s->p34 = (char *)p;
        p = (unsigned int)skip_len8_records((char *)p, n3) + 3;
        p &= -4;
        s->p38 = (char *)p;
        p = (p + n3 * 8 + 3) & -4;
        {
            register int record_count __asm__("$5") = n3;
            register char *table_ptr __asm__("$4");
            __asm__ volatile("" : "=r"(record_count) : "0"(record_count));
            n4 = s->movie_count;
            __asm__ volatile("" : "=r"(n4) : "0"(n4));
            table_ptr = (char *)p;
            __asm__ volatile("" : "=r"(table_ptr) : "0"(table_ptr));
            s->p3c = (char *)p;
            p = (unsigned int)skip_len8_records(table_ptr, record_count) + 3;
            p &= -4;
        }
    }
    {
        register int ret __asm__("$2") = 1;
        __asm__ volatile("" : "=r"(ret) : "0"(ret));
        s->movie_clips = (char *)p;
        __asm__ volatile("" : "=r"(n4) : "0"(n4));
        p = (p + n4 * 8 + 3) & -4;
        s->p44 = (char *)p;
        return ret;
    }
}
