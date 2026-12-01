/* Fills the race-result headings: the session, the car name and the course
   name without its "ARCADE " or "2P " prefix. */
extern char *g_gtmain_ordinal_suffix_table[];
extern int g_gtmain_result_session_heading_ptr[];
extern unsigned char current_course;
extern int g_gtmain_car0_model_id;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char session_text[];
#endif
int car_name_by_index();
int course_name_by_index();
int crt_strcpy();
int crt_sprintf_gtos_alias();
int strncmp();
void set_race_result_headings(int session)
{
    char *course_name;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    char **tab;
#endif

    course_name = (char *)course_name_by_index(current_course);
    if (strncmp(course_name, "ARCADE ", 7) == 0) {
        course_name += 7;
    } else if (strncmp(course_name, "2P ", 3) == 0) {
        course_name += 3;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(g_gtmain_result_session_heading_ptr[0], "%s %s", g_gtmain_ordinal_suffix_table[session], session_text);
#else
    tab = g_gtmain_ordinal_suffix_table;
    crt_sprintf_gtos_alias(g_gtmain_result_session_heading_ptr[0], "%d%s Session", session + 1, *(session < 3 ? &tab[session] : &tab[3]));
#endif
    crt_strcpy(g_gtmain_result_session_heading_ptr[18], car_name_by_index(g_gtmain_car0_model_id));
    crt_strcpy(g_gtmain_result_session_heading_ptr[2], course_name);
}
