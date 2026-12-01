extern int g_gtmain_tex_slot_count;
extern char *g_gtmain_tex_slot_array_ptr;
int strcmp(char *, char *);

int tex_table_find(char *a0)
{
    int i;
    for (i = 0; i < g_gtmain_tex_slot_count; i++) {
        if (strcmp(g_gtmain_tex_slot_array_ptr + i * 24, a0) == 0) {
            return i;
        }
    }
    return -1;
}
