#ifndef TYPES_H
#define TYPES_H

struct IntrusiveList;
/* Highest bit of a 32-bit word. */
#define SIGN_BIT_32 0x80000000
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
#include <../Sdk/Include/Pr/sched.h>

#ifndef offsetof
#define offsetof(type, member) ((u32) &((type *) 0)->member)
#endif

/* Smallest s32 as an unsigned bit pattern: the quotient that signals INT_MIN / -1 overflow. */
#define S32_MIN_BITS 0x80000000

struct ControllerProfile;











typedef struct IntrusiveList IntrusiveList;

/**
 * A doubly linked list threaded through its nodes: head and tail are the end nodes, prevOffset and nextOffset are the byte offsets of the previous and next links inside each node, and count is the number of nodes.
 * @behavior A list of nodes that carry their own links, where the offsets say where the links sit inside each node.
 */
struct IntrusiveList {
    void *head;
    void *tail;
    s32 prevOffset;
    s32 nextOffset;
    s32 count;
};

struct IntrusiveList;

extern s32 Libsn_ReadPortWord(s32 portAddress);

extern void Scaled_ResetBehaviorState(void *object);

struct CloseAttackBrain;

extern s32 Nav_SelectCloseAttackPickupGoal(struct CloseAttackBrain *closeAttackBrain);

extern s32 Nav_SelectChaseObjectGoal(void *actor);

struct AiController;

extern s32 Nav_SelectStationaryObjectGoal(struct AiController *controller);

struct RouteChaseActor;
extern void Nav_ResetPatrolRouteSelection(struct RouteChaseActor *actor);

extern void Nav_SelectFlaggedRoamingGoal(void *actor);

struct AimPlayer;

extern void Playerai_DispatchWeaponFireEffect(struct AimPlayer *aimPlayer, s32 effect);

extern s32 Player_HasAmmoForMode(void *, s32);

extern void Playerai_StopSecondaryAttachedSound(void *player);

struct LevelActor;

extern void Player_ZeroBodyVelocity(void *unusedContext, struct LevelActor *actor);

extern void Player_UpdateJumpAirMotion(void *player, void *body);

extern void Player_BeginLateralLeap(void *movementState, void *actorMotion);

extern void Player_AbsorbImpact(void *player, struct LevelActor *actor);

extern void Player_DampMotion(void *actorState, void *levelActor);

extern void Player_ResetMovementInput(void *motionPlayerState, struct LevelActor *actor);

extern void Player_ResetObjectVelocity(void *ownerActor, void *object);

extern void Player_InitializeProfileSlot(s32 profileIndex);





extern s32 Gobjinst_RequestAnimationIndex(void *levelActor, s32 animationIndex, s32 allowDuringBlend);

extern s32 Cache_EvictResource(s32 cacheContext, s32 evictionMode, s32 keep_recent);

extern void *Cache_AllocateHeapWithEviction(s32 unusedCache, u32 byteCount, s32 allocatorSelection, u32 evictionFlags);

extern void Cache_ClearResourceSlotProtection(s32, s32);

extern void List_DropIntrusiveHead(struct IntrusiveList *list);







extern int Control_IsLeftPressed(struct ControllerProfile *object);

extern int Control_IsRightPressed(struct ControllerProfile *object);

extern s32 Control_AcquireControllerLock(s32 block);

extern int Control_IsControllerPakEnabled(int controllerPort);

struct CDLight_t;
extern void Gdynlight_ReleaseLight(void *a, struct CDLight_t *b);

extern void Graphu64_WrapPeriodicValue(f32 *value);

extern void Graphu64_NormalizeQuaternion(f32 *rotation);

extern f32 Graphu64_RandomFloat(f32 range);

extern f32 Graphu64_ArcCos(f32 cosineValue);

extern f32 Graphu64_IntegrateBoundedValue(f32 value, f32 velocity, f32 limit);

extern f32 Graphu64_DecayToZero(f32 value, f32 rate);

extern f32 Graphu64_RandomBetween(f32 shakeMin, f32 shakeMax);

extern void Gregion_DesaturateColor(u8 amount, u8 r, u8 g, u8 b, u8 *outR, u8 *outG, u8 *outB);

extern void Map_ResetFramePool(void *batch);

struct Shared_Particle;
extern int Particle_HasSurfaceFlag(struct Shared_Particle *particle);

struct SoundParticle;
extern void Particle_StopSound(void *a);

extern void Rumble_RecycleFinishedEffectNodes(void *pool);

struct Shared_World;
struct CVector3_t;
struct Node75;
extern struct Node75 *Scene_FindFloorPolygon(struct Shared_World *, struct CVector3_t *);

struct Shared_World;
extern struct Node75 *Scene_GetModelSectionTwoRecord(struct Shared_World *world, s32 modelId);

extern void Sched_HandleRspCompletion(void *object);


extern void __scAppendList(OSSched *scheduler, void *task);

extern void __scYield(void *scheduler);

extern int SetN64_CompareByteStrings(u8 *a, u8 *b);

struct GameSession;

extern void SetN64_SetTransitionTarget(struct GameSession *object, int value);

extern void SetN64_ResetPlayerItems(s32 sessionAddress, s32 selectionKey);

extern void SetN64_InitializeFrontendScreenState(struct GameSession *gameSession);

extern s32 DispatchElementEvent(s32 id, s32 event, s32, s32, s32);

