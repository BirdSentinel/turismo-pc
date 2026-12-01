/* Resolves a player's car to its index in the car list from the car's code
   in the car database; with the record's halfword at 34 set, the code's
   variant with 'r' fifth. */

extern char g_gtmain_player_car_records[];
extern short g_gtmain_player_car_ids[];
int find_car_index_by_code(int);
char *crt_strcpy(char *, char *);

void resolve_car_model_id(int player, int car_db)
{
    char code[24];
    int id;
    int variant;
    int n;

    /* each player's car record is 96 bytes; its first halfword's low 12 bits number the car */
    id = *(unsigned short *)(g_gtmain_player_car_records + player * 96);
    id &= 0xfff;
#if defined(VERSION_US) || defined(VERSION_EU)
    n = id * 53;
    id = find_car_index_by_code((int)crt_strcpy(code, (char *)(car_db + *(int *)(car_db + 0xac) + n * 8 - 400)));
#else
    n = id * 7;
    id = find_car_index_by_code((int)crt_strcpy(code, (char *)(car_db + *(int *)(car_db + 0xac) + n * 64 - 424)));
#endif
    if (*(unsigned short *)(g_gtmain_player_car_records + player * 96 + 34) != 0) {
        code[4] = 'r';
        variant = find_car_index_by_code((int)code);
        if (variant >= 0) {
            id = variant;
        }
    }
    g_gtmain_player_car_ids[player] = id;
}
