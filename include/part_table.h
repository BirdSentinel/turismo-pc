#ifndef PART_TABLE_H
#define PART_TABLE_H

/* Car and part database: a 16-byte header, then one entry per table holding the
   table's offset; each table keeps its row count at 0x0e, its text at 0x10, its row stride
   at 0x14 and rows, numbered from 1, at 0x18. */
struct DbEnt { int off, entry_mid_gap, entry_tail_gap; };
struct DbHdr {
    char pad[16];
    struct DbEnt ents[40];
};
/* A table's text: a group count, then a pointer to each group; a group is a 16-bit entry
   count, then entries of a length byte, the text and its NUL. */
struct PackedText {
    int count;
    unsigned char *groups[1];
};
struct Tab {
    char pad[14];
    unsigned short count;
    struct PackedText *text;
    int stride;
    char data[1];
};

void apply_part_commands(char *car, char *row, unsigned int *cmds, struct DbHdr *db);
char *table_row(int table, int id, struct DbHdr *db);

#endif
