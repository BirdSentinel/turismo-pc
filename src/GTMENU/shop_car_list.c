/* Shop lists: clear them, then fill the car list for a maker and list type. */
void car_list_populate(int maker, int list_type);
void shop_lists_clear();

void shop_build_car_list(char maker, char list_type)
{
    shop_lists_clear();
    car_list_populate(maker, list_type);
}
