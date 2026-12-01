typedef struct {
    int words[21];
} RaceRecord;

typedef struct {
    unsigned char prefix[16512];
    RaceRecord records[64];
    unsigned char rest[5684];
    unsigned char kind;
    unsigned char index;
} RaceResults;

extern int g_gtmain_player_credits;
extern int g_gtmain_active_series_or_license_class;

int current_gt_event_record(void)
{
    RaceResults *results = (RaceResults *)&g_gtmain_player_credits;
    int kind = results->kind;
    int index = results->index;
    switch (kind) {
    case 0:
        return (int)&results->records[index];
    case 1:
        return (int)&results->records[index + 3];
    case 2:
        return (int)&results->records[index + 6];
    case 3:
        return (int)&results->records[index + 10];
    case 4:
        return (int)&results->records[index + 16];
    case 5:
        return (int)&results->records[index + 21];
    case 6:
        return (int)&results->records[index + 32];
    case 7:
        return (int)&results->records[index + 26];
    case 8:
        return (int)&results->records[index + 29];
    case 9:
        return (int)&results->records[index + 35];
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        return (int)&results->records[*(unsigned char *)&g_gtmain_active_series_or_license_class + 28];
    case 15:
        return (int)&results->records[index + 43];
    case 16:
        return (int)&results->records[index + 46];
    case 17:
        return (int)&results->records[index + 51];
    case 18:
        return (int)&results->records[index + 56];
    case 19:
        return (int)&results->records[61];
    case 20:
        return (int)&results->records[62];
    case 21:
        return (int)&results->records[63];
    default:
        return 0;
    }
}
