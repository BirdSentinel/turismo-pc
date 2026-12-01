typedef struct {
    unsigned short f0;
    short f2;
    unsigned short f4;
    unsigned short f6;
    unsigned char f8;
    unsigned char after_prio_padding;
    unsigned char fa;
    unsigned char padb;
    unsigned char fc;
    unsigned char padd[3];
    int f10;
} SoundEntry;

void sfx_play_entry();

void sfx_play_stereo(SoundEntry *entry, int stereo)
{
    if (stereo == 0) {
        sfx_play_entry(entry, 0x4000, 0x40, 0);
    } else {
        sfx_play_entry(entry, 0x4000, 0, 0);
        sfx_play_entry(entry + 1, 0x4000, 0x7f, 0);
    }
}
