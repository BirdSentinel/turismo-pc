extern int g_gtmain_sysdat_course_names;
int packed_str_at();

int course_name_by_index(int course_index)
{
    return packed_str_at(g_gtmain_sysdat_course_names, course_index) + 1;
}
