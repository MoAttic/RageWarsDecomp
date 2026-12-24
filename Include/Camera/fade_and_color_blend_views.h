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
    /** Option bits. @behavior Drawing options MUST be read from it. */
    s32 flags;
} ViewFlags;
/* Color keyframe payload in a 0x64-byte model-section record. */

/**
 * Area record of 0x64 bytes from the level's model section.
 * @behavior The view color SHOULD ease toward the record's color over its period; held values apply while the player is submerged or stunned.
 */
typedef struct ColorBlendRecord {
    /** Area fog color. @behavior The view color SHOULD ease toward it. */
    u8 color[4];
    /** Color while held. @behavior MUST replace color while held. */
    u8 heldColor[4];
    /** Fog position, at most 995. @behavior The view fog SHOULD ease toward it. */
    u32 n;
    /** Fog position while held. @behavior MUST replace the fog position while held. */
    u32 heldN;
    /** Far clip distance. @behavior The view far clip SHOULD ease toward it. */
    f32 a;
    /** Field of view in degrees. @behavior The view field of view SHOULD ease toward it. */
    f32 b;
    /** Far clip while held. @behavior MUST replace the far clip while held. */
    f32 heldA;
    /** Field of view while held. @behavior MUST replace the field of view while held. */
    f32 heldB;
    /** Water surface height used by the sky. @behavior The sky MUST take it as the water level. */
    f32 surfaceHeight;
    /** Blend time, 0 for immediate. @behavior A value of 0 MUST apply the area immediately. */
    f32 period;
    /** Model selected by kind 3 actors. @behavior Kind 3 actors MUST select this model. */
    s16 modelIndex;
    /** Model specific player interpolation target. @behavior The player interpolation MUST move toward it. */
    f32 blend;
    /** Camera movement scale in the area. @behavior The camera movement MUST be scaled by it. */
    f32 speedFactor;
    /** Offset of area effects. @behavior Area effects MUST be offset by it. */
    CVector3 effectOffset;
    /** Height of the jump arc. @behavior A jump pad arc MUST rise by it. */
    f32 jumpPadHeight;
    /** Area behavior bits. @behavior Collision MUST test these bits. */
    u32 collisionFlags;
    /** Warp the area leads to. @behavior A warp area MUST lead to this warp. */
    u16 warpId;
    /** Sound of a pressure plate. @behavior A pressure plate MUST play this sound. */
    u16 pressurePlateSoundNumber;
    /** Collision option bits. @behavior Collision MUST test these bits. */
    u32 collisionOptions;
    /** Area sound id. @behavior The area MUST use this sound. */
    u16 sound;
    /** Material bits. @behavior Bit 0x40 MUST mark the flag the damage code tests. */
    u16 materialFlags;
    /** Third flag set. @behavior Area flag tests MAY read it. */
    u16 thirdFlags;
    /** Sky layers shown. @behavior Each set bit MUST enable a sky layer. */
    u16 skyLayers;
    /** Returned by Region_GetModelBlendByte58. @behavior Region lookups MUST return it unchanged. */
    u8 byte58;
    /** Returned by Region_GetModelBlendByte59. @behavior Region lookups MUST return it unchanged. */
    u8 byte59;
    /** Music of the area. @behavior The area MUST select this music. */
    u8 musicId;
    /** Ambient sound set. @behavior The area MUST select this sound set. */
    u8 ambientSounds;
    /** Color on the map. @behavior The map MUST draw the area in it. */
    u8 mapColor;
    /** Push strength of the surface current. @behavior A current MUST push with this strength. */
    u8 currentStrength;
    /** Jump pad flight time in 15 tick units. @behavior Jump pad flight MUST last this many 15 tick units. */
    u8 jumpPadTime;
    /** Push direction of the surface current. @behavior A current MUST push along it. */
    s8 currentX;
    /** Push direction, y. @behavior A current MUST push along it. */
    s8 currentY;
    /** Push direction, z. @behavior A current MUST push along it. */
    s8 currentZ;
} ColorBlendRecord;

/**
 * Fade block of a camera record.
 * @behavior The overlay MUST fade in, hold and fade out without exceeding its maximum alpha. The camera fields before the timer are not described here.
 */
