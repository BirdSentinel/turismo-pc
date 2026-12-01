/* Choice prompt input: left and right pick an option once the box has slid in.
 * Returns the option confirmed, -2 when cancelled and -1 otherwise. */
#include "choice.h"

void play_sfx_pan(int, int, int, int);

#if defined(VERSION_US) || defined(VERSION_EU)
void play_sfx_pan_west(int, int, int, int);
int choice_input(Choice *choice, unsigned short *pad)
{
    int result = -1;
    if (choice->countdown <= 0) {
        unsigned int keys = pad[2] | pad[4];
        if (keys & 0x80) {
            play_sfx_pan_west(0, 16384, 64, 0);
            choice->selected = 0;
        }
        if (keys & 0x20) {
            play_sfx_pan_west(0, 16384, 64, 0);
            choice->selected = 1;
        }
        if (pad[2] & 0x6000) {
            result = choice->selected;
        }
        if (pad[2] & 0x9000) {
            result = -2;
        }
    }
    return result;
}
#else
int choice_input(Choice *choice, unsigned short *pad)
{
    int result = -1;
    if (choice->countdown <= 0) {
        unsigned int keys = pad[2] | pad[4];
        if (keys & 0x80) {
            play_sfx_pan(0, 16384, 64, 0);
            choice->selected = 0;
        }
        if (keys & 0x20) {
            play_sfx_pan(0, 16384, 64, 0);
            choice->selected = 1;
        }
        if (pad[2] & 0x6000) {
            result = choice->selected;
        }
        if (pad[2] & 0x9000) {
            result = -2;
        }
    }
    return result;
}
#endif
