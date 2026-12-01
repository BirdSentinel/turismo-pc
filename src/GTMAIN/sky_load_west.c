int loaded_sky = -1;

void reset_loaded_sky(void)
{
    loaded_sky = -1;
}

#ifdef VERSION_US
extern int loaded_sky;
extern char g_gtmain_us_sky_resource_buf[];
extern char g_gtmain_us_load_scratch_buf[];
int find_sky_file_west(void);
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

void load_sky_us(int index)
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
        file = find_sky_file_west();
        table = (SkyTable *)g_gtmain_us_load_scratch_buf;
        table = (SkyTable *)archive_read_header(file, &offset, table, 0x1000);
        desc->header = table->header;
        desc->second = *(SkySection *)((unsigned)table
            + (((index << 2) + (index << 1)) << 2)
            + sizeof(SkyHeader) + sizeof(SkySection));
        desc->first = *(SkySection *)((((index << 1) + index) << 3)
            + (unsigned)table + sizeof(SkyHeader));
        resource = archive_load_entry(file, (int)desc, offset, 1, g_gtmain_us_load_scratch_buf, 0);
        tex_table_init((int)__builtin_alloca(tex_table_byte_size(resource)));
        tex_table_load_tims(resource);
        init_sky_model(archive_load_entry(file, (int)desc, offset, 0, g_gtmain_us_sky_resource_buf, 0));
    }
}
#endif

#ifdef VERSION_EU
extern int loaded_sky;
extern char g_gtmain_eu_sky_resource_buf[];
extern char g_gtmain_eu_load_scratch_buf[];
int find_sky_file_west(void);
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

void load_sky_eu(int index)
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
        file = find_sky_file_west();
        table = (SkyTable *)g_gtmain_eu_load_scratch_buf;
        table = (SkyTable *)archive_read_header(file, &offset, table, 0x1000);
        desc->header = table->header;
        desc->second = *(SkySection *)((unsigned)table
            + (((index << 2) + (index << 1)) << 2)
            + sizeof(SkyHeader) + sizeof(SkySection));
        desc->first = *(SkySection *)((((index << 1) + index) << 3)
            + (unsigned)table + sizeof(SkyHeader));
        resource = archive_load_entry(file, (int)desc, offset, 1, g_gtmain_eu_load_scratch_buf, 0);
        tex_table_init((int)__builtin_alloca(tex_table_byte_size(resource)));
        tex_table_load_tims(resource);
        init_sky_model(archive_load_entry(file, (int)desc, offset, 0, g_gtmain_eu_sky_resource_buf, 0));
    }
}
#endif
