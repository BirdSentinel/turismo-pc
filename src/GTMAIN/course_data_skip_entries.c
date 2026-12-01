void *course_data_skip_entries(int *a0)
{
    return (char *)a0 + ((*a0 << 4) + 4);
}
