typedef struct {
    unsigned char ot_addr[3];
    unsigned char len;
    unsigned int code;
    short x;
    short y;
    unsigned short uv;
    unsigned short clut;
    short w;
    short h;
} CursorBackupSprtPrim;

typedef struct {
    unsigned short uv[2];
    unsigned short clut[2];
} CursorBackupTex;

extern CursorBackupTex g_gtmenu_cursor_backup_tex;
extern unsigned char *g_gtmenu_pkt_ptr;

void cursor_save_bg(void *ot, int x, int y, int field)
{
    if (field < 0) {
        register CursorBackupSprtPrim *p __asm__("$3") = (CursorBackupSprtPrim *)g_gtmenu_pkt_ptr;
        register CursorBackupSprtPrim *q __asm__("$4");
        g_gtmenu_pkt_ptr = (unsigned char *)(p + 1);
        {
            register unsigned int prev_prim __asm__("$4");
            __asm__ volatile (
                "lwl %0, 2(%1)\n\t"
                "swl %2, 2(%1)\n\t"
                "swl %0, 2(%3)"
                : "=&r"(prev_prim)
                : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
                : "memory"
            );
        }
        q = p;
        __asm__ ("" : "=r"(q) : "0"(q));
        p->len = 4;
        q->code = 0x80000000U;
        q->x = x;
        q->y = y;
        q->uv = g_gtmenu_cursor_backup_tex.uv[0];
        q->clut = g_gtmenu_cursor_backup_tex.clut[0];
        q->w = 32;
        q->h = 32;
    } else {
        int i;

        for (i = 0; i < 34; i += 2) {
            register CursorBackupSprtPrim *p __asm__("$3") = (CursorBackupSprtPrim *)g_gtmenu_pkt_ptr;
            register CursorBackupSprtPrim *q __asm__("$4");
            g_gtmenu_pkt_ptr = (unsigned char *)(p + 1);
            {
                register unsigned int prev_prim __asm__("$4");
                __asm__ volatile (
                    "lwl %0, 2(%1)\n\t"
                    "swl %2, 2(%1)\n\t"
                    "swl %0, 2(%3)"
                    : "=&r"(prev_prim)
                    : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
                    : "memory"
                );
            }
            q = p;
            __asm__ ("" : "=r"(q) : "0"(q));
            p->len = 4;
            q->code = 0x80000000U;
            q->x = x;
            q->y = (y & -2) + i + field;
            q->uv = g_gtmenu_cursor_backup_tex.uv[field];
            q->clut = g_gtmenu_cursor_backup_tex.clut[field] + i + field;
            q->w = 32;
            q->h = 1;
        }
    }
}
