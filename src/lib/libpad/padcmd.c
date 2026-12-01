/*
 * LIBPAD's configuration commands: building each command a controller is sent in config mode
 * and reading its replies into the port's mode, actuator and combination tables.
 */
#include "pad_int.h"

static unsigned char *combCursor;

static void sendActInfo(PadState *pad);
static int recvActInfo(PadState *pad);
static void sendActAlign(PadState *pad);
static int recvActAlign(PadState *pad);
static void sendMainMode(PadState *pad);
static int recvMainMode(PadState *pad);
static void cmdInfo(PadState *pad);
static void cmdModeId(PadState *pad, int index);
static void cmdActInfo(PadState *pad, int index);
static void cmdCombInfo(PadState *pad, int index);
static void cmdCombNext(PadState *pad);

void _padSetAct(PadState *pad, unsigned char *values, int count)
{
    pad->actuatorValues = values;
    pad->actuatorValueCount = count;
}

void _padSetCmd(PadState *pad, int command, unsigned char *data, int length)
{
    pad->command = command;
    pad->commandData = data;
    pad->commandDataLength = length;
}

void _padSendAtLoadInfo(PadState *pad)
{
    switch (pad->configStep) {
    case 2:
        cmdInfo(pad);
        break;
    case 3:
        cmdModeId(pad, pad->modeOffset);
        break;
    case 4:
        cmdCombInfo(pad, pad->infoIndex);
        break;
    }
}

int _padRecvAtLoadInfo(PadState *pad)
{
    switch (pad->configStep) {
    case 2:
        pad->modeCount = pad->rxBuffer[3];
        pad->modeOffset = pad->rxBuffer[4];
        pad->modeExtendedId = 0;
        pad->actuatorCount = pad->rxBuffer[5];
        pad->combinationCount = pad->rxBuffer[6];
        pad->combinationDataSize = 0;
        break;
    case 3: {
        unsigned char *rx;
        unsigned int high, low;

        rx = pad->rxBuffer;
        high = rx[4] << 8;
        low = rx[5];
        pad->infoIndex = 0;
        pad->modeExtendedId = low + high;
        break;
    }
    case 4:
        pad->combinationDataSize += ((pad->rxBuffer[4] + 3) & ~3) + 8;
        if (++pad->infoIndex < pad->combinationCount)
            return 0;
        if (_padGetActSize(pad) > 0x80) {
            pad->configStep = 254;
            pad->configState = PadStateFindCTP1;
        } else {
            pad->configStep = 255;
            _padLoadActInfo(pad, pad->infoBuffer);
            pad->configStep = 2;
        }
        return 0;
    }
    return 1;
}

int _padGetActSize(PadState *pad)
{
    int modes;
    int actuators;

    modes = ((pad->modeCount + 1) >> 1) << 2;
    actuators = (((pad->actuatorCount * 5) + 3) & 0xffc) + 4;
    return modes + actuators + pad->combinationDataSize;
}

int _padLoadActInfo(PadState *pad, unsigned char *buffer)
{
    int modes;
    int actuators;

    if (buffer != 0) {
        if (pad->actuators != 0)
            return 0;
        /* kept: the call passes no argument; passing pad compiles differently */
        if ((*(int (*)(void))_padFuncChkEng)() != 0)
            return 0;
    } else {
        return 0;
    }
    pad->configState = PadStateReqInfo;
    modes = (((int)buffer + 3) >> 2) << 2;
    pad->modeIds = (unsigned short *)modes;
    pad->configStep = 1;
    pad->prepareCommand = sendActInfo;
    pad->readCommandReply = recvActInfo;
    pad->infoIndex = 0;
    actuators = modes + (((pad->modeCount + 1) >> 1) << 2);
    pad->actuators = (PadActuator *)actuators;
    pad->combinations = (PadActCombination *)(actuators + (((pad->actuatorCount * 5) + 3) & 0xffc));
    return 1;
}

static void sendActInfo(PadState *pad)
{
    switch (pad->configStep) {
    case 2:
        cmdModeId(pad, pad->infoIndex);
        break;
    case 3:
        cmdActInfo(pad, pad->infoIndex);
        break;
    case 4:
        if (pad->combinationBytesLeft == 0) {
            cmdCombInfo(pad, pad->infoIndex);
        } else {
            cmdCombNext(pad);
        }
        break;
    }
}

