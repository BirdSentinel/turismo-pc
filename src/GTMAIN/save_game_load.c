/* Takes a save image read from the memory card as the game data when its checksum holds. */
extern char g_gtmain_save_data_buf[];
int compute_edc_checksum();
int crt_memcpy();

int load_save_game_data(int image)
{
    int loaded;

    if (*(int *)(image + 0x6ba4) == compute_edc_checksum(image, 0x6ba4)) {
        crt_memcpy((int)g_gtmain_save_data_buf, image, 0x6ba8);
        loaded = 1;
    } else {
        loaded = 0;
    }
    return loaded;
}
asm("\t.globl\tgame_data_unpack\ngame_data_unpack = load_save_game_data\n");
