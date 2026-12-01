int tex_table_byte_size(int resource)
{
    int v1;

    v1 = *(int *)resource;
    return (v1 << 1) + v1 << 3;
}
