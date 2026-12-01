#ifndef ARCHIVE_H
#define ARCHIVE_H

/* An archive file's header: a 16-byte fixed part, then one entry per member
   giving its byte offset in the file and its stored and unpacked sizes.
   No program reads the fixed part's first three words. */
typedef struct ArchiveEntry {
    unsigned int offset;
    unsigned int comp_size;
    unsigned int size;
} ArchiveEntry;

typedef struct ArchiveHeader {
    int header_lead_gap;
    int header_mid_gap;
    int header_tail_gap;
    short flags;
    short count;
    ArchiveEntry entries[1];
} ArchiveHeader;

/* flags: the members are stored compressed */
#define ARCHIVE_COMPRESSED 0x8000

#endif
