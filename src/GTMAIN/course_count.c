extern int g_gtmain_sysdat_course_count;

int course_count(void)
{
    int v1;

    v1 = *(short *)&g_gtmain_sysdat_course_count;
    return v1;
}
