void append_page_tag_node(int, unsigned char);
unsigned char *read_page_string(unsigned char *, char *, int *);
void append_page_anchor(int, int, char *, char *);
void heap_free(void *);

unsigned char *parse_tag_anchor(int a0, unsigned char *a1)
{
    char b1[64];
    char b2[64];
    int len;
    unsigned char c;
    unsigned char flags;

    c = *a1++;
    if ((c & 0x80) != 0) {
        append_page_tag_node(a0, c);
        return a1;
    }
    flags = *a1++;
    if ((flags & 1) != 0) {
        a1 = read_page_string(a1, b2, &len);
    }
    if ((flags & 2) != 0) {
        a1 = read_page_string(a1, b1, &len);
    }
    append_page_anchor(a0, 0, b1, b2);
    heap_free(b1);
    heap_free(b2);
    return a1;
}
