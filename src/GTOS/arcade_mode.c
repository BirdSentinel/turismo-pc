extern int g_gtos_arcade_seq_inst_bank;
extern char g_gtos_arcade_inst_bank_buf[];
void load_seq_bank();

static void arcade_load_seq_bank(void)
{
    int v1;

    v1 = (int)g_gtos_arcade_inst_bank_buf;
    load_seq_bank(v1, (int)(g_gtos_arcade_inst_bank_buf + 28672), 0x1000);
    g_gtos_arcade_seq_inst_bank = v1;
}

#include <sys/types.h>
#include <stdio.h>
#include "carcade.h"
#include "sequence_bank.h"
#include "texture_sprite.h"

#if defined(VERSION_US)
extern TextureSprite g_gtos_arcade_maker_sprites_us[12];
unsigned char g_gtos_lang_badge_uv_table_us[32] = {
    0x00, 0x00, 0x30, 0x00, 0x60, 0x00, 0x90, 0x00,
    0xc0, 0x00, 0x00, 0x10, 0x30, 0x10, 0x60, 0x10,
    0x90, 0x10, 0xc0, 0x10, 0x00, 0x20, 0x30, 0x20,
    0x60, 0x20, 0x90, 0x20, 0xc0, 0x20, 0x00, 0x30,
};
extern unsigned char g_gtos_us_session_state_base[];
#define MENU_SPRITES g_gtos_arcade_maker_sprites_us
#define LANG_UV_TBL g_gtos_lang_badge_uv_table_us
#define CFG_BASE g_gtos_us_session_state_base
#elif defined(VERSION_EU)
extern TextureSprite g_gtos_arcade_maker_sprites_eu[];
unsigned char g_gtos_lang_badge_uv_table_eu[32] = {
    0x00, 0x00, 0x30, 0x00, 0x60, 0x00, 0x90, 0x00,
    0xc0, 0x00, 0x00, 0x10, 0x30, 0x10, 0x60, 0x10,
    0x90, 0x10, 0xc0, 0x10, 0x00, 0x20, 0x30, 0x20,
    0x60, 0x20, 0x90, 0x20, 0xc0, 0x20, 0x00, 0x30,
};
extern unsigned char g_gtos_eu_session_state_base[];
#define MENU_SPRITES g_gtos_arcade_maker_sprites_eu
#define LANG_UV_TBL g_gtos_lang_badge_uv_table_eu
#define CFG_BASE g_gtos_eu_session_state_base
#endif

extern struct SeqBank *g_gtos_arcade_seq_bank;
extern signed char g_gtos_arcade_seq_playing;
extern signed char g_gtos_arcade_car_color_cnt[10][4];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern TextureSprite g_gtos_arcade_jp_class_sprs[3];
#endif
extern int g_gtos_carcade_p2_stage_buf;
extern int g_gtos_carcade_p1_stage_buf;
extern char g_gtos_arcade_bonus_course_sprs[];
extern TextureSprite g_gtos_arcade_mode_banner_sprs[3];
extern char g_gtos_arcade_course_sprs[];
extern int g_gtos_arcade_file_archive;
extern char g_gtos_preview_movie_ring_q[];
extern int g_gtos_preview_movie_dct_buf;
extern int g_gtos_preview_movie_rl_buf;
extern char g_gtos_arcade_seq_bank_buf[];
extern char g_gtos_arcade_archive_buf[];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern int g_gtos_arcade_archive_size;
#else
extern unsigned char g_gtos_us_selected_language;
extern char g_gtos_localized_course_str_buf[];
extern char g_gtos_loc_strings_buf[];
#endif
extern char g_gtos_p1_car_model_buf[];

int arcade_car_index();
int cd_load_file_retry(int, int, int, int);
void cd_set_mode();
void arc_unpack_entry();
void load_tim();
int car_color_count();
int crt_getenv();

