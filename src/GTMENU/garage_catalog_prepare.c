void shop_build_car_list(char maker, char list_type);

void garage_catalog_prepare(int maker, int list_type)
{
    shop_build_car_list(maker, list_type);
}
