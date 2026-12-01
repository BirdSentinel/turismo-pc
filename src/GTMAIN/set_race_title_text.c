extern int g_gtmain_result_course_heading_ptr;
int crt_strcpy();

int set_race_title_text(int title)
{
    return crt_strcpy(g_gtmain_result_course_heading_ptr, title);
}