static int recvActInfo(PadState *pad)
{
    switch (pad->configStep) {
    case 2: {
        unsigned char idx = pad->infoIndex;
        unsigned short *modes = pad->modeIds;
        unsigned char *rx = pad->rxBuffer;

        modes[idx] = (rx[4] << 8) + rx[5];
        if (++pad->infoIndex >= pad->modeCount) {
            pad->infoIndex = 0;
            break;
        }
        return 0;
    }
    case 3: {
        unsigned char idx = pad->infoIndex;
        unsigned char *rx = pad->rxBuffer;
        PadActuator *act = &pad->actuators[idx];
        int subfunction;

        act->function = rx[4];
        act->subfunction = pad->rxBuffer[5] & 0x7f;
        act->size = pad->rxBuffer[6];
        act->current = pad->rxBuffer[7];
        subfunction = pad->rxBuffer[5];
        act->signal = subfunction >> 7;
        if (++pad->infoIndex >= pad->actuatorCount) {
            pad->infoIndex = 0;
            pad->combinationBytesLeft = 0;
            break;
        }
        return 0;
    }
    case 4: {
        PadActCombination *comb = &pad->combinations[pad->infoIndex];
        unsigned char *rx;
        int cnt;

        if (pad->combinationBytesLeft == 0) {
            unsigned char len = pad->rxBuffer[4];
            unsigned char *indices;

            cnt = 3;
            pad->combinationBytesLeft = len;
            comb->count = len;
            rx = pad->rxBuffer + 5;
            if (pad->infoIndex == 0) {
                indices = (unsigned char *)&pad->combinations[pad->combinationCount];
            } else {
                indices = comb[-1].indices + ((comb[-1].count + 3) & ~3);
            }
            comb->indices = indices;
            combCursor = indices;
        } else {
            rx = pad->rxBuffer + 2;
            cnt = 6;
        }
        while (--cnt != -1) {
            if (pad->combinationBytesLeft == 0)
                break;
            *combCursor++ = *rx++;
            pad->combinationBytesLeft--;
        }
        if (pad->combinationBytesLeft != 0)
            return 0;
        if (++pad->infoIndex >= pad->combinationCount) {
            pad->configState = PadStateStable;
            pad->configStep = 254;
            return 0;
        }
        pad->combinationBytesLeft = 0;
        return 0;
    }
    }
    return 1;
}

int _padSetActAlign(PadState *pad, unsigned char *alignment)
{
    if ((*_padFuncChkEng)(pad) != 0)
        return 0;
    pad->configStep = 1;
    pad->prepareCommand = sendActAlign;
    pad->requestedAlignment = alignment;
    pad->readCommandReply = recvActAlign;
    return 1;
}

static void sendActAlign(PadState *pad)
{
    pad->command = 0x4d;
    pad->commandDataLength = 6;
    pad->commandData = pad->requestedAlignment;
}

static int recvActAlign(PadState *pad)
{
    int act, slot, cnt, size;
    unsigned char *p;

    for (act = 0; act < pad->actuatorCount; act++) {
        p = pad->requestedAlignment;
        cnt = 0;
        for (slot = 5; slot >= 0; slot--) {
            if (*p++ == act)
                cnt++;
        }
        size = pad->actuators[act].size;
        p = pad->requestedAlignment;
        if (size == 0)
            size = 1;
        for (slot = 0; slot < 6; slot++) {
            if (*p++ == act) {
                if (cnt < size) {
                    pad->actuatorAlignment[slot] = 255;
                    cnt--;
                } else {
                    pad->actuatorAlignment[slot] = act;
                }
            }
        }
    }
    pad->configStep = 254;
    return 0;
}

int _padSetMainMode(PadState *pad, unsigned char offset, unsigned char lock)
{
    if ((*_padFuncChkEng)(pad) != 0)
        return 0;
    pad->configStep = 1;
    pad->prepareCommand = sendMainMode;
    pad->readCommandReply = recvMainMode;
    pad->requestedMode[0] = offset;
    pad->requestedMode[1] = lock;
    pad->requestedMode[2] = (offset == pad->modeOffset);
    return 1;
}

static void sendMainMode(PadState *pad)
{
    switch (pad->configStep) {
    case 2:
        pad->command = 0x44;
        pad->commandData = pad->requestedMode;
        pad->commandDataLength = 2;
        break;
    case 3:
        pad->command = 0x4d;
        pad->commandData = pad->actuatorAlignment;
        pad->commandDataLength = 6;
        break;
    }
}

static int recvMainMode(PadState *pad)
{
    if (pad->requestedMode[2] != 0) {
        if (pad->configStep == 2)
            return 1;
        pad->configStep = 254;
    } else {
        (*_padFuncClrInfo)(pad);
#if !defined(VERSION_US) && !defined(VERSION_EU)
        pad->configStep = 0;
#endif
    }
    return 0;
}

void _padCmdParaMode(PadState *pad, int mode)
{
    pad->command = 0x43;
    pad->commandData = &pad->commandParam;
    pad->commandParam = mode;
    pad->commandDataLength = 1;
}

static void cmdInfo(PadState *pad)
{
    pad->command = 0x45;
    pad->commandData = 0;
    pad->commandDataLength = 0;
}

static void cmdModeId(PadState *pad, int index)
{
    pad->command = 0x4c;
    pad->commandData = &pad->commandParam;
    pad->commandParam = index;
    pad->commandDataLength = 1;
}

static void cmdActInfo(PadState *pad, int index)
{
    pad->command = 0x46;
    pad->commandData = &pad->commandParam;
    pad->commandParam = index;
    pad->commandDataLength = 1;
}

static void cmdCombInfo(PadState *pad, int index)
{
    pad->command = 0x47;
    pad->commandData = &pad->commandParam;
    pad->commandParam = index;
    pad->commandDataLength = 1;
}

static void cmdCombNext(PadState *pad)
{
    pad->command = 0x4b;
    pad->commandData = 0;
    pad->commandDataLength = 0;
}
