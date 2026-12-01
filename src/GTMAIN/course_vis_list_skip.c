void *course_skip_vis_list(unsigned short *a0)
{
    return (char *)a0 + (((*a0 | 1) << 1) + 2);
}
