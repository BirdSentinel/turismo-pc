/* Car database: find a car by its code; a code whose fifth letter is 'r' falls back to the 'n' car. */
int find_car_db_entry();
int crt_strcpy();

int lookup_car_db_entry(int name, int data, int group)
{
    int found;
    int index;
    struct { int f0; char f4; } code;
    char kind;

    crt_strcpy((int)&code, name);
    found = find_car_db_entry((int)&code, data, group, 0);
    index = found;
    if (found < 0) {
        kind = code.f4;
        if (kind == 'r') {
            code.f4 = 'n';
            index = find_car_db_entry((int)&code, data, group, 1);
        } else {
            index = found;
        }
    }
    return index;
}
