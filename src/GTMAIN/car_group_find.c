int strcmp();

int find_car_group_index(char ***tab, char *name)
{
    int i;
    char **list;
    char **p;

    for (i = 0; (list = tab[i]) != 0; i++) {
        p = list;
        while (*p != 0) {
            if (strcmp(name, *p) == 0)
                return i;
            p++;
        }
    }
    return -1;
}
