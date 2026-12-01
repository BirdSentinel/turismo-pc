/* Fills a car list: the garage, the used-car lot or a maker's dealer. */
void car_list_add_garage();
void car_list_add_used();
void car_list_add_dealer();

void car_list_populate(int maker, int list_type)
{
    int code_letter;
    int flag;

    if (list_type == 2) {
        car_list_add_garage(2);
    } else {
        code_letter = 'n';
        if (list_type == 3) {
            car_list_add_used((signed char)maker, 3);
        } else {
            if (list_type == 1) {
                code_letter = 'r';
                flag = 1;
            } else {
                flag = 0;
            }
            car_list_add_dealer((signed char)maker, list_type, code_letter, flag);
        }
    }
}
