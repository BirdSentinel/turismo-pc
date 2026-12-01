/* Throttle and control inputs while a car waits at the start or in the pits. */
extern int frame_rate;

void car_start_throttle(unsigned char *car, int idx, int frames)
{
    unsigned char *scratch = (unsigned char *)0x1f8001fd;
    unsigned char *sub;
    scratch[idx * 4] = 0;
    sub = car + 404;
    if (frames > frame_rate) {
        if (car[0x6ab] == 0) {
            if (*(short *)(car + 0x26) < *(unsigned short *)(car + 0x5be) * 2 - *(unsigned short *)(car + 0x294)) {
                car[0x6ab] = 1;
            }
        } else {
            if (*(short *)(car + 0x26) >= (*(unsigned short *)(sub + 0x100) + *(unsigned short *)(sub + 0x42a)) >> 1) {
                car[0x6ab] = 0;
            }
        }
        if (car[0x6ab] != 0) {
            *(short *)(car + 0x10) = 4096;
        } else {
            *(short *)(car + 0x10) = 0;
        }
    } else {
        short throttle = 2560 - ((*(short *)(car + 0x26) - *(unsigned short *)(sub + 0x42a)) << 13) / *(unsigned short *)(sub + 0x100);
        *(short *)(car + 0x10) = throttle;
        if (throttle > 4096) {
            *(short *)(car + 0x10) = 4096;
        } else if (*(short *)(car + 0x10) < 0) {
            *(short *)(car + 0x10) = 0;
        }
    }
    *(short *)(car + 0x14) = 0;
    *(short *)(car + 0x18) = 0;
    *(short *)(car + 0x16) = 0;
    *(short *)(car + 0x0e) = 0;
    *(short *)(car + 0x12) = *(short *)(car + 0x10);
}
