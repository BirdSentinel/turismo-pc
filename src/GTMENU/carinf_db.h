#ifndef GTMENU_CARINF_DB_H
#define GTMENU_CARINF_DB_H

/* The car database file: a directory of 39 tables, each a header, its fixed-size entries and
   then its strings, which an entry names by key (group << 16 | string). */

#define CARINF_TABLE_COUNT 39
#define CARINF_COLOR_TABLE 38

typedef struct {
    int offset; /* from the start of the file */
    int middle_reserved;
    int tail_reserved;
} CarinfDirEntry;

typedef struct {
    int header_reserved[4];
    CarinfDirEntry tables[CARINF_TABLE_COUNT];
} CarinfDb;

/* A table's header; its entries follow it. */
typedef struct {
    unsigned char header_padding[14];
    unsigned short count;
    int *strings; /* a group count, one pointer per group, then the groups: each a
                     count of length-prefixed strings */
    int entry_size;
} CarinfTable;

#endif
