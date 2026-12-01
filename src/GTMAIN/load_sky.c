/* Load a course's sky model from sky.file: the table entry for the index names an image
   section and a model section. */

extern int loaded_sky;
extern char g_gtmain_jp_sky_resource_buf[];
extern char g_gtmain_race_prim_pool_0[];
int find_sky_or_music_file(void);
void init_sky_model();
void tex_table_init();
int tex_table_byte_size();
void tex_table_load_tims();
int archive_read_header();
int archive_load_entry();

typedef struct {
    int words[4];
} SkyHeader;

typedef struct {
    int words[3];
} SkySection;

typedef struct {
    SkySection first;
    SkySection second;
} SkyEntry;

typedef struct {
    SkyHeader header;
    SkyEntry entries[1];
} SkyTable;

typedef struct {
    SkyHeader header;
    SkySection second;
    SkySection first;
} SkyLoad;

void load_sky(int index)
{
    int offset;
    SkyLoad load;
    SkyLoad *desc;
    int file;
    SkyTable *table;
    int resource;

    if (loaded_sky != index) {
        loaded_sky = index;
        desc = &load;
        file = find_sky_or_music_file();
        table = (SkyTable *)g_gtmain_race_prim_pool_0;
        table = (SkyTable *)archive_read_header(file, &offset, table, 0x1000);
        desc->header = table->header;
        desc->second = *(SkySection *)((unsigned)table
            + (((index << 2) + (index << 1)) << 2)
            + sizeof(SkyHeader) + sizeof(SkySection));
        desc->first = *(SkySection *)((((index << 1) + index) << 3)
            + (unsigned)table + sizeof(SkyHeader));
        resource = archive_load_entry(file, (int)desc, offset, 1, g_gtmain_race_prim_pool_0, 0);
        tex_table_init((int)__builtin_alloca(tex_table_byte_size(resource)));
        tex_table_load_tims(resource);
        init_sky_model(archive_load_entry(file, (int)desc, offset, 0, g_gtmain_jp_sky_resource_buf, 0));
    }
}
