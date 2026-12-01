int set_player_transmission();

void apply_player_transmission(int transmission_mode)
{
    set_player_transmission((unsigned char)(transmission_mode != 0));
}
