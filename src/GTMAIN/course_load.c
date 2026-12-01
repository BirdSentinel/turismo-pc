#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <stdio.h>
int course_code_by_index(int);
int course_name_by_index(int);
#endif
extern int g_gtmain_loaded_course_idx;
extern int g_gtmain_course_ai_lines_ptr;
extern char g_gtmain_car_param_db_buf[];
extern char g_gtmain_race_prim_pool_0[];
void reset_loaded_cars();
void course_set_pointers();
void tex_table_init();
int tex_table_byte_size();
void tex_table_load_tims();
void course_lines_init();
int archive_read_header();
int archive_load_entry();
int course_archive_path();
extern int __sp();

typedef struct {
    int words[4];
} CourseHeader;

typedef struct {
    int words[3];
} CourseSection;

typedef struct {
    CourseSection first;
    CourseSection second;
} CourseEntry;

typedef struct {
    CourseHeader header;
    CourseEntry entries[1];
} CourseTable;

typedef struct {
    CourseHeader header;
    CourseSection second;
    CourseSection first;
} CourseLoad;


void load_course(int index)
{
    int offset;
    CourseLoad load;
    CourseLoad *desc;
    int file;
    CourseTable *table;
    int resource;

    if (g_gtmain_loaded_course_idx != index) {
        g_gtmain_loaded_course_idx = index;
        desc = &load;
        reset_loaded_cars();
#if defined(VERSION_US) || defined(VERSION_EU)
        printf("Loading: %d(%s) - %s\n", index, (char *)course_code_by_index(index), (char *)course_name_by_index(index));
#endif
        file = course_archive_path();
        table = (CourseTable *)archive_read_header(file, &offset, g_gtmain_race_prim_pool_0, 0x1000);
        desc->header = table->header;
        desc->second = *(CourseSection *)((unsigned)table
            + (((index << 2) + (index << 1)) << 2)
            + sizeof(CourseHeader) + sizeof(CourseSection));
        desc->first = *(CourseSection *)((((index << 1) + index) << 3)
            + (unsigned)table + sizeof(CourseHeader));
        resource = archive_load_entry(file, (int)desc, offset, 1, g_gtmain_car_param_db_buf, 0);
        tex_table_init((int)__builtin_alloca(tex_table_byte_size(resource)));
        tex_table_load_tims(resource);
        course_set_pointers(archive_load_entry(file, (int)desc, offset, 0, g_gtmain_car_param_db_buf, 0));
        course_lines_init(g_gtmain_course_ai_lines_ptr);
    }
}
