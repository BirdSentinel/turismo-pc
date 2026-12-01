#ifndef VERSION_EU
int car_table_count();
void *car_code_string();
int strcmp();

int car_code_index(char *code)
{
    int count;
    int i;
    int frame_slot[2];

    count = car_table_count();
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
