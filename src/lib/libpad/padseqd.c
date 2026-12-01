#include "pad_int.h"

#if defined(VERSION_US) || defined(VERSION_EU)
static int sendAuto(PadState *pad);
static void recvAuto(PadState *pad);
#else
static void sendAuto(PadState *pad);
void _dirRecvAuto(PadState *pad);
#define recvAuto _dirRecvAuto
#endif
static int checkEngaged(PadState *pad);

void _padInitDirSeq(void)
{
    _padFuncSendAuto = (int (*)(PadState *))sendAuto;
    _padFuncChkEng = checkEngaged;
#if defined(VERSION_US) || defined(VERSION_EU)
    _padFuncRecvAuto = recvAuto;
#endif
}

#if defined(VERSION_US) || defined(VERSION_EU)
static int sendAuto(PadState *pad)
#else
static void sendAuto(PadState *pad)
#endif
{
    if (pad->rxBuffer[0] == 0xf3 && pad->controllerType == 0) {
        _padCmdParaMode(pad, 0);
#if defined(VERSION_US) || defined(VERSION_EU)
        return 0;
#else
        return;
#endif
    }

    switch (pad->configStep) {
    case 0:
        break;
    case 1:
        _padCmdParaMode(pad, 1);
        break;
    case 254:
        _padCmdParaMode(pad, 0);
        break;
    case 255:
        break;
    default:
        if (pad->prepareCommand != 0)
            pad->prepareCommand(pad);
        else
            _padSendAtLoadInfo(pad);
        break;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    return 0;
#endif
}

#if defined(VERSION_US) || defined(VERSION_EU)
static void recvAuto(PadState *pad)
#else
void _dirRecvAuto(PadState *pad)
#endif
{
    unsigned char previousType;
    int i;

    previousType = pad->controllerType;
    pad->controllerType = pad->rxBuffer[0] >> 4;
    if (pad->controllerType == 15) {
        pad->controllerType = previousType;
    } else {
        pad->resultBuffer[0] = 0;
        pad->resultBuffer[1] = pad->rxBuffer[0];
        for (i = 2; i < pad->rxLength; i++)
            pad->resultBuffer[i] = pad->rxBuffer[i];
    }

    if ((pad->rxBuffer[1] == 0 && (pad->configStep != 1 || pad->prepareCommand != 0) &&
         pad->commandHold == 0) ||
        (!checkEngaged(pad) && !pad->lastCommand && !pad->retries &&
         pad->controllerType != previousType))
        _padFuncClrInfo(pad);

    pad->retries = 0;
    if ((unsigned char)(pad->configStep - 2) < 252 && pad->rxBuffer[0] != 0xf3)
        _padFuncClrInfo(pad);

    if (pad->configStep != 0 && pad->configStep != 255 && pad->command == 0)
        return;

    switch (pad->configStep) {
    case 0:
        if (pad->controllerType == 0)
            break;
        pad->configState = 1;
        pad->configStep++;
        break;
    case 1:
        pad->infoIndex = 0;
        pad->configStep++;
        break;
    case 254:
        pad->configStep++;
        break;
    case 255:
        break;
    default:
        if (pad->readCommandReply != 0)
            pad->configStep += pad->readCommandReply(pad);
        else
            pad->configStep += _padRecvAtLoadInfo(pad);
        break;
    }
}

void _dirFailAuto(PadState *pad, int result)
{
    pad->failCount++;
    if (pad->configStep != 0) {
        if (pad->configStep == 1) {
            if (pad->retries < 2) {
                ++pad->retries;
            } else {
                pad->configState = 2;
                pad->configStep = 255;
            }
            return;
        }
        if (pad->retries < 4) {
            ++pad->retries;
            return;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        if (pad->configState != 0)
#endif
            _padFuncClrInfo(pad);
    }

    if (pad->rxBuffer[0] != 0xf3) {
#if defined(VERSION_US) || defined(VERSION_EU)
        pad->resultBuffer[0] = 255;
#else
        pad->resultBuffer[0] = result;
#endif
        pad->resultBuffer[1] = 0;
        pad->controllerType = 0;
    }
}

static int checkEngaged(PadState *pad)
{
    if (pad->modeExtendedId == 0 || pad->configStep != 255)
        return 1;
    return 0;
}
