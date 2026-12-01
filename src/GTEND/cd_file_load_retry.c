/* Load a disc file as cd_file_load does, retrying until it loads or fails for want
   of memory (errno 12). */
extern int errno;
int cd_file_load();
void cd_retry_hook_noop();

int cd_file_load_retry(char *name, int buf, unsigned int src_len, unsigned int out_len)
{
    int image;

    for (;;) {
        image = cd_file_load(name, buf, src_len, out_len);
        if (image != 0 || errno == 12) {
            break;
        }
        cd_retry_hook_noop();
    }
    return image;
}
