typedef struct {
    unsigned char link[3];
    unsigned char len;
    unsigned int code;
    unsigned short src_x, src_y;
    short dst_x, dst_y;
    short w, h;
} MovePrim;

typedef struct {
    unsigned short uv[2];
    unsigned short clut[2];
} CursorBackupTex;

extern CursorBackupTex g_gtmenu_cursor_backup_tex;
extern unsigned char *g_gtmenu_pkt_ptr;
extern unsigned short g_gtmenu_cursor_backup_y[2];

void cursor_restore_bg(unsigned int *ot, int x, int y, int field)
{
    if (field < 0) {
        register MovePrim *p __asm__("$3") = (MovePrim *)g_gtmenu_pkt_ptr;
        register MovePrim *q __asm__("$4");
        unsigned short src_y;

        g_gtmenu_pkt_ptr = (unsigned char *)(p + 1);
        {
            register unsigned int ot_next __asm__("$4");
            __asm__ volatile (
                "lwl %0, 2(%1)\n\t"
                "swl %2, 2(%1)\n\t"
                "swl %0, 2(%3)"
                : "=&r"(ot_next)
                : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
                : "memory"
            );
        }
        q = p;
        __asm__("" : "=r"(q) : "0"(q));
        p->len = 4;
        q->code = 0x80000000U;
        q->src_x = g_gtmenu_cursor_backup_tex.uv[0];
        src_y = g_gtmenu_cursor_backup_tex.clut[0];
        q->dst_x = x;
        q->dst_y = y;
        q->w = 32;
        q->h = 32;
        q->src_y = src_y;
    } else {
        int i;

        for (i = 0; i < 34; i += 2) {
            register MovePrim *p __asm__("$3") = (MovePrim *)g_gtmenu_pkt_ptr;
            register MovePrim *q __asm__("$4");
            unsigned short src_y;

            g_gtmenu_pkt_ptr = (unsigned char *)(p + 1);
            {
                register unsigned int ot_next __asm__("$4");
                __asm__ volatile (
                    "lwl %0, 2(%1)\n\t"
                    "swl %2, 2(%1)\n\t"
                    "swl %0, 2(%3)"
                    : "=&r"(ot_next)
                    : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
                    : "memory"
                );
            }
            q = p;
            __asm__("" : "=r"(q) : "0"(q));
            p->len = 4;
            q->code = 0x80000000U;
            q->src_x = g_gtmenu_cursor_backup_tex.uv[field];
            src_y = g_gtmenu_cursor_backup_y[field];
            q->dst_x = x;
            q->dst_y = (y & -2) + i + field;
            q->w = 32;
            q->h = 1;
            q->src_y = src_y + i + field;
        }
    }
}
