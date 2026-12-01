/* C runtime strcat. */
char *crt_strcpy();
int crt_strlen();

char *crt_strcat(char *dst, const char *src)
{
    crt_strcpy(dst + crt_strlen(dst), src);
    return dst;
}
