/* Finds a car's entry by its code in a database group; a code whose fifth letter is 'r' that is
   not found is retried as 'n' among flagged entries. */
int db_find_entry_by_name();
int crt_strcpy();

int db_find_car_entry(int name, int db, int group)
{
    int idx;
    char code[8];

    crt_strcpy(code, name);
    idx = db_find_entry_by_name(code, db, group, 0);
    if (idx < 0 && code[4] == 'r') {
        code[4] = 'n';
        idx = db_find_entry_by_name(code, db, group, 1);
    }
    return idx;
}
