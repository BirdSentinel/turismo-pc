extern int _spu_transMode;
extern int _spu_trans_mode;

void spu_set_transfer_mode(int mode)
{
    register int v __asm__("$2");

    if ((unsigned int)mode >= 2) {
        v = 0;
    } else {
        v = mode;
    }
    _spu_trans_mode = mode;
    _spu_transMode = v;
}