extern s32 SmSmngr_DispatchPrimaryScreenEvent(s32 event, s32, s32, s32);

extern f32 XMath_EvaluateSine(f32 angle);

extern void XMath_EvaluateSineCosine(f32 angle, f32 *sinOut, f32 *cosOut);

extern f32 XMath_EvaluateArcTangentTwo(f32 y, f32 x);

extern void XMath_MultiplyMatrices(s32 matrix, s32 leftMatrix, s32 rightMatrix);

extern s32 XMath_AbsoluteInteger(s32 value);

extern void XMath_EvaluateCosine(f32 angle);

extern f32 XMath_EvaluateArcSine(f32 x);


extern void N64Eng_GetScreenSize(int *widthOut, int *heightOut);

extern void Tsmos_SetMenuModelFlag(s32 enabled);
extern int Tsmos_GetMenuModelFlag(void);

extern void OnScreen_DrawTextGlyphs(u8 *text, f32 x, f32 y, f32 width, f32 height, s32 shadow, s32 alpha, s32 language);

extern void OnScreen_GetImageDimensions(s32 resourceId, s32 imageIndex, s32 *widthOut, s32 *heightOut);

extern void OnScreen_SetTextColors(int red, int green, int blue, int shadowRed, int shadowGreen, int shadowBlue);

extern void OnScreen_SetTextScale(float scaleX, float scaleY);

extern s32 Pickup_ApplyAmmo(void *player, void *pickupEntry);

extern s32 Pickup_ApplyLifePoints(void *player, void *pickup);

struct Player;

struct MultiChannelItemEffect;
struct MultiChannelItemEffect;

struct AmmoBundleDefinition;
struct Player;
s32 Pickup_ApplyAmmoBundle(struct Player *player, struct AmmoBundleDefinition *ammoBundle);


#include "Libultra/Audio/seqp.h"


extern void __setUsptFromTempo(void *sequencePlayer, f32 tempo);








extern float Math_Cosf(float x);

extern float Gu_Sinf(float x);

extern unsigned int Control_StopMotorEu(void *motorContext);






typedef struct Block40 Block40;

/**
 * A 40 byte block of raw bytes.
 * @behavior Code that copies or clears 40 bytes at a time treats the span as one value.
 */
struct Block40 {
    u8 bytes[40];
};


struct Block40;

extern unsigned int Control_StartMotorEu(void *motorContext);

typedef struct __OSContRamReadFormat __OSContRamReadFormat;

/**
 * Controller pak read request and reply frame.
 * @behavior A read of the pak memory is sent as this frame with the address, and the reply holds 32 data bytes and their check byte.
 */
struct __OSContRamReadFormat {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u16 address;
    u8 data[32];
    u8 datacrc;
};

struct __OSContRamReadFormat;





struct Triple;


extern u32 Control_StopMotorDe(struct Triple *);

extern u32 Control_StopMotorEuX(struct Triple *);

/**
 * A float range packed as two high halves, passed by value: base bits, then range bits.
 * @behavior A float range is passed by value as two 16 bit halves, the base bits first and then the range bits.
 */
typedef struct PackedFloatRange {
    u16 base;
    u16 range;
} PackedFloatRange;

#define RW_CLAMP(value, low, high) ((value) < (low) ? (low) : (value) > (high) ? (high) : (value))
#define RW_MIN(a, b) ((a) > (b) ? (b) : (a))
#define RW_MIN_F32(a, b) ({ f32 _m = (a); if (!(_m <= (b))) _m = (b); _m; })

#define RW_MIN_LT(a, b) ((a) < (b) ? (a) : (b))
#define RW_MAX_GT(a, b) ((a) > (b) ? (a) : (b))
#define RW_ABS(value) ((value) < 0.0f ? -(value) : (value))
/* pi to six decimals: the spelling some modules folded their angle literals from (3.141593f, not 3.1415927f) */
#define RW_PI_F6 3.141593f

/* Byte distance from the start of a structure to one of its members (the compilers here predate
 * __builtin_offsetof, so the address-of-null form is spelled once, here). */
#define MEMBER_OFFSET(type, member) ((int)((char *)&((type *)0)->member - (char *)0))

/*
 * Menu and overlay tables store a callback as a packed 32-bit word: the low 24 bits of the
 * function's address. PACKED_CALLBACK_LOW names the function and yields that word through the
 * linker symbol addrLow_<function>; PACKED_CALLBACK_HIGH yields the upper half the same way.
 */
#define PACKED_CALLBACK_LOW(fn) ((unsigned int)addrLow_##fn)
#define PACKED_CALLBACK_HIGH(fn) ((unsigned int)addrHigh_##fn)

#define SCREEN_WD g_hudReferenceViewportWidth
#define SCREEN_HT g_hudReferenceViewportHeight

/* Overlay callback tables store a function address with the KSEG0 bit (0x80000000) cleared. */
#define ENCODED_CALLBACK_ADDRESS(function) ((unsigned int)(function) - 0x80000000u)

/* Historical GNU va_arg expansions over a plain byte-pointer cursor. */
#define VA(ap, T) (((T *)(void *)((ap) = (u8 *)((((s32)(ap) + 3) & -4) + 4)))[-1])
#define VA8(ap, T) (((T *)(void *)((ap) = (u8 *)((((s32)(ap) + 7) & -8) + 8)))[-1])

#endif
