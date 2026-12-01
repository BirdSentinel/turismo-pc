struct CourseCameraEventTable {
    unsigned short count;
    unsigned short pad;
    unsigned char *ptrs[1];
};
unsigned char *course_skip_camera_path(unsigned char *);
unsigned char *course_fixup_camera_events(struct CourseCameraEventTable *a0)
{
    int n = a0->count;
    unsigned char *p = (unsigned char *)&a0->ptrs[n];
    int i;
    for (i = 0; i < n; i++) {
        a0->ptrs[i] = p;
        switch (*(unsigned short *)p) {
        case 0:
            p = course_skip_camera_path(p + 24);
            break;
        case 1:
            p += 40;
            break;
        case 2:
            p += 20;
            break;
        case 3:
            p = course_skip_camera_path(p + 28);
            break;
        }
    }
    return p;
}
