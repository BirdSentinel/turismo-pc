/*
 * Memory card initialization, start, and stop routines.
 */
#include <sys/types.h>
#include <kernel.h>
#include "card_int.h"

#if SDK_RELEASE >= 420
extern long ReadInitPadFlag(void);
extern void _copy_memcard_patch(void);
#endif

/* "Ps", a byte that differs by library, then five more; nothing reads them */
#if SDK_RELEASE >= 420
static long __ps_libinfo__[2] = {0x21037350, 0x004237ad};
#elif SDK_RELEASE >= 370
static long __ps_libinfo__[2] = {0x0c037350, 0x003799da};
#else
static long __ps_libinfo__[2] = {0x0a037350, 0x1036d31a};
#endif

void InitCARD(long val)
{
    ChangeClearPAD(0);
    EnterCriticalSection();
#if SDK_RELEASE >= 420
    if (ReadInitPadFlag() == 0) {
        val = 0;
    }
    InitCARD2(val);
    _copy_memcard_patch();
#else
    InitCARD2(val);
#endif
    _patch_card();
    _patch_card2();
    ExitCriticalSection();
}

/* returns no value */
long StartCARD(void)
{
    EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    ExitCriticalSection();
}

/* returns no value */
long StopCARD(void)
{
    StopCARD2();
#if SDK_RELEASE < 420
    _patch_card2();
#endif
    _ExitCard();
}
