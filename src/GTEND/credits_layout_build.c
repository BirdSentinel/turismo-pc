#include "credits.h"

typedef struct {
    int type;
    char *str;
} CreditSrc;
extern CreditSrc k_gtend_credits_source_table[];
#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtend_credits_source_count = 296;
int g_gtend_credits_item_count = 296;
#else
int g_gtend_credits_source_count = 270;
int g_gtend_credits_item_count = 270;
#endif
int g_gtend_credits_total_height = 0;
extern CreditItem credit_items[];
int font_measure_string_gtend(int, char *);

void credits_layout_build(void)
{
    int i;
    g_gtend_credits_item_count = 0;
    g_gtend_credits_total_height = 0;
    for (i = 0; i < g_gtend_credits_source_count; i++) {
        if (k_gtend_credits_source_table[i].type == 9) {
            break;
        }
        if (k_gtend_credits_source_table[i].type == 8) {
#if defined(VERSION_EU)
            g_gtend_credits_total_height += 62;
#elif defined(VERSION_US)
            g_gtend_credits_total_height += 82;
#else
            g_gtend_credits_total_height += 104;
#endif
            continue;
        }
        credit_items[g_gtend_credits_item_count].type = k_gtend_credits_source_table[i].type;
        credit_items[g_gtend_credits_item_count].str = k_gtend_credits_source_table[i].str;
        switch (k_gtend_credits_source_table[i].type) {
#if defined(VERSION_EU)
        case 0: g_gtend_credits_total_height += 210; credit_items[g_gtend_credits_item_count].font = 3; break;
        case 1: g_gtend_credits_total_height += 58;  credit_items[g_gtend_credits_item_count].font = 3; break;
        case 2: g_gtend_credits_total_height += 14;  credit_items[g_gtend_credits_item_count].font = 3; break;
        case 3: g_gtend_credits_total_height += 2;   credit_items[g_gtend_credits_item_count].font = 2; break;
        case 4:
        case 6: g_gtend_credits_total_height += 60;  credit_items[g_gtend_credits_item_count].font = 3; break;
        case 5:
        case 7: g_gtend_credits_total_height += 14;  credit_items[g_gtend_credits_item_count].font = 2; break;
#elif defined(VERSION_US)
        case 0: g_gtend_credits_total_height += 240; credit_items[g_gtend_credits_item_count].font = 3; break;
        case 1: g_gtend_credits_total_height += 76;  credit_items[g_gtend_credits_item_count].font = 3; break;
        case 2: g_gtend_credits_total_height += 20;  credit_items[g_gtend_credits_item_count].font = 3; break;
        case 3: g_gtend_credits_total_height += 4;   credit_items[g_gtend_credits_item_count].font = 2; break;
        case 4:
        case 6: g_gtend_credits_total_height += 84;  credit_items[g_gtend_credits_item_count].font = 3; break;
        case 5:
        case 7: g_gtend_credits_total_height += 20;  credit_items[g_gtend_credits_item_count].font = 2; break;
#else
        case 0: g_gtend_credits_total_height += 500; credit_items[g_gtend_credits_item_count].font = 3; break;
        case 1: g_gtend_credits_total_height += 104; credit_items[g_gtend_credits_item_count].font = 3; break;
        case 2: g_gtend_credits_total_height += 26;  credit_items[g_gtend_credits_item_count].font = 3; break;
        case 3: g_gtend_credits_total_height += 6;   credit_items[g_gtend_credits_item_count].font = 2; break;
        case 4:
        case 6: g_gtend_credits_total_height += 104; credit_items[g_gtend_credits_item_count].font = 3; break;
        case 5:
        case 7: g_gtend_credits_total_height += 26;  credit_items[g_gtend_credits_item_count].font = 2; break;
#endif
        }
        switch (credit_items[g_gtend_credits_item_count].font) {
        case 2:
#if defined(VERSION_US) || defined(VERSION_EU)
            credit_items[g_gtend_credits_item_count].h = 20;
#else
            credit_items[g_gtend_credits_item_count].h = 19;
#endif
            break;
        case 3:
            credit_items[g_gtend_credits_item_count].h = 26;
            break;
        default:
#if defined(VERSION_US) || defined(VERSION_EU)
            credit_items[g_gtend_credits_item_count].h = 20;
#else
            credit_items[g_gtend_credits_item_count].h = 19;
#endif
            break;
        }
        credit_items[g_gtend_credits_item_count].y = g_gtend_credits_total_height;
        credit_items[g_gtend_credits_item_count].w = font_measure_string_gtend(credit_items[g_gtend_credits_item_count].font, credit_items[g_gtend_credits_item_count].str);
        credit_items[g_gtend_credits_item_count].x = 608 - credit_items[g_gtend_credits_item_count].w;
        switch (k_gtend_credits_source_table[i].type) {
#if defined(VERSION_EU)
        case 0: g_gtend_credits_total_height += 88; break;
        case 1: case 2: case 4: g_gtend_credits_total_height += 26; break;
        case 6:
            g_gtend_credits_total_height += 26;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
        case 3: case 5: g_gtend_credits_total_height += 12; break;
        case 7:
            g_gtend_credits_total_height += 12;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
#elif defined(VERSION_US)
        case 0: g_gtend_credits_total_height += 100; break;
        case 1: case 2: case 4: g_gtend_credits_total_height += 26; break;
        case 6:
            g_gtend_credits_total_height += 26;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
        case 3: case 5: g_gtend_credits_total_height += 12; break;
        case 7:
            g_gtend_credits_total_height += 12;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
#else
        case 0: g_gtend_credits_total_height += 100; break;
        case 1: case 2: case 4: g_gtend_credits_total_height += 25; break;
        case 6:
            g_gtend_credits_total_height += 25;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
        case 3: case 5: g_gtend_credits_total_height += 13; break;
        case 7:
            g_gtend_credits_total_height += 13;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
#endif
        }
        g_gtend_credits_item_count++;
    }
}