struct Overlay {
    char pad0[0x538];
    /** Seconds in the current phase. @behavior MUST restart at each phase change. */
    f32 timer;
    /** Camera fog position. @behavior Drawing MUST set the fog position from it. */
    s32 fogNear;
    /** Fog position before the current blend. @behavior Fog blending MUST start from it. */
    u32 previousFogNear;
    /** 0 off, 1 fade in, 2 hold, 3 fade out. @behavior The fade MUST advance through the phases in order. */
    u32 state;
    /** Damage tint mode. @behavior The damage tint MUST follow this mode. */
    s8 damageEffectMode;
    /** Damage tint delay. @behavior The damage tint MUST wait this long. */
    s8 damageEffectDelay;
    /** Peak opacity. @behavior The fade MUST NOT exceed it. */
    u8 alphaMax;
    /** Fade in time. @behavior The fade in MUST last this long. */
    u8 fadeIn;
    /** Hold time. @behavior The hold MUST last this long. */
    u8 hold;
    /** Fade out time. @behavior The fade out MUST last this long. */
    u8 fadeOut;
    /** Tint red. @behavior The overlay MUST be tinted with it. */
    u8 fadeRed;
    /** Tint green. @behavior The overlay MUST be tinted with it. */
    u8 fadeGreen;
    /** Tint blue. @behavior The overlay MUST be tinted with it. */
    u8 fadeBlue;
    /** Current opacity. @behavior MUST NOT exceed alphaMax. */
    u8 alpha;
};

/**
 * State of a lens flare effect.
 * @behavior A lens flare MUST draw only while enabled.
 */
struct LensFlareEffectState {
    /** Nonzero to show the flare. @behavior The flare MUST draw only when it is nonzero. */
    s32 enabled;
    /** Word of the flare state. @behavior Initialization MUST clear it. */
    s32 stateWordOne;
    /** Word of the flare state. @behavior Initialization MUST clear it. */
    s32 stateWordTwo;
    /** Word of the flare state. @behavior Initialization MUST clear it. */
    s32 stateWordThree;
    /** Word of the flare state. @behavior Initialization MUST clear it. */
    s32 stateWordFour;
    /** Word of the flare state. @behavior Initialization MUST clear it. */
    s32 stateWordFive;
    /** Word of the flare state. @behavior Initialization MUST clear it. */
    s32 stateWordSix;
    /** Word of the flare state. @behavior Initialization MUST clear it. */
    s32 stateWordSeven;
    union {
        /** Cleared as an integer. @behavior Initialization MUST clear it. */
        s32 i;
        /** Read back as zero. @behavior MUST alias the integer. */
        f32 f;
    } initialScalar;
    /** Offset, cleared. @behavior Initialization MUST clear it. */
    CVector3 v;
    /** Size multiplier, starts at 1. @behavior Initialization MUST set it to 1. */
    f32 scale;
    /** Word of the flare state. @behavior Initialization MUST clear it. */
    s32 stateWordEight;
    /** Starts at 0. @behavior Initialization MUST set it to 0. */
    f32 scalarOffset;
    /** Radians, starts at 10 degrees. @behavior Initialization MUST set it to 10 degrees. */
    f32 defaultAngle;
    /** Default camera surface type. @behavior Initialization MUST set it to the default surface type. */
    s32 defaultStateValue;
};

/**
 * Camera read for its clear color.
 * @behavior Screen effects MUST take their color from the camera clear channels.
 */
struct ThreeChannels {
    /** The camera record. @behavior Effects MUST read the clear channels from it. */
    GameplayCamera camera;
};

/**
 * Rotation usable as floats or raw words.
 * @behavior Copies MAY use the words to avoid floating point moves.
 */
typedef union Rotation {
    /** Quaternion components. @behavior MUST alias the words. */
    f32 f[4];
    /** The same bits. @behavior MUST alias the floats. */
    u32 word[4];
} Rotation;

/**
 * Vector usable as floats or raw words.
 * @behavior Copies MAY use the words to avoid floating point moves.
 */
typedef union TransformVector {
    /** The vector. @behavior MUST alias the words. */
    CVector3 value;
    /** The same bits. @behavior MUST alias the floats. */
    u32 word[3];
} TransformVector;
#endif
