#ifdef VERSION_EU
extern int g_gtos_eu_sysdat_course_names;
int pstr_skip();

int course_display_name_eu(int course_index)
{
    return pstr_skip(g_gtos_eu_sysdat_course_names, course_index) + 1;
}
#endif