void arcade_load_assets(void)
{
    short xs[3] = { 864, 864, 832 };
    short ys[3] = { 256, 344, 384 };
    int fd;
    int file;
    int i;
#if defined(VERSION_US) || defined(VERSION_EU)
    int cx, cy;

    cd_set_mode(0x80);
    carcade_read_index();
    fd = cd_load_file_retry(crt_getenv("arcade.file"), (int)g_gtos_arcade_archive_buf, 0, 0);

    arc_unpack_entry(fd, 0x48, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x00f003c0, -1, 0x006003c0, -1, 1);
    arc_unpack_entry(fd, 0x2f, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x00ff0300, -1, 0x00000300, -1, 1);
    arc_unpack_entry(fd, 0x4a, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x01f003c0, -1, 0x010003c0, -1, 1);
    arc_unpack_entry(fd, 0x49, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x01f00240, -1, 0x01000240, -1, 1);

    file = 0x4b;
    {
        TextureSprite *sp = (TextureSprite *)g_gtos_arcade_course_sprs;
        register int col __asm__("$16");
        register int tx __asm__("$18");
        register int ty __asm__("$17");
        for (i = 0; i < 8; i++) {
            register int t __asm__("$2");
            register int m __asm__("$2");
            arc_unpack_entry(fd, file, g_gtos_p1_car_model_buf, 0);
            col = i & 3;
            cx = (col << 4) + 896;
            cy = (i >> 2) + 504;
            t = col << 5;
            __asm__ volatile ("" : "=r"(t) : "0"(t));
            tx = t + 704;
            { int b = i & 4; m = (b >> 2) * 88; }
            __asm__ volatile ("" : "=r"(m) : "0"(m));
            ty = m + 256;
            __asm__ volatile ("" : "=r"(tx), "=r"(ty) : "0"(tx), "1"(ty));
            load_tim(g_gtos_p1_car_model_buf, cx | (cy << 16), -1, tx | (ty << 16), -1, 1);
            sp[i].tpage = (col >> 1) + 27;
            sp[i].uvclut = ((tx << 2) & 0xff) | ((ty & 0xff) << 8) | (((cx >> 4) | (cy << 6)) << 16);
            sp[i].w = 120;
            sp[i].h = 88;
            sp[i].wh = (88 << 16) | 120;
            file++;
            __asm__ volatile ("" :: "r"(tx), "r"(ty));
        }
    }

    file = 0x53;
    {
        int c_clut;
        register TextureSprite *sp __asm__("$16");
        register int c_y __asm__("$21");
        short *xp;
        int tx, ty;
        i = 0;
        c_clut = 0x6c00;
        sp = (TextureSprite *)g_gtos_arcade_bonus_course_sprs;
        c_y = 0x01b00000;
        xp = xs;
        for (; i < 3; ) {
            unsigned int wh;
            unsigned int clut_word;
            arc_unpack_entry(fd, file, g_gtos_p1_car_model_buf, 0);
            load_tim(g_gtos_p1_car_model_buf, c_y | 0x3a0, -1, (tx = xp[0]) | ((ty = xp[4]) << 16), -1, 1);
            file++;
            xp++;
            i++;
            wh = (88 << 16) | 120;
            __asm__ volatile ("" : "=r"(wh) : "0"(wh));
            clut_word = c_clut | 0x3a;
            c_clut += 64;
            sp->tpage = 29;
            sp->uvclut = ((tx << 2) & 0xff) | ((ty & 0xff) << 8) | (clut_word << 16);
            sp->w = 120;
            sp->h = 88;
            sp->wh = wh;
            __asm__ volatile ("" : "=r"(c_y) : "0"(c_y));
            c_y += 0x10000;
            __asm__ ("" :: "r"(tx), "r"(ty));
            sp++;
        }
    }

    {
        register unsigned char *cfg __asm__("$6") = CFG_BASE;
        __asm__ volatile ("" : "=r"(cfg) : "0"(cfg));
        if (cfg[61] == 0) {
            MENU_SPRITES[0] = MENU_SPRITES[10];
        }
        if (cfg[61] >= 2) {
            register int tp15 __asm__("$9");
            register unsigned int mask __asm__("$8");
            register unsigned char *session_cfg __asm__("$7");
            register unsigned char *uv_tbl __asm__("$6");
            register TextureSprite *sp __asm__("$5");
            i = 0;
            tp15 = 15;
            mask = 0xffff0000;
            session_cfg = cfg;
            __asm__ volatile ("" : "=r"(tp15), "=r"(mask), "=r"(session_cfg) : "0"(tp15), "1"(mask), "2"(session_cfg));
            uv_tbl = LANG_UV_TBL;
            sp = &MENU_SPRITES[23];
            __asm__ volatile ("" : "=r"(uv_tbl), "=r"(sp) : "0"(uv_tbl), "1"(sp));
            for (; i < 4; i++) {
                int idx;
                unsigned char *uv;
                sp->tpage = tp15;
                idx = (i << 1) + ((session_cfg[61] - 2) << 3);
                __asm__ ("" : "=r"(idx) : "0"(idx));
                uv = (unsigned char *)(idx + (int)uv_tbl);
                sp->uvclut = (sp->uvclut & mask) | (uv[0] | (((uv[1] + 96) & 0xff) << 8));
                sp++;
            }
        }
    }

    {
        register char *buf __asm__("$20");
        TextureSprite *sp;
        int ty;
        i = 0;
        buf = g_gtos_p1_car_model_buf;
        sp = g_gtos_arcade_mode_banner_sprs;
        file = (g_gtos_us_selected_language + 1) * 3 + 0x30;
        for (; i < 3; i++) {
            int m1 = -1;
            int one = 1;
            arc_unpack_entry(fd, file, buf, 0);
            cx = ((i & 3) << 4) + 896;
            cy = (i >> 2) + 506;
            ty = i * 25;
            load_tim(buf, cx | (cy << 16), -1, 960 | (ty << 16), m1, one);
            sp[i].tpage = 15;
            sp[i].uvclut = ((ty & 0xff) << 8) | (((cx >> 4) | (cy << 6)) << 16);
            sp[i].w = 208;
            sp[i].h = 25;
            sp[i].wh = (25 << 16) | 208;
            file++;
        }
        arc_unpack_entry(fd, 0x56, buf, 0);
        load_tim(buf, 0x01f00380, -1, 0x01000340, -1, 1);
    }

    arc_unpack_entry(fd, 0x58, g_gtos_arcade_seq_bank_buf, 0);
    {
        register struct SeqBank *seq __asm__("$2") = seq_bank_relocate((struct SeqBank *)g_gtos_arcade_seq_bank_buf);
        register int a0_fd __asm__("$4");
        register char *a2_buf __asm__("$6");
        register int a3_z __asm__("$7");
        register int blk __asm__("$19");
        register int data_last __asm__("$16");
        register int second_stage_buf __asm__("$17");
        register int k __asm__("$18");
        register int *qp __asm__("$20");
        register const char *top_fmt __asm__("$4");
        register char *top_arg __asm__("$5");
        register int lang_off __asm__("$16");

        a0_fd = fd;
        a2_buf = g_gtos_localized_course_str_buf;
        a3_z = 0;
        __asm__ volatile ("" : "=r"(a0_fd), "=r"(a2_buf), "=r"(a3_z) : "0"(a0_fd), "1"(a2_buf), "2"(a3_z));
        blk = 0x20000;
        k = 0;
        lang_off = g_gtos_us_selected_language;
        __asm__ volatile ("" : "=r"(blk), "=r"(k), "=r"(lang_off) : "0"(blk), "1"(k), "2"(lang_off));
        qp = (int *)g_gtos_preview_movie_ring_q;
        __asm__ volatile ("" : "=r"(qp) : "0"(qp));
        g_gtos_arcade_seq_bank = seq;
        g_gtos_arcade_seq_playing = 0;
        __asm__ volatile ("" : "=r"(lang_off) : "0"(lang_off) : "memory");
        lang_off = (lang_off + 1) << 1;
        arc_unpack_entry(a0_fd, lang_off + 0x59, a2_buf, a3_z);
        arc_unpack_entry(fd, lang_off + 0x5a, g_gtos_loc_strings_buf, 0);

        top_fmt = "data top  adr = %x\n";
        top_arg = g_gtos_arcade_archive_buf;
        __asm__ volatile ("" : "=r"(top_fmt), "=r"(top_arg) : "0"(top_fmt), "1"(top_arg));
        data_last = *(int *)(g_gtos_arcade_seq_bank_buf + 0x6244);
        __asm__ volatile ("" : "=r"(data_last) : "0"(data_last));
        {
            register int align_base __asm__("$2") = (int)(g_gtos_arcade_inst_bank_buf + 0x7000) + 3;
            __asm__ volatile ("" : "=r"(align_base) : "0"(align_base) : "memory");
            g_gtos_arcade_file_archive = fd;
            __asm__ volatile ("" : "=r"(align_base) : "0"(align_base) : "memory");
            data_last = data_last + align_base;
        }
        {
            register int m4 __asm__("$2") = -4;
            __asm__ volatile ("" : "=r"(data_last) : "0"(data_last));
            data_last = data_last & m4;
        }
        second_stage_buf = data_last + blk;
        g_gtos_carcade_p1_stage_buf = data_last;
        g_gtos_carcade_p2_stage_buf = second_stage_buf;
        printf(top_fmt, top_arg);
        printf("data last adr = %x\n", data_last);
        printf("temp  1st adr = %x\n", second_stage_buf);
        printf("temp last adr = %x\n", data_last + 0x40000);

        data_last = second_stage_buf + blk;
        do {
            printf("movie read queue  %d : <%x>\n", k, data_last);
            *qp = data_last;
            data_last += 0x2760;
            k++;
            qp++;
        } while (k < 4);
        {
            register int aligned __asm__("$3") = data_last + 3;
            register int m4 __asm__("$2");
            __asm__ volatile ("" : "=r"(aligned) : "0"(aligned));
            m4 = -4;
            data_last = aligned & m4;
        }
        g_gtos_preview_movie_rl_buf = data_last;
        printf("movie run level queue <%x>\n", data_last);
        {
            const char *fmt = "movie DCT queue <%x>\n";
            register int dct_off __asm__("$5");
            int dct;
            __asm__ volatile ("" : "=r"(fmt) : "0"(fmt));
            dct_off = 0x10000;
            dct = data_last + dct_off;
            g_gtos_preview_movie_dct_buf = dct;
            printf(fmt, dct);
        }
    }

    {
        int r;
        signed char *row = &g_gtos_arcade_car_color_cnt[0][0];
        for (r = 0; r < 10; r++) {
            int c;
            register signed char *p __asm__("$16");
            c = 0;
            p = row;
            for (; c < 4; c++) {
                *p++ = car_color_count(arcade_car_index(r, c));
            }
            row += 4;
        }
    }
#else
    int cx, cy, tx, ty;

    cd_set_mode(0x80);
    carcade_read_index();
    fd = cd_load_file_retry(crt_getenv("arcade.file"), (int)g_gtos_arcade_archive_buf, 0, 0);

    arc_unpack_entry(fd, 0x2e, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x00ff0300, -1, 0x00000300, -1, 1);
    arc_unpack_entry(fd, 0x36, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x01f003c0, -1, 0x010003c0, -1, 1);
    arc_unpack_entry(fd, 0x35, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x01f00240, -1, 0x01000240, -1, 1);

    file = 0x37;
    {
        TextureSprite *sp = (TextureSprite *)g_gtos_arcade_course_sprs;
        int col;
        for (i = 0; i < 8; i++) {
            arc_unpack_entry(fd, file, g_gtos_p1_car_model_buf, 0);
            col = i & 3;
            cx = (col << 4) + 896;
            cy = (i >> 2) + 504;
            tx = (col << 5) + 704;
            ty = ((i & 4) >> 2) * 88 + 256;
            load_tim(g_gtos_p1_car_model_buf, cx | (cy << 16), -1, tx | (ty << 16), -1, 1);
            sp[i].tpage = (col >> 1) + 27;
            sp[i].uvclut = ((tx << 2) & 0xff) | ((ty & 0xff) << 8) | (((cx >> 4) | (cy << 6)) << 16);
            sp[i].w = 120;
            sp[i].h = 88;
            sp[i].wh = (88 << 16) | 120;
            file++;
        }
    }

    file = 0x3f;
    {
        int c_clut;
        register TextureSprite *sp __asm__("$16");
        register int c_y __asm__("$21");
        short *xp;
        i = 0;
        c_clut = 0x6c00;
        sp = (TextureSprite *)g_gtos_arcade_bonus_course_sprs;
        c_y = 0x01b00000;
        xp = xs;
        for (; i < 3; ) {
            unsigned int wh;
            unsigned int clut_word;
            arc_unpack_entry(fd, file, g_gtos_p1_car_model_buf, 0);
            load_tim(g_gtos_p1_car_model_buf, c_y | 0x3a0, -1, (tx = xp[0]) | ((ty = xp[4]) << 16), -1, 1);
            file++;
            xp++;
            i++;
            wh = (88 << 16) | 120;
            __asm__ volatile ("" : "=r"(wh) : "0"(wh));
            clut_word = c_clut | 0x3a;
            c_clut += 64;
            sp->tpage = 29;
            sp->uvclut = ((tx << 2) & 0xff) | ((ty & 0xff) << 8) | (clut_word << 16);
            sp->w = 120;
            sp->h = 88;
            sp->wh = wh;
            __asm__ volatile ("" : "=r"(c_y) : "0"(c_y));
            c_y += 0x10000;
            sp++;
        }
    }

    file = 0x2f;
    {
        TextureSprite *sp = g_gtos_arcade_mode_banner_sprs;
        for (i = 0; i < 3; i++) {
            arc_unpack_entry(fd, file, g_gtos_p1_car_model_buf, 0);
            cx = ((i & 3) << 4) + 896;
            cy = (i >> 2) + 506;
            ty = i * 25;
            load_tim(g_gtos_p1_car_model_buf, cx | (cy << 16), -1, 960 | (ty << 16), -1, 1);
            sp[i].tpage = 15;
            sp[i].uvclut = ((ty & 0xff) << 8) | (((cx >> 4) | (cy << 6)) << 16);
            sp[i].w = 208;
            sp[i].h = 25;
            sp[i].wh = (25 << 16) | 208;
            file++;
        }
    }

    file = 0x32;
    {
        register int one __asm__("$22");
        register TextureSprite *sp __asm__("$18");
        i = 0;
        one = 1;
        sp = g_gtos_arcade_jp_class_sprs;
        for (; i < 3; i++) {
            arc_unpack_entry(fd, file, g_gtos_p1_car_model_buf, 0);
            cx = ((i & 3) << 4) + 896;
            cy = (i >> 2) + 507;
            ty = i * 32;
            { register int m1_l4 __asm__("$8") = -1; load_tim(g_gtos_p1_car_model_buf, cx | (cy << 16), -1, 1012 | (ty << 16), m1_l4, one); }
            sp->tpage = 15;
            { int uv = ((ty & 0xff) << 8) | 0xd0; sp->uvclut = uv | (((cx >> 4) | (cy << 6)) << 16); }
            sp->w = 48;
            sp->h = 32;
            sp->wh = (32 << 16) | 48;
            file++;
            sp++;
        }
    }

    arc_unpack_entry(fd, 0x42, g_gtos_p1_car_model_buf, 0);
    { register void *a0 __asm__("$4") = g_gtos_p1_car_model_buf; register int a1 __asm__("$5") = 0x01f00380; register int a2 __asm__("$6") = -1; register int a3 __asm__("$7") = 0x01000340; register int m1 __asm__("$2"); __asm__ volatile ("" : "=r"(a0), "=r"(a1), "=r"(a2), "=r"(a3) : "0"(a0), "1"(a1), "2"(a2), "3"(a3)); m1 = -1; load_tim(a0, a1, a2, a3, m1, 1); }
    arc_unpack_entry(fd, 0x43, g_gtos_arcade_seq_bank_buf, 0);
    {
        register struct SeqBank *seq __asm__("$2") = seq_bank_relocate((struct SeqBank *)g_gtos_arcade_seq_bank_buf);
        register int blk __asm__("$19");
        register int data_last __asm__("$16");
        register int second_stage_buf __asm__("$17");
        register int k __asm__("$18");
        register int *qp __asm__("$20");
        register const char *top_fmt __asm__("$4");
        register char *top_arg __asm__("$5");
        blk = 0x20000;
        __asm__ volatile ("" : "=r"(blk) : "0"(blk));
        top_fmt = "data top  adr = %x\n";
        top_arg = g_gtos_arcade_archive_buf;
        __asm__ volatile ("" : "=r"(top_fmt), "=r"(top_arg) : "0"(top_fmt), "1"(top_arg));
        data_last = g_gtos_arcade_archive_size;
        __asm__ volatile ("" : "=r"(data_last) : "0"(data_last));
        qp = (int *)g_gtos_preview_movie_ring_q;
        __asm__ volatile ("" : "=r"(qp) : "0"(qp));
        g_gtos_arcade_seq_bank = seq;
        {
            register int align_base __asm__("$2") = (int)(g_gtos_arcade_inst_bank_buf + 0x7000) + 3;
            __asm__ volatile ("" : "=r"(align_base) : "0"(align_base) : "memory");
            g_gtos_arcade_seq_playing = 0;
            g_gtos_arcade_file_archive = fd;
            __asm__ volatile ("" : "=r"(align_base) : "0"(align_base) : "memory");
            data_last = data_last + align_base;
        }
        {
            register int m4 __asm__("$2") = -4;
            __asm__ volatile ("" : "=r"(data_last) : "0"(data_last));
            data_last = data_last & m4;
        }
        second_stage_buf = data_last + blk;
        g_gtos_carcade_p1_stage_buf = data_last;
        g_gtos_carcade_p2_stage_buf = second_stage_buf;
        printf(top_fmt, top_arg);
        printf("data last adr = %x\n", data_last);
        printf("temp  1st adr = %x\n", second_stage_buf);
        printf("temp last adr = %x\n", data_last + 0x40000);

        data_last = second_stage_buf + blk;
        for (k = 0; k < 4; k++) {
            printf("movie read queue  %d : <%x>\n", k, data_last);
            *qp = data_last;
            data_last += 0x2760;
            qp++;
        }
        {
            register int aligned __asm__("$3") = data_last + 3;
            register int m4 __asm__("$2");
            __asm__ volatile ("" : "=r"(aligned) : "0"(aligned));
            m4 = -4;
            data_last = aligned & m4;
        }
        g_gtos_preview_movie_rl_buf = data_last;
        printf("movie run level queue <%x>\n", data_last);
        {
            const char *fmt = "movie DCT queue <%x>\n";
            register int dct_off __asm__("$5");
            int dct;
            __asm__ volatile ("" : "=r"(fmt) : "0"(fmt));
            dct_off = 0x10000;
            dct = data_last + dct_off;
            g_gtos_preview_movie_dct_buf = dct;
            printf(fmt, dct);
        }
    }

    {
        int r;
        signed char *row = &g_gtos_arcade_car_color_cnt[0][0];
        for (r = 0; r < 10; r++) {
            int c;
            register signed char *p __asm__("$16");
            c = 0;
            p = row;
            for (; c < 4; c++) {
                *p++ = car_color_count(arcade_car_index(r, c));
            }
            row += 4;
        }
    }
#endif
}

