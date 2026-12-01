#include "pad_int.h"

static int padIntCase0(PadState *info);
static int padIntCase1(PadState *info);
static int padIntCase2(PadState *info);
static int padIntCase3(PadState *info);
static int padIntCase4(PadState *info);

static int s_rem_bytes = 0;
static volatile unsigned char *s_sio0_data = (volatile unsigned char *)0x1f801040;
#if defined(VERSION_US) || defined(VERSION_EU)
static int s_send_auto_res = 0;
#endif

int (*padIntFunc[5])(PadState *) = {
    padIntCase0,
    padIntCase1,
    padIntCase2,
    padIntCase3,
    padIntCase4,
};

#if defined(VERSION_US) || defined(VERSION_EU)
static int padIntCase0(PadState *info)
{
    s_send_auto_res = _padFuncSendAuto(info);
#if defined(SDK_RELEASE) && SDK_RELEASE < 421
    info->rxBuffer[0] = 0;
#endif
    return _padSioRW(info, -2);
}

static int padIntCase1(PadState *info)
{
    if (_padSioChan == _padChanStart && _padGunExec != 0) {
        _padFuncGetGunPos();
        _padFuncSetGunPort();
    }
    if (s_send_auto_res != 0) {
        _padFuncSendAuto(&info->sockets[0]);
        _padFuncSendAuto(&info->sockets[1]);
    }
    if (info->command != 0) {
        return _padSioRW2(info, info->command);
    }
    return _padSioRW2(info, 0x42);
}

static int padIntCase2(PadState *info)
{
    int res;

    if (s_send_auto_res != 0) {
        _padFuncSendAuto(&info->sockets[2]);
        _padFuncSendAuto(&info->sockets[3]);
    }
    res = _padSioRW2(info, info->command == 0 ? _padModeMtap : 0);
    if (res < 0) {
        return res;
    }
    if ((res & 0xf0) == 0) {
        return -9;
    }
    s_rem_bytes = (res & 0xf) * 2;
    if (s_rem_bytes == 0) {
        s_rem_bytes = 32;
    }
    return 0;
}

static int padIntCase3(PadState *info)
{
    int flag;
    int res;

    flag = 0;
    if ((info->rxBuffer[0] >> 4) == 8) {
        flag = (info->command == 0);
    }
    res = _padSioRW2(info, _padFuncGetTxd(info, flag) & 0xff);
    if (res == 0x5a || res == 0 || res < 0) {
        return res;
    }
    return -9;
}

static int padIntCase4(PadState *info)
{
    int mtap;
    int i;
    int res;
    int chan;
    PadState *sub;

    _padFuncCurrLimit(info);
    mtap = 0;
    if (_padModeMtap != 0) {
        int id = info->rxBuffer[0];
        if ((id >> 4) == 8 && info->command == 0) {
            mtap = 1;
        }
    }
    if (mtap != 0) {
        for (i = -1; i < 4; i++) {
            if (--s_rem_bytes <= 0) {
                break;
            }
            if (i >= 0) {
                _padFuncCurrLimit(&info->sockets[i]);
            }
            res = _padSioRW2(info, _padFuncGetTxd(info, 1) & 0xff);
            if (res < 0) {
                return res;
            }
            setRC2wait(60);
            if (!_padClrIntSio0()) {
                return -3;
            }
        }
    }
    chan = (_padSioChan == 0);
    while (s_rem_bytes >= 2 && _padFixResult[chan] >= 0) {
        if (_padFixResult[chan] > 0) {
            sub = &_padInfoDir[chan].sockets[_padFixResult[chan]] - 1;
            _padFuncRecvAuto(sub);
        }
        switch (_padFixResult[chan]) {
        case 4:
            _padFixResult[chan] = 3;
            break;
        case 3:
            _padFuncRecvAuto(sub - 1);
            _padFixResult[chan] = 1;
            break;
        case 0:
        case 1:
            sub = &_padInfoDir[chan];
            _padFuncRecvAuto(sub);
            _padFuncClrCmdNo(sub);
            _padFixResult[chan] = -1;
            break;
        }
        res = _padSioRW(info, _padFuncGetTxd(info, mtap) & 0xff);
        if (res < 0) {
            return res;
        }
        setRC2wait(60);
        if (!_padClrIntSio0()) {
            return -3;
        }
        s_rem_bytes--;
    }
    while (--s_rem_bytes > 0) {
        res = _padSioRW(info, _padFuncGetTxd(info, mtap) & 0xff);
        if (res < 0) {
            return res;
        }
        setRC2wait(60);
        if (!_padClrIntSio0()) {
            return -3;
        }
    }
    _padWaitRXready();
    info->rxBuffer[info->rxLength++] = *s_sio0_data;
    _padFuncNextPort(0);
    return 0;
}
#else
static int padIntCase0(PadState *info)
{
    return _padSioRW(-2);
}

static int padIntCase1(PadState *info)
{
    if (info->command != 0) {
        return _padSioRW(info->command);
    }
    return _padSioRW(0x42);
}

static int padIntCase2(PadState *info)
{
    int res;

    res = _padSioRW(info->command == 0 ? _padModeMtap : 0);
    if (res < 0) {
        return res;
    }
    s_rem_bytes = (res & 0xf) * 2;
    if (s_rem_bytes == 0) {
        s_rem_bytes = 32;
    }
    return 0;
}

static int padIntCase3(PadState *info)
{
    return _padSioRW(_padFuncGetTxd(info) & 0xff);
}

static int padIntCase4(PadState *info)
{
    int res;

    if (--s_rem_bytes <= 0) {
        info->rxBuffer[info->rxLength++] = *s_sio0_data;
        _padFuncNextPort(0);
        return 0;
    }
    res = _padSioRW(_padFuncGetTxd(info) & 0xff);
    if (res >= 0)
        return 0;
    return res;
}
#endif
