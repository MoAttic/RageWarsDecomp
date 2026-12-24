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
    f32 surfaceHeight;
    f32 period;
    s16 modelIndex;
    f32 blend;
    f32 speedFactor;
    CVector3 effectOffset;
    s32 reservedWordA;
    u32 collisionFlags;
    s32 reservedWordB;
    u32 collisionOptions;
    u16 sound;
    u16 materialFlags;
    s32 reservedWordC;
    u8 byte58;
    u8 byte59;
    u8 reservedByteA;
    u8 reservedByteB;
    u8 reservedByteC;
    u8 currentStrength;
    u8 unusedAfterCurrentStrength;
    s8 currentX;
    s8 currentY;
    s8 currentZ;
} ColorBlendRecord;
/**
 * A screen overlay with its fade timings.
 * @behavior An overlay fades in, holds and fades out by the timings stored here and never gets more opaque than its maximum.
 */
struct Overlay {
    char pad0[0x538];
    f32 timer;
    s32 fogNear;
    s32 reservedWord;
    u32 state;
    s8 damageEffectMode;
    s8 damageEffectDelay;
    u8 alphaMax;
    u8 fadeIn;
    u8 hold;
    u8 fadeOut;
    u8 fadeRed;
    u8 fadeGreen;
    u8 fadeBlue;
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
    GameplayCamera camera;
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