#include "menu_command.h"

extern char *k_gtos_course_id_strs_normal[];
extern char *k_gtos_course_id_strs_hifi[];
extern signed char g_gtos_exec_arcade_mode;
extern signed char g_gtos_exec_course_id;
extern signed char g_gtos_exec_difficulty;
extern unsigned short g_gtos_exec_p1_car_id;
extern signed char g_gtos_exec_p1_car_color;
extern signed char g_gtos_exec_p1_gear_type;
extern signed char g_gtos_exec_p1_drift_flag;
extern unsigned short g_gtos_exec_p2_car_id;
extern signed char g_gtos_exec_p2_car_color;
extern signed char g_gtos_exec_p2_gear_type;
extern signed char g_gtos_exec_p2_drift_flag;
#ifdef VERSION_EU
int course_index(int);
#else
int course_index(int);
#endif
int arcade_car_index(int, int);
#ifdef VERSION_US
int machine_name(int);
#elif defined(VERSION_EU)
int machine_name(int);
#else
int car_display_name(int);
#endif
int printf();

static void arcade_setup_race(void)
{
    signed char *dst = &g_gtos_exec_course_id;
    signed char mode = g_gtos_menu_cmd.mode;
    g_gtos_exec_arcade_mode = mode;
    g_gtos_exec_difficulty = g_gtos_menu_cmd.selection;
    if (mode == 6) {
#ifdef VERSION_EU
        *dst = course_index((int)k_gtos_course_id_strs_hifi[g_gtos_menu_cmd.course]);
#else
        *dst = course_index((int)k_gtos_course_id_strs_hifi[g_gtos_menu_cmd.course]);
#endif
    } else {
#ifdef VERSION_EU
        *dst = course_index((int)k_gtos_course_id_strs_normal[g_gtos_menu_cmd.course]);
#else
        *dst = course_index((int)k_gtos_course_id_strs_normal[g_gtos_menu_cmd.course]);
#endif
    }
    g_gtos_exec_p1_car_id = arcade_car_index(g_gtos_menu_cmd.maker[0], g_gtos_menu_cmd.model[0]);
    g_gtos_exec_p2_car_id = arcade_car_index(g_gtos_menu_cmd.maker[1], g_gtos_menu_cmd.model[1]);
#ifdef VERSION_US
    printf("1p machine <%s>\n", (char *)machine_name(g_gtos_exec_p1_car_id));
#elif defined(VERSION_EU)
    printf("1p machine <%s>\n", (char *)machine_name(g_gtos_exec_p1_car_id));
#else
    printf("1p machine <%s>\n", (char *)car_display_name(g_gtos_exec_p1_car_id));
#endif
    g_gtos_exec_p1_gear_type = g_gtos_menu_cmd.gear[0];
    g_gtos_exec_p2_gear_type = g_gtos_menu_cmd.gear[1];
    g_gtos_exec_p1_car_color = g_gtos_menu_cmd.car_color[0];
    g_gtos_exec_p2_car_color = g_gtos_menu_cmd.car_color[1];
    g_gtos_exec_p1_drift_flag = g_gtos_menu_cmd.setting[0] != 0;
    g_gtos_exec_p2_drift_flag = g_gtos_menu_cmd.setting[1] != 0;
}

extern char g_gtos_quick_arcade_screen[];
extern char g_gtos_root_screen[];
extern char g_gtos_menu_ctx_storage[];

static void arcade_load_seq_bank(void);
void arcade_load_assets(void);
static void arcade_setup_race(void);
void root_screen_set_child(int);
void menu_first_screen(int, int);
int menu_run(void);
void music_file_init(void);
void cd_pause(int);

int arcade_mode_run(void)
{
    int result = -1;
    char *command;

    printf("arc main loop\n");
    command = &g_gtos_menu_cmd.command;
    *command = 0;
    root_screen_set_child((int)g_gtos_quick_arcade_screen);
    menu_first_screen((int)g_gtos_menu_ctx_storage, (int)g_gtos_root_screen);
    arcade_load_seq_bank();
    arcade_load_assets();
    music_file_init();
    cd_pause(1);
    menu_run();
    cd_pause(1);
    printf("stoped music\n");
    switch (*command) {
    case 2:
        printf("com :ending\n");
        result = 1;
        break;
    case 1:
        arcade_setup_race();
        printf("com : race\n");
        result = 0;
        break;
    case 0:
        printf("com : exit\n");
        break;
    }
    return result;
}
