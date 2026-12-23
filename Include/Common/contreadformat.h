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
 * @behavior Lays out one controller read command and reply, with transmit and receive sizes, a command byte, the button bits and stick axes.
 */
struct ContReadFormat {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u16 button;
    s8 stick_x;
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
