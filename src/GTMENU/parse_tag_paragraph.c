#include "page_break.h"

char *parse_tag_paragraph(void *list, char *src)
{
    src++;
    append_page_spaced_break(list, *src);
    return src + 1;
}
