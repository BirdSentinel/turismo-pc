/* The menu's BGM sequence files, and Japan's loader of one into the BGM sequence. */
#include "sequence.h"

extern const char g_bgm_seq_0[];
extern const char g_bgm_seq_1[];
extern const char g_bgm_seq_2[];
extern const char g_bgm_seq_3[];
extern const char g_bgm_seq_4[];
extern const char g_bgm_seq_5[];
extern const char g_bgm_seq_6[];
extern const char g_bgm_seq_7[];
extern const char g_bgm_seq_8[];
extern const char g_bgm_seq_9[];
extern const char g_bgm_seq_10[];
extern const char g_bgm_seq_11[];
extern const char g_bgm_seq_12[];
extern const char g_bgm_seq_13[];
char *bgm_seq_names[14] = {
    (char *)g_bgm_seq_0, (char *)g_bgm_seq_1, (char *)g_bgm_seq_2, (char *)g_bgm_seq_3, (char *)g_bgm_seq_4, (char *)g_bgm_seq_5, (char *)g_bgm_seq_6,
    (char *)g_bgm_seq_7, (char *)g_bgm_seq_8, (char *)g_bgm_seq_9, (char *)g_bgm_seq_10, (char *)g_bgm_seq_11, (char *)g_bgm_seq_12, (char *)g_bgm_seq_13,
};
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern int bgm_current;
extern char bgm_seq[];
extern int inst_bank;
int menu_seq_find();
int gtmenu_seq_init_gtmenu();

void bgm_change(int idx)
{
    int cur;
    int bank;
    int data;

    cur = bgm_current;
    bank = inst_bank;
    if (idx != cur) {
        data = menu_seq_find((int)bgm_seq_names[idx]);
        seq_bank_relocate((struct SeqBank *)data);
        gtmenu_seq_init_gtmenu((int)bgm_seq, data + 0xc, bank);
        bgm_current = idx;
    }
}
#endif

static const char g_bgm_seq_13[12] = "nissan.seq";
static const char g_bgm_seq_12[8] = "che.seq";
static const char g_bgm_seq_11[12] = "toyota.seq";
static const char g_bgm_seq_10[12] = "mazda.seq";
static const char g_bgm_seq_9[12] = "honda.seq";
static const char g_bgm_seq_8[12] = "subaru.seq";
static const char g_bgm_seq_7[8] = "tvr.seq";
static const char g_bgm_seq_6[12] = "mitsu.seq";
static const char g_bgm_seq_5[8] = "chr.seq";
static const char g_bgm_seq_4[12] = "aston.seq";
static const char g_bgm_seq_3[12] = "wash.seq";
static const char g_bgm_seq_2[8] = "gtf.seq";
static const char g_bgm_seq_1[8] = "map.seq";
static const char g_bgm_seq_0[12] = "home.seq";
