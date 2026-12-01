#ifndef GTMAIN_RECORD_ENTRY_H
#define GTMAIN_RECORD_ENTRY_H

/* A 28-byte record-table entry: the holder's name, the time or speed set, and the id of the car that set it. */
typedef struct {
    char name[12];
    int time;
    unsigned short id;
    short tail_reserved[5];
} RecordEntry;

/* The speed tests' rankings, by test kind. */
enum { SPEED_TEST_400M, SPEED_TEST_1000M, SPEED_TEST_MAX_SPEED };
enum { SPEED_TEST_RANKS = 20 };

/* Each license test's ranking. */
enum { LICENSE_TEST_RANKS = 8 };

extern RecordEntry speed_test_400m_records[SPEED_TEST_RANKS];
extern RecordEntry speed_test_1000m_records[SPEED_TEST_RANKS];
extern RecordEntry speed_test_max_speed_records[SPEED_TEST_RANKS];

RecordEntry *speed_test_records(int kind);

#endif
