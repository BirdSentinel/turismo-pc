/* The index of the car whose code is code, or -1. */
int car_count(void);
void *car_code_by_index(int);
int strcmp();

int find_car_index_by_code(int code)
{
    int count;
    int i;

    count = car_count();
    for (i = 0; i < count; i++) {
        if (strcmp(code, car_code_by_index(i)) == 0) {
            return i;
        }
    }
    return -1;
}
