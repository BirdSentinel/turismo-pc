/* Menu sound: plays a sound effect at half volume, centred. */
void play_sfx_sample(int index, int vol, int pan, int prio);

void menu_play_sfx(int index)
{
    play_sfx_sample(index, 0x4000, 0x40, 0);
}
