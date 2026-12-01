int crt_getenv();
int course_archive_path(void)
{
    return crt_getenv((int)"course.file");
}
