/* Switches the menu music: stops it, selects another sequence, starts it again. */
void bgm_change();
void bgm_start();
void bgm_stop();

void bgm_switch(int idx)
{
    bgm_stop();
    bgm_change(idx);
    bgm_start();
}
