/* Offset added to each car id to index car.file: 0, or carcode_count. */
int car_file_base = 0;
int get_carcode_count(void);

void car_file_set_base(int second_set)
{
    if (second_set != 0) {
        car_file_base = get_carcode_count();
    } else {
        car_file_base = 0;
    }
}
