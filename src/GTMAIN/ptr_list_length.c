int ptr_list_length(int *a0)
{
    int i = 0;
    while (a0[i] != 0) {
        i++;
    }
    return i;
}
