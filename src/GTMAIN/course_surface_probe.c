struct CourseSurfaceQuery {
    int f0;
    unsigned short f4;
    short pad;
    int x;
    int z;
    int y;
    int out;
};
void query_course_surface(struct CourseSurfaceQuery *);

int probe_course_surface(int a0, int a1, int a2, unsigned int *a3)
{
    struct CourseSurfaceQuery st;
    int v;
    st.f4 = *(unsigned short *)a3;
    st.x = a0 << 4;
    st.z = a2 << 4;
    st.y = a1 << 4;
    query_course_surface(&st);
    *a3 = st.f4;
    v = st.out;
    if (v != 0x7fffffff) {
        v >>= 4;
    }
    return v;
}
