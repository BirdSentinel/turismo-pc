/* Makes the current course its two-player variant ("2p_" + its name) when one exists. */
extern unsigned char current_course;
char *crt_strcpy(char *, char *);
char *course_code_by_index(int);
char *crt_strcat(char *, char *);
int find_course_by_name(char *);

void select_2p_course(void)
{
    char name[32];
    char *prefix = crt_strcpy(name, "2p_");
    char *course = course_code_by_index(current_course);
    int idx = find_course_by_name(crt_strcat(prefix, course));
    if (idx >= 0) {
        current_course = idx;
    }
}
