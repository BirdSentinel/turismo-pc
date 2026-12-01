typedef struct {
    unsigned char data[32];
} CarAssetTexBlock;

typedef struct {
    unsigned short id;
    unsigned char color;
    unsigned char color_align_padding;
    unsigned short pal_idx;
    unsigned short tex_idx;
    void *model_ptr;
    CarAssetTexBlock blk0;
    CarAssetTexBlock blk1;
} CarModelLoadEntry;

typedef struct {
    unsigned char lead_padding[32];
    CarAssetTexBlock blk0;
    CarAssetTexBlock blk1;
} CarLoadedTexArchive;

extern int g_gtmain_car_tex_file_id_base;
extern unsigned short *g_gtmain_car_loader_tex_slots;
extern unsigned short *g_gtmain_car_loader_pal_slots;

int car_assign_asset_slots(CarModelLoadEntry *, int, int *, int *, int *, int *);
CarLoadedTexArchive *car_archive_load_entry(int, void *, int);
void car_upload_texture(CarLoadedTexArchive *, int);
void car_upload_clut(CarLoadedTexArchive *, int, unsigned char);
void heap_free(void *);
void model_set_relocate(void *, int);

int load_car_models(CarModelLoadEntry *entries, int count, void **bufs, void *tex_stage_buf)
{
    int ids[count];
    int flags[count];
    unsigned short *pal_tbl = g_gtmain_car_loader_pal_slots;
    unsigned short *tex_tbl = g_gtmain_car_loader_tex_slots;
    int uniq_cnt;
    int extra_out;
    int *sorted;
    int ret;

    ret = car_assign_asset_slots(entries, count, ids, flags, &uniq_cnt, &extra_out);
    if (ret != 0) {
        return ret;
    }

    sorted = (int *)__builtin_alloca(uniq_cnt * sizeof(int));
    {
        int i;
        int j;

        for (i = 0; i < uniq_cnt; i++) {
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

        for (i = 0; i < uniq_cnt; i++) {
            int id = sorted[i];
            int file_id = id + g_gtmain_car_tex_file_id_base;
            CarLoadedTexArchive *loaded = car_archive_load_entry(file_id * 2, tex_stage_buf, 0);
            int tex_slot = -1;
            void *dst_buf;

            for (j = 0; j < count; j++) {
                if (id == entries[j].id) {
                    int pal;
                    if (tex_slot < 0) {
                        tex_slot = tex_tbl[entries[j].tex_idx];
                        car_upload_texture(loaded, tex_slot);
                    }
                    entries[j].tex_idx = tex_slot;
                    entries[j].blk1 = loaded->blk1;
                    entries[j].blk0 = loaded->blk0;
                    pal = pal_tbl[entries[j].pal_idx];
                    car_upload_clut(loaded, pal, entries[j].color);
                    entries[j].pal_idx = pal;
                }
            }

            if (tex_stage_buf == 0) {
                heap_free(loaded);
            }
            if (bufs != 0) {
                dst_buf = bufs[i];
            } else {
                dst_buf = 0;
            }
            dst_buf = car_archive_load_entry(file_id * 2 + 1, dst_buf, 0);
            for (j = 0; j < count; j++) {
                if (id == entries[j].id) {
                    entries[j].model_ptr = dst_buf;
                }
            }
            model_set_relocate(dst_buf, tex_slot);
        }
    }
    return ret;
}
