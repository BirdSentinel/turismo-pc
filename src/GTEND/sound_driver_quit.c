extern char g_gtend_spu_driver_ready[];
extern int g_gtend_spu_reverb_active;
extern void SpuQuit();
int spu_reverb_set_mode();
void spu_reverb_set_enable();
int sound_stop_all_voices_gtend();

void sound_driver_quit(void)
{
    if (*(int *)g_gtend_spu_driver_ready != 0) {
        *(int *)g_gtend_spu_driver_ready = 0;
        sound_stop_all_voices_gtend();
        if (*(unsigned char *)&g_gtend_spu_reverb_active != 0) {
            spu_reverb_set_mode(0);
            spu_reverb_set_enable(0);
        }
        SpuQuit();
    }
}
