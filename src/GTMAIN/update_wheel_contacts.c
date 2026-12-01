/* Wheel contact state derived from course surface queries. */
#include "wheel_contact.h"
#include "gt_phys_math.h"

extern short surface_ripple_scale[8];
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];

typedef struct {
    unsigned char surface;
    unsigned char detail;
    unsigned char flags;
    unsigned char after_flags_padding;
    unsigned short sector;
    short after_sector_padding;
    int query_x;
    int query_y;
    int query_z;
    int height;
} ContactSample;

#define WHEEL_QUERY(i, j) ((ContactSample *)WHEEL_QUERY_SCRATCHPAD + (j) + (i) * 4)

void update_wheel_contacts(CarSlot *cars, int count)
{
    int i, j;

    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        int hits = 0;

        car->course_sector = WHEEL_QUERY(i, 0)->sector;
        for (j = 0; j < 4; j++) {
            WheelPhys *wheel = &car->w[j];
            int height = WHEEL_QUERY(i, j)->height;

            if (height != 0x7fffffff) {
                wheel->ground_height = FMUL(wheel->ground_height, 1024) + FMUL(height >> 4, 3072);
                wheel->surface = WHEEL_QUERY(i, j)->surface;
                wheel->surface_detail = WHEEL_QUERY(i, j)->detail;
                if (WHEEL_QUERY(i, j)->flags & 2)
                    hits++;
                if (surface_ripple_scale[wheel->surface] != 0) {
                    int s = gt_sin_tbl[(WHEEL_QUERY(i, j)->query_x & 0x1ff0) / 2];
                    int c = gt_cos_tbl[(WHEEL_QUERY(i, j)->query_z & 0x1ff0) / 2];
                    int wave = s + c;
                    /* kept: the plain form compiles differently; cause not established */
                    register int amp __asm__("$2") = wheel->ripple_amp;
                    wave /= 8;
                    wheel->ripple_height = FMUL32(FMUL32(wave, amp), surface_ripple_scale[wheel->surface]);
                } else {
                    wheel->ripple_height = 0;
                }
            } else {
                wheel->ripple_height = 0;
            }
        }
        if (hits)
            car->flags_3a |= 16;
        else
            car->flags_3a &= ~16;
    }
}
