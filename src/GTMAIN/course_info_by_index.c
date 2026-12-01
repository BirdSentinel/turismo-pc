extern int g_gtmain_sysdat_course_info;

int course_info_by_index(int course_idx)
{
    return (course_idx << 4) + g_gtmain_sysdat_course_info;
}
