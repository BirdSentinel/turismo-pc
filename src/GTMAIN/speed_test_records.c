/* The speed tests' ranking tables, one per test kind. */
#include "record_entry.h"

RecordEntry *speed_test_records(int kind)
{
    RecordEntry *records;

    switch (kind) {
    case SPEED_TEST_400M:
        records = speed_test_400m_records;
        break;
    case SPEED_TEST_1000M:
        records = speed_test_1000m_records;
        break;
    default:
        records = speed_test_max_speed_records;
        break;
    }
    return records;
}
