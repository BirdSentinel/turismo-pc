/* Player car: copies a 96-byte car record into a player's slot and resolves its car. */
extern char g_gtmain_player_car_records[];
void resolve_car_model_id(int, int);
int crt_memcpy();

void load_player_car_record(int player, int record, int car_db)
{
    crt_memcpy(g_gtmain_player_car_records + player * 96, record, 96);
    resolve_car_model_id(player, car_db);
}
