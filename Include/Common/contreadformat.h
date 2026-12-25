#ifndef COMMON_CONTREADFORMAT_H
#define COMMON_CONTREADFORMAT_H
#include "Audio/synth_player_and_voice_records.h"
#include "types.h"
#include "Common/runtime_declarations.h"
struct ALPlayer_s14;
struct ContReadFormat;
typedef struct ContReadFormat ContReadFormat;

struct ALSynthalSndpNew;
/**
 * @behavior Holds the synthesizer driver state used by the sound player, reduced to the head of its player list.
 */
struct ALSynthalSndpNew {
    struct ALPlayer_s14 *head;
};

struct ALSndPlayeralSndpNew;
struct ALSynthalSndpNew;
/**
 * @behavior Holds a sound player with its player node, event queue, next event, synthesizer driver, sound state table and timing counters.
 */
struct ALSndPlayeralSndpNew {
    ALPlayer_s14 node;
    ALEventQueue evtq;
    ALEvent nextEvent;
    struct ALSynthalSndpNew *drvr;
    s32 target;
    void *sndState;
    s32 maxSounds;
    s32 frameTime;
    s32 nextDelta;
    s32 curTime;
};

struct ALGlobalsalSndpNew;
typedef struct ALGlobalsalSndpNew ALGlobalsalSndpNew;

extern int g_controllerInitialized;



struct ALSoundState;
typedef struct ALSoundState ALSoundState;

struct ALSndPlayeralSndpNew;
typedef struct ALSndPlayeralSndpNew ALSndPlayeralSndpNew;


struct ALSynthalSndpNew;
typedef struct ALSynthalSndpNew ALSynthalSndpNew;

struct ALGlobalsalSndpNew;
/**
 * @behavior Holds the global audio state, reduced to the synthesizer driver that the sound player uses.
 */
struct ALGlobalsalSndpNew {
    ALSynthalSndpNew drvr;
};

struct ContReadFormat;
/**
 * @behavior Lays out the 8-byte controller read command and reply in PIF RAM, one record per channel.
 * @invariant __osPackReadData writes the record and osContGetReadData copies the reply back out of the same layout.
 */
struct ContReadFormat {
    /** PIF no-op byte. @behavior MUST be 0xFF; the PIF skips it, which keeps the record 8 bytes long. */
    u8 pifNoOp;
    /** Bytes sent to the controller. @behavior MUST be 1 for a pad read. */
    u8 txsize;
    /** Bytes received. @behavior MUST be 4 on request; the top two bits of the reply byte report a channel error. */
    u8 rxsize;
    /** Controller command. @behavior MUST be 1 for a pad read. */
    u8 cmd;
    /** Button bits of the reply. @behavior The request fills it with 0xFFFF. */
    u16 button;
    /** Horizontal stick position of the reply. @behavior The request fills it with -1. */
    s8 stick_x;
    /** Vertical stick position of the reply. @behavior The request fills it with -1. */
    s8 stick_y;
};

struct ContPad;
/**
 * @behavior Holds one decoded controller reading with its button bits, stick axes and an error byte.
 */
struct ContPad {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    u8 error;
};


struct ALSoundState;
/**
 * @behavior Tracks one playing sound with its voice, sound pointer, priority, pitch, state, volume, pan and effects mix.
 */
struct ALSoundState {
    ALVoice voice;
    void *sound;
    s16 priority;
    f32 pitch;
    s32 state;
    s16 vol;
    u8 pan;
    u8 fxMix;
};


struct ContPad;
typedef struct ContPad ContPad;
#endif
