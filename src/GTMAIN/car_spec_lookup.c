struct CarDbSectionEntry {
    int f0, f4, f8;
};
struct CarDbDirectory {
    int pad[4];
    struct CarDbSectionEntry ents[1];
};
int car_code_by_index(int);
int db_find_car_entry(int, void *, int);

char *find_car_spec_record(int a0, struct CarDbDirectory *a1, int a2)
{
    int idx = db_find_car_entry(car_code_by_index(a0), a1, a2);
    char *base;
    if (idx < 0) {
        idx = 0;
    }
    base = (char *)a1 + a1->ents[a2].f0 + 24;
    return base + idx * 108;
}
