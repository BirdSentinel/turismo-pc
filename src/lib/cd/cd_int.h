/*
 * Internal hardware definitions, streaming state, and interfaces for LIBCD.
 */
#ifndef _CD_INT_H_
#define _CD_INT_H_

#include <sys/types.h>
#include <libcd.h>
#include "psx_hw.h"

/* Controller commands not defined by libcd.h. */
#define CdlReset		0x0a
#define CD_CMD_TEST		0x19

/* Drive status bits treated as errors by the interrupt handler. */
#define CD_STAT_ID_ERROR	0x08
#define CD_STAT_ERROR_BITS	(CdlStatShellOpen | CD_STAT_ID_ERROR | CdlStatSeekError | CdlStatError)

/* CD_REG0 selects the register bank for CD_REG1, CD_REG2 and CD_REG3. */
#define CD_BANK_COMMAND		0	/* command, parameters, request */
#define CD_BANK_INTR		1	/* interrupt enable and flags */
#define CD_BANK_ATV_LEFT	2
#define CD_BANK_ATV_RIGHT	3	/* also holds the volume apply register */

#define CD_STAT_INDEX_MASK	0x03	/* the bank selected */
#define CD_STAT_RSLRRDY		0x20	/* response FIFO not empty */
#define CD_STAT_DRQSTS		0x40	/* data FIFO not empty */
#define CD_REQ_BFRD		0x80	/* request the sector's data */
#define CD_INT_MASK		0x07
#define CD_ADVC_APPLY		0x20
#define CD_ATV_UNITY		0x80
#define CD_RESULT_SIZE		8	/* maximum response bytes read per interrupt */
#define CD_COM_MAX		32
#define CD_INT_MAX		8

/* Bus delay registers and timings. */
#define CDROM_DELAY_ADDR	0x1f801018
#define COM_DELAY_ADDR		0x1f801020
#define CDROM_DELAY_DMA		0x20943
#define COM_DELAY_DMA		0x1323
#define COM_DELAY_DEFAULT	0x1325

#define DMA_DPCR_CDROM_EN	0x00008000	/* DMA3 (CD-ROM) enable */
#define DMA_BCR_SINGLE_BLOCK	0x00010000	/* one block */
#define DMA_CHCR_CDROM_READ	0x11000000	/* CD-ROM -> RAM, start, trigger */

/* Current master volume: halfword offsets from SPU_REG_BASE. */
#define SPU_REG_CUR_MVOL_L	0xdc
#define SPU_REG_CUR_MVOL_R	0xdd
#define SPUCNT_CD_INIT		(SPUCNT_ENABLE | SPUCNT_UNMUTE | SPUCNT_CD_MIX)
#define SPU_VOL_MAX		0x3fff

#define CD_ALARM_VSYNC		960	/* in vertical blanks */
#define CD_ALARM_LIMIT		0x3c0000

/* bios.c defines these */
extern CdlCB CD_cbsync;
extern CdlCB CD_cbready;
extern CdlCB CD_cbread;
extern int CD_debug;
#if SDK_RELEASE != 370
extern int CD_status;
#endif
extern int CD_status1;
extern int CD_nopen;
extern CdlLOC CD_pos;
extern u_char CD_mode;
extern u_char CD_com;
extern char *CD_comstr[CD_COM_MAX];
extern char *CD_intstr[CD_INT_MAX];

extern int CD_sync(int mode, u_char *result);
extern int CD_ready(int mode, u_char *result);
extern int CD_cw(u_char com, u_char *param, u_char *result, int async);
extern int CD_vol(CdlATV *vol);
extern void CD_flush(void);
extern int CD_initvol(void);
extern void CD_initintr(void);
extern int CD_init(void);
extern int CD_datasync(int mode);
extern int CD_getsector(void *madr, int size);
extern int CD_getsector2(void *madr, int size);
extern void CD_set_test_parmnum(int n);

extern int init_ring_status(int start, u_long n);

#ifdef CD_STREAM_MODULE
/* Each stream unit defines its own register pointers and contributes these COMMON symbols. */
static volatile u_char *CD_REG0 = (volatile u_char *)CDROM_REG0_ADDR;
static volatile u_char *CD_REG1 = (volatile u_char *)CDROM_REG1_ADDR;
static volatile u_char *CD_REG2 = (volatile u_char *)CDROM_REG2_ADDR;
static volatile u_char *CD_REG3 = (volatile u_char *)CDROM_REG3_ADDR;

u_long Stframe_no;
u_long StFinalSector;
short Stsector_offset;
u_long StRgb24;
u_long StEmu_Idx;	/* sector index in the RAM stream StSetEmulate gives */
/* Callbacks set by StSetStream and StSetEmulate. */
void (*StFunc1)();
void (*StFunc2)();
u_long StCdIntrFlag;
u_long StRingIdx1;	/* the ring slot StCdInterrupt fills next */
u_long StRingIdx2;	/* the first slot of the frame being filled */
u_long StRingIdx3;	/* the slot StGetNext reads next */
u_long StStartFrame;
u_long StCHANNEL;	/* requested channel; CChannel changes between frames */
u_long *StEmu_Addr;	/* RAM stream from StSetEmulate */
u_long StEndFrame;
u_long StSTART_FLAG;
u_long *StRingAddr;
u_long *StRingBase;	/* where the current sector's data goes */
u_long StRingSize;
u_long CChannel;	/* the channel being read */
#endif /* CD_STREAM_MODULE */

#endif /* _CD_INT_H_ */
