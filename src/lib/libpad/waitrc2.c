#include <sys/types.h>

#if defined(VERSION_US) || defined(VERSION_EU)
unsigned long _startTime;
unsigned long _waitTime;
#else
static unsigned long _startTime;
static unsigned long _waitTime;
#endif

void setRC2wait(unsigned long wait)
{
    _waitTime = wait;
#if defined(VERSION_US) || defined(VERSION_EU)
    _startTime = *(volatile unsigned short *)0x1f801120;
#else
    _startTime = *(unsigned short *)0x1f801120;
#endif
}

int chkRC2wait(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned long now = *(volatile unsigned short *)0x1f801120;

    if (now < _startTime) {
        if (*(volatile unsigned short *)0x1f801128 != 0) {
            now += *(volatile unsigned short *)0x1f801128;
        } else {
            now += 0x10000;
        }
    }
    if ((*(volatile unsigned short *)0x1f801124) & 0x200) {
        return (now - _startTime) >= _waitTime;
    }
    return ((now - _startTime) >> 3) >= _waitTime;
#else
    unsigned long now;
    unsigned long mode;
    unsigned long prev = -1;

    while (prev != (mode = *(unsigned short *)0x1f801124))
        prev = mode;
    now = *(unsigned short *)0x1f801120;
    if (now < _startTime) {
        if (*(unsigned short *)0x1f801128 != 0) {
            now += *(unsigned short *)0x1f801128;
        } else {
            now += 0x10000;
        }
    }
    if (mode & 0x200) {
        return (now - _startTime) >= _waitTime;
    }
    return ((now - _startTime) >> 3) >= _waitTime;
#endif
}
