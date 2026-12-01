#if !defined(VERSION_US) && !defined(VERSION_EU)
/* Course name: entry N of the length-prefixed course name list, past its length byte. */
extern int g_gtos_sysdat_course_names;
int pstr_skip();

int get_course_name(int course)
{
    return pstr_skip(g_gtos_sysdat_course_names, course) + 1;
}
#endif
