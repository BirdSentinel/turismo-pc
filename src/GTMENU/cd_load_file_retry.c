/* Load a file from the CD, retrying until it loads or errno reads 12. */
extern int errno;
int cd_load_file();
void cd_load_retry_hook();

int cd_load_file_retry(char *path, int buf, unsigned int size, unsigned int unpacked_size)
{
    int loaded;

    for (;;) {
        loaded = cd_load_file(path, buf, size, unpacked_size);
        if (loaded != 0 || errno == 12) {
            break;
        }
        cd_load_retry_hook();
    }
    return loaded;
}
