#ifndef GTMAIN_RECORD_STORE_H
#define GTMAIN_RECORD_STORE_H

struct RecordStore {
    short current;
    char before_records_gap[0x192];
    char records[0x6a08]; /* 96-byte records */
    unsigned char mode;
};

extern struct RecordStore g_gtmain_garage_record_store;

#endif
