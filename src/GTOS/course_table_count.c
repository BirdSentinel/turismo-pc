extern int g_gtos_sysdat_course_count;

int course_table_count(void)
{
    int v1;

    v1 = *(short *)&g_gtos_sysdat_course_count;
    return v1;
}
