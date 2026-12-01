/* Course indices for the ranking tables and arcade course variants. */
#include "course_indices.h"

extern const char *k_gtmain_ranking_course_names[];
extern const char *k_gtmain_ranking_hifi_course_names[];
char *course_code_by_index(int);
int find_course_by_name(int);
int crt_strcpy();
char *crt_strcat();
int strncmp(char *, char *, int);
int string_list_index(const char **, const char *);

int arcade_course_ranking_index(int course_idx)
{
    char *name = course_code_by_index(course_idx);
    if (strncmp(name, "arcade_", 7) == 0) {
        name += 7;
    }
    return string_list_index(k_gtmain_ranking_course_names, name);
}

int hifi_course_ranking_index(int course_idx)
{
    return string_list_index(k_gtmain_ranking_hifi_course_names, course_code_by_index(course_idx));
}

int find_arcade_course_index(int course_idx)
{
    char name[64];
    int dst = crt_strcpy(name, "arcade_");

    return find_course_by_name(crt_strcat(dst, (int)course_code_by_index(course_idx)));
}
