int garage_car_count(void);
void *garage_get_car(int);

int garage_find_car(void *target)
{
    int count = garage_car_count();
    int res = -1;
    int i;

    for (i = 0; i < count && res <= 0; i++) {
        if (garage_get_car(i) == target) {
            res = i;
        }
    }
    return res;
}
