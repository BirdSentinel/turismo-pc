/* Reads a length-prefixed string from a menu page into dst, terminated; returns the bytes after it. */
unsigned char *read_length(unsigned char *src, unsigned short *len);
void crt_strlcpy();

unsigned char *read_page_string(unsigned char *src, char *dst, unsigned short *len_out)
{
    unsigned short len;
    unsigned char *text;

    text = read_length(src, &len);
    crt_strlcpy(dst, text, len);
    dst[len] = 0;
    *len_out = len;
    return text + len;
}
