struct WeightStagePartEntry {
    unsigned char a;
    unsigned char b;
    char pad[18];
};
struct WeightStagePartTable {
    char pad[24];
    struct WeightStagePartEntry items[1];
};
struct WeightStagePartTable *car_db_get_table(int);

int part_weight_stage(short idx)
{
    struct WeightStagePartEntry *items = car_db_get_table(25)->items;

    if (idx < 0) {
        return 0;
    }
    return items[idx].b + 1;
}
