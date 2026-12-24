#ifndef COMMON_BOX_CONTACT_H
#define COMMON_BOX_CONTACT_H
#include "types.h"
#include "Common/sharedplayer.h"
struct BoxContactActor;
struct BoxContactBone;
struct BoxContactMaterial;
struct ContactProjectile;
struct ItemsHandleOwner;
/**
 * @behavior Stores a fixed point 4x4 bone matrix as a table of integer halves followed by a table of fraction halves.
 */
typedef struct BoxContactBone {
    s16 whole[4][4];
    u16 fraction[4][4];
} BoxContactBone;
/**
 * @behavior Views the parts of an actor that box contact tests read, including its scale, transform, bones, bounding box and part mask.
 */
typedef struct BoxContactActor {
    u8 actorKind;
    s8 animation;
    u8 padBeforeKind[0x16];
    s32 *kind;
    u8 padBeforeScale[0x34];
    CVector3 scale;
    u8 padBeforeTransform[0x18];
    f32 transform[4][4];
    u8 padBeforeBones[4];
    struct BoxContactBone *bones;
    u8 reservedBC[8];
    s32 shapeId;
    u8 padBeforeShapeBank[8];
    s32 shapeBank;
    u8 padBeforeBox[0x14];
    Box box;
    u8 padBeforePartMask[0x7C];
    u32 partMask;
    u8 padBeforeWidget[0x58];
    struct ItemsHandleOwner *widget;
} BoxContactActor;
/**
 * @behavior Views a projectile for contact tests, holding its type, position, color, owning actor, remaining ticks and last actor hit.
 */
typedef struct ContactProjectile {
    u8 type;
    u8 padBeforeKind[3];
    u16 kind;
    u8 padBeforePosition[2];
    CVector3 position;
    u8 padBeforeColor[8];
    CVector3 color;
    u8 padBeforeOwner[0x104];
    struct BoxContactActor *owner;
    u8 padBeforeTicks[4];
    s32 ticks;
    u8 padBeforeLastHit[4];
    struct BoxContactActor *lastHit;
    u8 padBeforeContactState[12];
    u16 contactState;
} ContactProjectile;
/**
 * @behavior Describes the surface material a contact ray can strike, with its flags, primary and alternate kind and response factor.
 */
typedef struct BoxContactMaterial {
    u32 flags;
    s8 kind, alternateKind;
    u8 padBeforeResponse[10];
    f32 response;
} BoxContactMaterial;
/**
 * @behavior Describes one collision part with its eight box corners, a sphere radius, flags and the part mask it belongs to.
 */
typedef struct BoxContactTransform {
    CVector3 corners[8];
    f32 radius;
    u8 unusedAfterRadius;
    u8 flags;
    u8 padBeforeMask[6];
    u32 mask;
} BoxContactTransform;
/**
 * @behavior Records one contact result with its surface type, response, hit point, normal, struck actor and the part transform that was hit.
 */
typedef struct BoxContactPolygon {
    s32 type;
    f32 response;
    s32 kind;
    s32 count;
    s32 flags;
    s32 valid;
    CVector3 point;
    u8 padBeforeNormal[0x24];
    CVector3 normal;
    struct BoxContactActor *actor;
    s32 index;
    BoxContactTransform transform;
    f32 t;
    CVector3 hit;
} BoxContactPolygon;
/**
 * @behavior Heads the part list of an animated shape with the byte stride of each part and the part count, followed by the part records.
 */
typedef struct BoxContactPartTable {
    s32 stride;
    s32 count;
    u8 records[0]; /* Variable-stride transform records follow the two-word header. */
} BoxContactPartTable;
/**
 * @behavior Holds a contact ray with its start, end, direction, bounds and slack, plus the nearest polygon hit found so far.
 */
typedef struct BoxContactRay {
    struct ContactProjectile *projectile;
    u8 padBeforeMaterial[0x3C];
    struct BoxContactMaterial *material;
    CVector3 start, end, direction;
    u8 padBeforeSlack[0x18];
    f32 slack;
    Box bounds;
    u8 padBeforeNearest[0x14];
    BoxContactPolygon nearest;
} BoxContactRay;
/**
 * @behavior Selects the visual effect spawned on contact with a kind, flags, a mode and a red, green and blue tint.
 */
typedef struct ContactEffectStyle {
    s16 kind, flags;
    s8 mode, red, green, blue;
} __attribute__((aligned(4))) ContactEffectStyle;
#endif
