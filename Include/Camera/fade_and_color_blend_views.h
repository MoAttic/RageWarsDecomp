#ifndef CAMERA_FADE_AND_COLOR_BLEND_VIEWS_H
#define CAMERA_FADE_AND_COLOR_BLEND_VIEWS_H
#include "Common/viewflags.h"
#include "Common/sharedplayer.h"
#include "Common/gameplay_camera.h"
typedef struct LensFlareEffectState LensFlareEffectState;
typedef struct ThreeChannels ThreeChannels;
typedef struct Overlay Overlay;
struct Overlay;
/* XYZ minimum and maximum bounds, copied as a single record. */

/**
 * Flag word of a view.
 * @behavior Drawing options MUST be read from this word.
 */
typedef struct ViewFlags {
    s32 flags; /* option bits */
} ViewFlags;
/* Color keyframe payload in a 0x64-byte model-section record. */

/**
 * Area record of 0x64 bytes from the level's model section.
 * @behavior The view color SHOULD ease toward the record's color over its period; held values apply while the player is submerged or stunned.
 */
typedef struct ColorBlendRecord {
    u8 color[4]; /* area fog color */
    u8 heldColor[4]; /* color while held */
    u32 n; /* fog position, at most 995 */
    u32 heldN; /* fog position while held */
    f32 a; /* far clip distance */
    f32 b; /* field of view in degrees */
    f32 heldA; /* far clip while held */
    f32 heldB; /* field of view while held */
    f32 surfaceHeight; /* water surface height used by the sky */
    f32 period; /* blend time, 0 for immediate */
    s16 modelIndex; /* model selected by kind 3 actors */
    f32 blend; /* model specific player interpolation target */
    f32 speedFactor; /* camera movement scale in the area */
    CVector3 effectOffset; /* offset of area effects */
    s32 reservedWordA; /* not read by the game code */
    u32 collisionFlags; /* area behavior bits */
    s32 reservedWordB; /* not read by the game code */
    u32 collisionOptions; /* collision option bits */
    u16 sound; /* area sound id */
    u16 materialFlags; /* material bits; 0x40 is the sixth flag the damage code tests */
    s32 reservedWordC; /* not read by the game code */
    u8 byte58; /* returned by Region_GetModelBlendByte58 */
    u8 byte59; /* returned by Region_GetModelBlendByte59 */
    u8 reservedByteA; /* not read by the game code */
    u8 reservedByteB; /* not read by the game code */
    u8 reservedByteC; /* not read by the game code */
    u8 currentStrength; /* push strength of the surface current */
    u8 unusedAfterCurrentStrength; /* not read by the game code */
    s8 currentX; /* push direction of the surface current */
    s8 currentY; /* push direction, y */
    s8 currentZ; /* push direction, z */
} ColorBlendRecord;

/**
 * Fade block of a camera record.
 * @behavior The overlay MUST fade in, hold and fade out without exceeding its maximum alpha. The camera fields before the timer are not described here.
 */
struct Overlay {
    char pad0[0x538];
    f32 timer; /* seconds in the current phase */
    s32 fogNear; /* camera fog position */
    s32 reservedWord; /* not read by the fade code */
    u32 state; /* 0 off, 1 fade in, 2 hold, 3 fade out */
    s8 damageEffectMode; /* damage tint mode */
    s8 damageEffectDelay; /* damage tint delay */
    u8 alphaMax; /* peak opacity */
    u8 fadeIn; /* fade in time */
    u8 hold; /* hold time */
    u8 fadeOut; /* fade out time */
    u8 fadeRed; /* tint color */
    u8 fadeGreen; /* tint green */
    u8 fadeBlue; /* tint blue */
    u8 alpha; /* current opacity */
};

/**
 * State of a lens flare effect.
 * @behavior A lens flare MUST draw only while enabled.
 */
struct LensFlareEffectState {
    s32 enabled; /* nonzero to show the flare */
    s32 stateWordOne; /* cleared on initialization */
    s32 stateWordTwo; /* cleared on initialization */
    s32 stateWordThree; /* cleared on initialization */
    s32 stateWordFour; /* cleared on initialization */
    s32 stateWordFive; /* cleared on initialization */
    s32 stateWordSix; /* cleared on initialization */
    s32 stateWordSeven; /* cleared on initialization */
    union {
        s32 i; /* cleared as an integer */
        f32 f; /* read back as zero */
    } initialScalar;
    CVector3 v; /* offset, cleared */
    f32 scale; /* size multiplier, starts at 1 */
    s32 stateWordEight; /* cleared on initialization */
    f32 scalarOffset; /* starts at 0 */
    f32 defaultAngle; /* radians, starts at 10 degrees */
    s32 defaultStateValue; /* default camera surface type */
};

/**
 * Camera read for its clear color.
 * @behavior Screen effects MUST take their color from the camera clear channels.
 */
struct ThreeChannels {
    GameplayCamera camera; /* clearRed, clearGreen and clearBlue are read */
};

/**
 * Rotation usable as floats or raw words.
 * @behavior Copies MAY use the words to avoid floating point moves.
 */
typedef union Rotation {
    f32 f[4]; /* quaternion components */
    u32 word[4]; /* the same bits */
} Rotation;

/**
 * Vector usable as floats or raw words.
 * @behavior Copies MAY use the words to avoid floating point moves.
 */
typedef union TransformVector {
    CVector3 value; /* the vector */
    u32 word[3]; /* the same bits */
} TransformVector;
#endif
