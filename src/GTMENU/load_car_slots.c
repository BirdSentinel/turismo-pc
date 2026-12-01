/* Loads each distinct car of the slot list from car.file: its texture (entry 2n) goes to VRAM
 * with one CLUT per slot colour, its model (entry 2n+1) to a buffer the slots share. */
#include "car_file_config.h"

typedef struct {
    unsigned char data[32];
} CarSlotBlock;

/* tpage and clut first hold indices into the configured tables, then the values. */
typedef struct {
    unsigned short id;
    unsigned char color;
    unsigned char after_color_align;
    unsigned short clut;
    unsigned short tpage;
    void *model;
    CarSlotBlock blk0;
    CarSlotBlock blk1;
} CarSlot;

/* Texture image at +0x60, CLUTs from +0x8060 (0x200 bytes each). */
typedef struct {
    unsigned char header_padding[32];
    CarSlotBlock blk0;
    CarSlotBlock blk1;
} CarTexFile;

extern int car_file_base;

int car_assign_asset_slots(CarSlot *, int, int *, int *, int *, int *);
CarTexFile *car_file_load_entry(int, void *, int);
void car_tex_upload_image(CarTexFile *, int);
void car_tex_upload_clut(CarTexFile *, int, unsigned char);
void heap_free(void *);
void car_model_relocate_gtmenu(void *, int);

int load_car_slots(CarSlot *slots, int count, void **bufs, void *tex_buf)
{
    int ids[count];
    int tags[count];
    const unsigned short *cluts = g_gtmenu_car_file_cluts;
    const unsigned short *tpages = g_gtmenu_car_file_tpages;
    int id_count;
    int tag_count;
    int *sorted;
    int ret;

    ret = car_assign_asset_slots(slots, count, ids, tags, &id_count, &tag_count);
    if (ret != 0) {
        return ret;
    }

    sorted = (int *)__builtin_alloca(id_count * sizeof(int));
    {
        int i;
        int j;

        for (i = 0; i < id_count; i++) {
            int val = ids[i];
            for (j = 0; j < i; j++) {
                int cur = sorted[j];
                if (val < cur) {
                    sorted[j] = val;
                    val = cur;
                }
            }
            sorted[i] = val;
        }

        for (i = 0; i < id_count; i++) {
            int id = sorted[i];
            int index = id + car_file_base;
            CarTexFile *tex = car_file_load_entry(index * 2, tex_buf, 0);
            int tpage = -1;
            void *model;

            for (j = 0; j < count; j++) {
                if (id == slots[j].id) {
                    int clut;
                    if (tpage < 0) {
                        tpage = tpages[slots[j].tpage];
                        car_tex_upload_image(tex, tpage);
                    }
                    slots[j].tpage = tpage;
                    slots[j].blk1 = tex->blk1;
                    slots[j].blk0 = tex->blk0;
                    clut = cluts[slots[j].clut];
                    car_tex_upload_clut(tex, clut, slots[j].color);
                    slots[j].clut = clut;
                }
            }

            if (tex_buf == 0) {
                heap_free(tex);
            }
            if (bufs != 0) {
                model = bufs[i];
            } else {
                model = 0;
            }
            model = car_file_load_entry(index * 2 + 1, model, 0);
            for (j = 0; j < count; j++) {
                if (id == slots[j].id) {
                    slots[j].model = model;
                }
            }
            car_model_relocate_gtmenu(model, tpage);
        }
    }
    return ret;
}
