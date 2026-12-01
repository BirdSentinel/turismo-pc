void append_page_tag_node();

unsigned char *parse_tag_br(void *list, unsigned char *src)
{
    int c;

    src++;
    c = *src;
    if (c == 0) {
        append_page_tag_node(list, 14);
    } else {
        switch ((unsigned char)c) {
        case 1:
            break;
        case 2:
            list = 0;
            break;
        }
    }
    return src + 1;
}
