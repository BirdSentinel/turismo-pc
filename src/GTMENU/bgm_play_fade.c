/* Restart the BGM sequence, fading it in to the BGM volume over ms milliseconds. */
extern int bgm_volume;
extern char bgm_seq[];
void gtmenu_seq_start_gtmenu();
void gtmenu_seq_fade_volume_gtmenu();

void bgm_start_fade(int ms)
{
    int seq;

    seq = (int)bgm_seq;
    gtmenu_seq_start_gtmenu(seq);
    gtmenu_seq_fade_volume_gtmenu(seq, *(unsigned short *)&bgm_volume, ms);
}
