/* Clears the ending's pad record and sets each button's key repeat from the defaults. */
extern char ending_pad[];
void player_pad_reset();

void ending_pad_reset(void)
{
    player_pad_reset(ending_pad);
}
