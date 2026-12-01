int *used_car_find_maker(char a0, int *a1)
{
    int n;
    int i;

    n = 0;
    switch (a0) {
    case 'n':
        n = 1;
        break;
    case 'm':
        n = 2;
        break;
    case 'h':
        n = 3;
        break;
    case 'a':
        n = 4;
        break;
    case 's':
        n = 5;
        break;
    }
    for (i = 0; i < n; i++) {
        a1 = (int *)((char *)a1 + ((*a1 << 2) + 4));
    }
    return a1;
}
