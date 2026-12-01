int garage_car_count(void);
unsigned short *garage_get_car(int);

void garage_unpack_car_ids(void)
{
    int n = garage_car_count();
    int i;
    for (i = 0; i < n; i++) {
        (*garage_get_car(i))--;
    }
}
