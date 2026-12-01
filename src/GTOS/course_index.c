#ifndef VERSION_EU
int course_table_count();
int course_code_string();
int strcmp();

int course_index(char *name)
{
    int count;
    int i;
    int stack_slots[2];

    count = course_table_count();
    if (count <= 0) {
        return -1;
    }
    i = 0;
    do {
        if (strcmp(name, course_code_string(i)) == 0) {
            return i;
        }
        ++i;
    } while (i < count);
    return -1;
}
#endif
