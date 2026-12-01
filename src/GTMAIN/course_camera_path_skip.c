void *course_skip_camera_path(unsigned short *a0)
{
    switch (a0[0]) {
    case 0:
        return (char *)a0 + ((a0[1] << 4) + 4);
    case 1:
        return (char *)a0 + (a0[1] * 56 + 4);
    default:
        return 0;
    }
}
