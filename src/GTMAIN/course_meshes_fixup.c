void *course_mesh_pool_relocate(void *);
void *course_data_skip_entries(void *, char *);

void *course_fixup_meshes(unsigned int *a0)
{
    char buf[1024];
    unsigned int n = a0[0];
    unsigned int i;
    void *p = (char *)a0 + ((n << 2) + 4);
    for (i = 0; i < n; i++) {
        *(void **)((char *)a0 + 4 + i * 4) = p;
        p = course_mesh_pool_relocate(p);
        p = course_data_skip_entries(p, buf);
    }
    return p;
}
