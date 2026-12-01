/* Points a model set's tail block at its two record lists, which follow its
   32-byte header; returns the end of the block. */
struct ModelTail {
    unsigned short compact_record_count;      /* 24-byte records in list0 */
    unsigned short wide_record_count;      /* 32-byte records in list1 */
    char header_reserved[20];
    char *list0;
    char *list1;
};

void *model_tail_relocate(char *p)
{
    struct ModelTail *tail = (struct ModelTail *)p;

    p += sizeof *tail;
    tail->list0 = p;
    p += tail->compact_record_count * 24;
    tail->list1 = p;
    return p + (tail->wide_record_count << 5);
}
