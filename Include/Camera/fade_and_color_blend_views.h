#ifndef CAMERA_FADE_AND_COLOR_BLEND_VIEWS_H
#define CAMERA_FADE_AND_COLOR_BLEND_VIEWS_H
#include "Common/viewflags.h"
#include "Common/sharedplayer.h"
typedef struct LensFlareEffectState LensFlareEffectState;
typedef struct ThreeChannels ThreeChannels;
typedef struct Overlay Overlay;
struct Overlay;
/* XYZ minimum and maximum bounds, copied as a single record. */
/**
 * The flag word of a view.
 * @behavior A view's drawing options are read from this flag word.
 */
typedef struct ViewFlags { s32 flags; } ViewFlags;
/* Color keyframe payload in a 0x64-byte model-section record. */
/**
 * A color keyframe of an area's environment.
 * @behavior The view color changes toward the keyframe color over its period, and a held color keeps it steady.
 */
typedef struct ColorBlendRecord {
    u8 color[4];
    u8 heldColor[4];
    u32 n, heldN;
    f32 a, b, heldA, heldB;
    u8 reservedBytes[4];
    f32 period;
    u8 reservedBytes1[0x64 - 0x28];
} ColorBlendRecord;
/**
 * A screen overlay with its fade timings.
 * @behavior An overlay fades in, holds and fades out by the timings stored here and never gets more opaque than its maximum.
 */
struct Overlay {
    char pad0[0x538];
    f32 timer;
    char pad53C[8];
    u32 state;
    char pad548[2];
    u8 alphaMax;
    u8 fadeIn;
    u8 hold;
    u8 fadeOut;
    char pad54E[3];
    u8 alpha;
};
/**
 * The state of a lens flare effect.
 * @behavior A lens flare is shown or hidden by its enabled word, and its scale and angle start from defaults.
 */
struct LensFlareEffectState {
    s32 enabled;
    s32 stateWordOne;
    s32 stateWordTwo;
    s32 stateWordThree;
    s32 stateWordFour;
    s32 stateWordFive;
    s32 stateWordSix;
    s32 stateWordSeven;
    union {s32 i; f32 f;} initialScalar;
    CVector3 v;
    f32 scale;
    s32 stateWordEight;
    f32 scalarOffset;
    f32 defaultAngle;
    s32 defaultStateValue;
};
/**
 * Three color channels of a screen effect.
 * @behavior A screen effect takes its red, green and blue values from these three bytes.
 */
struct ThreeChannels {
    char pad0[0x520];
    u8 first;
    u8 second;
    u8 third;
};
/**
 * A rotation of four floats that can also be read as four words.
 * @behavior The same rotation can be handled as numbers or copied as raw words.
 */
typedef union Rotation { f32 f[4]; u32 word[4]; } Rotation;
/**
 * A vector that can also be read as three words.
 * @behavior The same vector can be handled as numbers or copied as raw words.
 */
typedef union TransformVector { CVector3 value; u32 word[3]; } TransformVector;
#endif
