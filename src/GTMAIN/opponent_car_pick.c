#include "car_color.h"
extern int car_paint_count(int);
extern int random_next(int *);
extern int car_color_table(int);
extern int color_code(int, struct CarColorTable *);
extern int car_color_group(int);

extern int ptr_list_length(int *);
extern void *car_code_by_index(int);
extern int find_car_index_by_code(int);

void pick_opponent_cars(int *out, char **list, int count, void *rng, int excluded, char ***lists)
{
    char used[8];
    short idx[8];
    int n;
    int size;
    int i;
    int j;
    int k;
    int index;
    int ch;
    int value;
    int c0;
    int key;
    int v;
    int swapped;

    n = 5;
    c0 = *(unsigned char *)car_code_by_index(excluded);
    size = ptr_list_length((int *)list);
    if (count < 6)
        n = count;
    for (i = 0; i < n; i++) {
        if (lists) {
            list = lists[i];
            size = ptr_list_length((int *)list);
        }
        random_next(rng);
        j = 0;
        do {
            index = (unsigned int)random_next(rng) % size;
            ch = *list[index];
            value = find_car_index_by_code((int)list[index]);
            if (value < 0) {
                value = 0;
                continue;
            }
            if (ch == (char)c0 || value == excluded)
                continue;
            for (k = 0; k < i; k++) {
                if (used[k] == ch || out[k] == value)
                    break;
            }
            if (k == i)
                break;
        } while (++j < 256);
        idx[i] = index;
        used[i] = ch;
        out[i] = value;
    }
    if (i < count) {
        j = 5;
        do {
            out[i] = out[(unsigned int)random_next(rng) % j];
        } while (++i < count);
    }
    for (i = 0; i < n; i++) {
        key = idx[i];
        v = out[i];
        for (j = i; j < n; j++) {
            if (idx[j] < key) {
                swapped = key;
                key = idx[j];
                idx[j] = swapped;
                swapped = v;
                v = out[j];
                out[j] = swapped;
            }
        }
        idx[i] = key;
        out[i] = v;
    }
}

void pick_opponent_car_colors(int *out, int *in, int count, void *rng, int excluded)
{
    char used[count];
    int i;

    for (i = 0; i < count; i++) {
        int key = in[i];
        int attempt = 0;
        int size = car_paint_count(key);
        struct CarColorTable *first = (struct CarColorTable *)car_color_table(key);
        int single = size < 2;
        int index;
        int ch;
        do {
            int raw;
            int j;
            index = (unsigned int)random_next(rng) % size;
            raw = color_code(index, first);
            ch = car_color_group(raw);
            if (single)
                break;
            if (raw == '-' || ch == excluded)
                continue;
            for (j = 0; j < i; j++) {
                if (used[j] == ch)
                    break;
            }
            if (j == i)
                break;
        } while (++attempt < 256);
        used[i] = ch;
        out[i] = index;
    }
}
