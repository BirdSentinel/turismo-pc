/* The car table index of a car code string, or -1. */
#ifdef VERSION_EU
int course_table_count();
void *car_code_string(int);
int strcmp();

int car_code_index(char *code)
{
    int count;
    int i;
    int stack_slot[2];

    count = course_table_count();
    if (count <= 0) {
        return -1;
    }
    i = 0;
    do {
        if (strcmp(code, car_code_string(i)) == 0) {
            return i;
        }
        ++i;
    } while (i < count);
    return -1;
}
#endif
