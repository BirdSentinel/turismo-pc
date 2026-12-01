#if !defined(VERSION_EU)
extern int g_gtos_sysdat_course_codes;
int pstr_skip();

int course_code_string(int course_index)
{
    return pstr_skip(g_gtos_sysdat_course_codes, course_index) + 1;
}
#endif
