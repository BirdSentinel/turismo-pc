/*
 * LIBPAD's internal interface: the per-port controller record, the SIO0 registers and the
 * entry points its modules share.
 */
#ifndef _PAD_INT_H_
#define _PAD_INT_H_

typedef struct PadActuator {
    unsigned char function;
    unsigned char subfunction;
    unsigned char size;
    unsigned char current;
    unsigned char signal;
} PadActuator;

typedef struct PadActCombination {
    unsigned char count;
    unsigned char *indices;
} PadActCombination;

/* PadState.configState: PadGetState's states */
#define PadStateFindPad  1
#define PadStateFindCTP1 2
#define PadStateFindCTP2 3
#define PadStateReqInfo  4
#define PadStateStable   6

/* One controller's state, 0xF0 bytes; PADPORTD holds the two ports' records. */
typedef struct PadState PadState;
struct PadState {
    unsigned short *modeIds;
    PadActuator *actuators;
    PadActCombination *combinations;
    PadState *sockets;
    PadState *parent;
    void (*prepareCommand)(PadState *pad);
    int (*readCommandReply)(PadState *pad);
    unsigned char unused1c[4];
    unsigned char *requestedAlignment;
    unsigned char commandParam;
    unsigned char *actuatorValues;
    unsigned char *commandData;
    unsigned char *resultBuffer;
    unsigned char actuatorValueCount;
    unsigned char commandDataLength;
    unsigned char command;
    unsigned char lastCommand;
    unsigned char multitapCommandBusy;
    unsigned char *rxBuffer;
    unsigned char *txBuffer;
    unsigned char rxLength;
    unsigned char txLength;
    unsigned char configStep;
    unsigned char infoIndex;
    unsigned char combinationBytesLeft;
    unsigned char configState;
    unsigned char retries;
    unsigned int failCount;
    unsigned char commandHold;
    unsigned char requestedMode[3];
    unsigned char unused54[3];
    unsigned char actuatorEnabled[6];
    unsigned char actuatorAlignment[6];
    unsigned char infoBuffer[128];
    unsigned char modeCount;
    unsigned char modeOffset;
    unsigned short modeExtendedId;
    unsigned char controllerType;
    unsigned char actuatorCount;
    unsigned char combinationCount;
    unsigned char unusedeb;
    int combinationDataSize;
};

/* The SIO0 controller and memory-card port, at 0x1f801040. */
typedef struct SerialRegisters {
    volatile unsigned char data;
    unsigned char unused01[3];
    volatile unsigned short status;
    unsigned short unused06;
    volatile unsigned short mode;
    volatile unsigned short control;
    unsigned short unused0c;
    volatile unsigned short baud;
} SerialRegisters;

/* PADMAIN */
extern void (*_padFuncNextPort)(int result);
extern void (*_padFuncClrInfo)(PadState *pad);
#if defined(VERSION_US) || defined(VERSION_EU)
extern int (*_padFuncGetTxd)(PadState *pad, int tap);
#else
extern int (*_padFuncGetTxd)(PadState *pad);
#endif
extern void (*_padFuncCurrLimit)(PadState *pad);
extern int (*_padFuncPtr2Port)(PadState *pad);
extern PadState *(*_padFuncPort2Info)(int port);
extern int (*_padFuncSendAuto)(PadState *pad);
extern int (*_padFuncChkEng)(PadState *pad);
extern void (*_padFuncRecvAuto)(PadState *pad);
extern void (*_padFuncClrCmdNo)(PadState *pad);
extern void (*_padFuncIntGun)(void);
extern void (*_padFuncSetGunPort)(void);
extern void (*_padFuncGetGunPos)(void);
extern PadState *_padInfoDir;
extern int _padIntExec;
extern int _padGunExec;
extern int _padSioChan;
extern int _padSioState;
extern int _padTotalCurr;
extern int _padModeMtap;
extern int _padChanStart;
extern int _padChanStop;
extern int _padFixResult[2];

void _padSetVsyncParam(void);
int _padChkVsync(void);
void _padStartCom(void);
void _padStopCom(void);
int _padInitSioMode(PadState *pad);
#if defined(VERSION_US) || defined(VERSION_EU)
int _padSioRW(PadState *pad, int tx);
int _padSioRW2(PadState *pad, int tx);
#else
int _padSioRW(int tx);
#endif
int _padClrIntSio0(void);
void _padWaitRXready(void);

/* PADCMD */
void _padSetAct(PadState *pad, unsigned char *values, int count);
void _padSetCmd(PadState *pad, int command, unsigned char *data, int length);
void _padSendAtLoadInfo(PadState *pad);
int _padRecvAtLoadInfo(PadState *pad);
int _padGetActSize(PadState *pad);
int _padLoadActInfo(PadState *pad, unsigned char *buffer);
int _padSetActAlign(PadState *pad, unsigned char *alignment);
int _padSetMainMode(PadState *pad, unsigned char offset, unsigned char lock);
void _padCmdParaMode(PadState *pad, int mode);

/* PADIF */
extern int (*padIntFunc[])(PadState *pad);

/* PADSEQD */
void _padInitDirSeq(void);
#if !defined(VERSION_US) && !defined(VERSION_EU)
void _dirRecvAuto(PadState *pad);
#endif
void _dirFailAuto(PadState *pad, int result);

/* WAITRC2 */
extern unsigned long _startTime;
extern unsigned long _waitTime;
void setRC2wait(unsigned long wait);
int chkRC2wait(void);

#endif
