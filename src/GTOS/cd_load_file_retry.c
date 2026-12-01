/* Loads a disc file, trying again after every failure except running out of memory (error 12). */
extern int g_crt_cwd_buf;
int cd_load_file_sync();
void cd_load_retry_hook();

int cd_load_file_retry(int path, int buf, int size, int out_len)
{
    int image;

    for (;;) {
        image = cd_load_file_sync(path, buf, size, out_len);
        if (image == 0 && g_crt_cwd_buf != 12) {
            cd_load_retry_hook();
            continue;
        }
        break;
    }
    return image;
}
