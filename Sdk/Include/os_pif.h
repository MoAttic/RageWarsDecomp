#ifndef OS_PIF_H
#define OS_PIF_H
#include "Pr/ultratypes.h"
#include "Pr/rcp.h"
#include "Pr/os_thread.h"
#include "Pr/os_message.h"
#include "Pr/os_exception.h"
#include "Pr/os_tlb.h"
#include "Pr/os_pi.h"
#include "Pr/os_vi.h"
#include "Pr/os_ai.h"
#include "Pr/os_time.h"
#include "Pr/os_cont.h"
#include "Pr/os_pfs.h"
#include "Pr/os_gbpak.h"
#include "Pr/os_voice.h"
#include "Pr/os_cache.h"
#include "Pr/os_debug.h"
#include "Pr/os_system.h"
#include "Pr/os_eeprom.h"
#include "Pr/os_flash.h"
#include "Pr/os_host.h"
#include "Pr/os_convert.h"
#include "Pr/os_rdp.h"
#include "Pr/os_motor.h"
#include "Pr/os_libc.h"
#include "Pr/region.h"
#include "Pr/rmon.h"
#include "Pr/sptask.h"
#include "Pr/mbi.h"
#include "Pr/libaudio.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
#include <Pr/os_internal_reg.h>
#include <Pr/os_internal_si.h>
/**
 * The 64 byte PIF RAM block that a serial interface transfer moves.
 * @behavior A transfer MUST move the whole block.
 */
typedef struct OSPifRam {
    /** Packed joybus commands and replies. @behavior MUST end at the first 0xFE command byte. */
    u32 ramarray[15];
    /** PIF control word. @behavior MUST be 1 to make the PIF run the commands. */
    u32 pifstatus;
} OSPifRam;

/**
 * One channel's status or reset command in PIF RAM, 8 bytes.
 * @behavior Blocks MUST be written one per controller channel, in channel order.
 */
typedef struct __OSContRequesFormat {
    /** Alignment byte before the command. @behavior MUST be 0xFF, which the PIF skips. */
    u8 leadingNop;
    /** Bytes sent to the controller. @behavior MUST be 1. */
    u8 txsize;
    /** Bytes expected back. @behavior The top two bits MUST report the channel error. */
    u8 rxsize;
    /** Joybus command. @behavior MUST be the query or reset command. */
    u8 cmd;
    /** Reply: low byte of the device type. @behavior MUST be 0xFF before the transfer. */
    u8 typeh;
    /** Reply: high byte of the device type. @behavior MUST be 0xFF before the transfer. */
    u8 typel;
    /** Reply: device status. @behavior MUST be 0xFF before the transfer. */
    u8 status;
    /** Alignment byte after the reply. @behavior MUST be 0xFF, which the PIF skips. */
    u8 trailingNop;
} __OSContRequesFormat;
/**
 * Packs a button read command for every controller channel.
 * @behavior MUST end the command list with 0xFE.
 */
extern void __osPackReadData(void);
/**
 * Packs the PIF block that resets the controller channels.
 * @behavior MUST set the PIF control word to run it.
 */
extern void __osPackResetData(void);
/**
 * Packs a Controller Pak block read for one channel.
 * @behavior MUST skip one byte for each earlier channel.
 * @param channel controller channel
 * @param blockAddress pak block address
 */
extern void __osPackRamReadData(s32 channel, s32 blockAddress);
/**
 * Packs a Controller Pak block write for one channel.
 * @behavior MUST copy one 32 byte block into the command.
 * @param channel controller channel
 * @param blockAddress pak block address
 * @param inputData block to write
 */
extern void __osPackRamWriteData(s32 channel, s32 blockAddress, u8 *inputData);
/**
 * Creates the queue that serialises serial interface access.
 * @behavior MUST leave one token in the queue.
 */
extern void __osSiCreateAccessQueue(void);
extern struct OSPifRam g_controllerStatusPifBuffer;
extern struct OSPifRam g_controllerQueryPifBuffer;
extern u8 g_controllerChannelCount[];
extern OSMesgQueue g_peripheralDmaAccessQueue;
extern OSMesg g_peripheralDmaAccessMessage;
extern s32 g_peripheralAccessQueueInitialized[];
#endif
