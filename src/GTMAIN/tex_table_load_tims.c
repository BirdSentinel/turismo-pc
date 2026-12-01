#include "tex_table.h"

struct TexEntry { char name[16]; int offset; };
struct TexList { unsigned int count; struct TexEntry entries[1]; };
extern int g_gtmain_tex_slot_array_ptr;
extern int g_gtmain_tex_slot_count;
char *crt_strcpy(char *, char *);
char *tim_upload_clut(struct TexSlot *, char *, char *);
char *tim_upload_pixels(struct TexSlot *, char *, char *);

void tex_table_load_tims(struct TexList *list)
{
    unsigned int i;
    struct TexSlot *slot;
    char *name;
    char *p;

    for (i = 0; i < list->count; i++) {
        name = (char *)(i * 20 + (int)list);
        name += 4;
        __asm__ ("" : : "r" (name), "r" (i * 20));
        slot = &((struct TexSlot *)g_gtmain_tex_slot_array_ptr)[i];
        crt_strcpy(slot->name, name);
        p = (char *)list + list->entries[i].offset;
        tim_upload_pixels(slot, tim_upload_clut(slot, p + 8, p), p);
    }
    g_gtmain_tex_slot_count = i;
}
