#ifndef COMMON_AIPROFILE_H
#define COMMON_AIPROFILE_H
#include "Ai/ai_shared_symbols.h"
#include "types.h"
#include "Common/small_records.h"
#include "Common/player_score_table.h"
#include "Menu/option_and_text_layer_views.h"
struct AiProfile;
struct GameplayCamera;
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
#include "Common/model_instance.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/level_actor.h"
#include "Common/hud_effects.h"
#include "onscrn.h"
#include "Ai/Player/player_buildplayerviewtransform.h"
#include "Ai/Player/player_placeplayerforround.h"
#include "Engine/gdynlight.h"
struct Player;
struct RangeNode;
/**
 * @behavior Reset record of the HUD effect block inside the player record. Holds slot, owner, state, scale, frame, angle, phase, mode, position, flags and count.
 */
typedef struct PlayerHudEffect {
    s32 slot; /* 0x00 */
    s32 owner;
    s32 state;
    u8 padC[0x84];
    f32 scaleX; /* 0x90 */
    f32 scaleY;
    f32 scaleZ;
    s32 frame;
    f32 angle;
    s32 phase;
    s32 mode;
    f32 positionX;
    f32 positionY;
    s32 flags;
    s32 count;
} PlayerHudEffect;


struct CDLight_t;
/**
 * @behavior Saved profile of one player. Holds round totals and counts, control settings, character, name, round flags, team and difficulty.
 */
typedef struct AiProfile {
    s16 roundTotals[6]; /* +0x00: round-reset totals */
    s16 roundCounts[4][8]; /* +0x0C */
    u8 pad4C[0x78 - 0x4C];
    u8 loadFlagFirst; /* +0x78: together with loadFlagSecond, selects navigation reset */
    u8 yawSensitivity; /* 0x79: Player_UpdateViewAngles */
    u8 sensitivity; /* 0x7A: ContPad_BuildControllerState */
    s8 controlMode; /* 0x7B */
    u8 remap; /* 0x7C */
    u8 pitchMode; /* 0x7D */
    u8 pad7E[2];
    s8 character; /* 0x80 */
    s8 variant; /* 0x81: Geometry_DrawCharacterEffectParts */
    u8 weaponWheelMode; /* 0x82: weapon wheel input mode */
    u8 menuSelection; /* +0x83: profile controller selection */
    char name[9]; /* +0x84: source-effect owner display name (unsure: one lane read 10 bytes, which overlaps roundFlags) */
    u8 roundFlags[2]; /* 0x8D: cleared on round reset; [1] is also the round-ended flag */
    u8 bonus; /* 0x8F: Geometry_DrawCharacterEffectParts, Player_UpdateRunEndPlayer */
    union { s8 state90; u8 assigned; }; /* 0x90: frag tag assigned flag */
    u8 sessionApplied; /* 0x91: profile unlocks applied this session; also the level-load navigation reset flag */
    u8 team; /* 0x92: Target_UpdateTargetSelection (team play) */
    u8 difficulty; /* 0x93 */
    u8 enabled; /* 0x94: Geometry_DrawCharacterEffectParts */
} AiProfile;


/**
 * @behavior Load state of a resource. Holds the handle and two bookkeeping words that are cleared together on release.
 */
typedef struct ResourceLoadState {
    s32 handle;
    s32 state4;
    s32 state8;
} ResourceLoadState;

/**
 * @behavior Runtime record of one player. Holds actor parts, position, orientation, movement and weapon flags, controller state, profile links and HUD data.
 */
struct Player {
    union {
        LevelActor actorParts[2]; /* +0x000, +0x2E8 */
        struct {
    u8 kind; /* 0x0 */
    u8 pad1[2];
    u8 playerId; /* 0x3 */
    u8 pad4[4];
    CVector3 pos; /* 0x8 */
    struct Shared_Model * model14; /* +0x14 */
    void * definition; /* 0x18 */
    s32 actorMotionWords[3]; /* +0x1C */
    u8 pad28[0x10];
    s32 movementFlags; /* +0x38 */
    u8 reservedBytes3C[0x4];
    f32 emitterFloat; /* +0x40 */
    u8 reservedBytes44[0xC];
    CVector3 scale; /* 0x50 */
    CQuatern orientation; /* 0x5C */
    f32 heading; /* 0x6C */
    u8 pad70[0x4];
    f32 matrix[16]; /* 0x74 */
    u8 padB4[0x30];
    u16 objectId; /* 0xE4 */
    u8 padE6[0x1A];
    s32 weaponFlags; /* 0x100 */
    f32 idleTime; /* +0x104 */
    s16 anim; /* +0x108 */
    u8 reservedBytes10A[0x4];
    s8 animationDone; /* 0x10E */
    u8 reservedBytes10F[0x1D];
    struct Player *projectileOwner; /* 0x12C: the player that fired a projectile actor */
    u8 reservedBytes130[0x40];
    s32 motionState; /* +0x170: controller state; actorParts[0] owns its fields; its first byte is the target probe state */
    s32 actorHealth; /* +0x174: remaining health, 8 fractional bits */
    u8 reservedBytes178[0x60];
    struct Player *linkedPlayer; /* +0x1D8: the player a damage source actor links to */
    u8 reservedBytes1DC[0x104];
    u8 pad2E0[8];
    struct ObjectSceneChangeInstanceModel weaponModel; /* 0x2E8 */
    u8 reservedBytes3CE[0x8A];
    s32 weaponSelectionContext; /* +0x458 */
    s32 mirroredHealth; /* +0x45C */
    u8 reservedBytes460[0x24];
    struct AiBehaviourTable *weaponAnimationTable; /* 0x484 */
    u8 reservedBytes488[0x4];
    s8 state48C; /* +0x48C */
    u8 reservedBytes48D[0x33];
    void * self; /* +0x4C0 */
    u8 reservedBytes4C4[0x5F];
    s8 busy; /* +0x523 */
    u8 reservedBytes524[0x54];
    s32 weaponAnimationCount; /* 0x578 */
    f32 weaponSpinStep; /* 0x57C: weapon state +0x124 */
    f32 weaponSpin; /* 0x580: weapon state +0x128 */
    u8 pad584[0xC];
    s32 weaponReset; /* 0x590: weapon state +0x138 */
    s32 gear; /* 0x594 */
    u8 pad598[4];
    s32 effectResetFlag; /* +0x59C: owned effect completion requests a reset */
    f32 charge; /* +0x5A0 */
    s32 ammoRewardType; /* +0x5A4: ammo granted when the owned effect finishes */
    s32 ammoRewardAmount; /* +0x5A8 */
    u8 pad5AC[0x24];
        };
    };
    s32 actorState; /* +0x5D0 */
    s32 slot; /* 0x5D4 */
    union { struct AiProfile * profile; struct Controls * controls; struct Ctrl * ctrl; struct Shared_Profile * profile5D8; struct Profile * profile5D8B; struct Record * record; struct Settings * settings; struct PlayerOptions * options; struct Shared_PlayerSettingsRecord * settingsRecord; }; /* 0x5D8 */
    union { struct GameplayCamera *camera; void * entity; struct Shared_Hud * hud5DC; void * messageCamera; struct MatrixF * transformOwner; char * messages; struct Rider * rider; char * storage; void * view; struct PlayerCamera * view5DC; }; /* 0x5DC: the camera following this player */
    s32 state; /* 0x5E0 */
    s32 health; /* 0x5E4 */
    u16 healthFraction; /* +0x5E8 */
    s16 respawnHealth; /* +0x5EA: sequence-actor state */
    s32 model; /* 0x5EC: Player_UpdateRunEndPlayer passes it to Player_PlacePlayerAtSpawnPoint */
    s32 saveCheckpointId; /* +0x5F0: checkpoint id recorded by a saving surface; cleared on pool initialization */
    union { s16 ammo[7]; u16 bonusCount[7]; }; /* 0x5F4: ammo per weapon; pickups add to the first three as unsigned bonus counts */
    union { s8 actions[22][2]; Shared_Slot weaponSlots[22]; }; /* +0x602 */
    s16 selectedAction; /* 0x62E */
    s16 queuedAction; /* 0x630 */
    s16 lastAction; /* 0x632 */
    u8 pad634[4];
    u32 trackEventBits; /* +0x638: Menu_TriggerTrackEvent bit set; Player_ResetPlayerForRound zeroes it */
    s32 roundStateB; /* 0x63C */
    s32 roundStateC; /* 0x640 */
    union {
        u8 eventCounters[2][6]; /* +0x644, +0x64A: round-reset counters */
        struct { u8 itemFlags[9]; u8 itemCount64D; u8 itemCount64E; }; /* +0x644: multiplayer item availability flags and the two item counts */
    };
    s16 pose; /* 0x650 */
    s16 previous; /* +0x652 */
    s16 prevState; /* +0x654 */
    union { f32 poseTimer; s32 poseStride; }; /* 0x658: the controller reset clears it as a word */
    s32 savedStateTimer; /* +0x65C */
    s32 flags660; /* 0x660 */
    s32 sequenceFlags; /* +0x664: motion-transition and short-sequence gates */
    s32 reservedWord668; /* +0x668: cleared when the controller initializes */
    f32 movementTimeScale; /* +0x66C: frame time scaled by cameraScale */
    f32 damageCooldown; /* 0x670 */
    f32 europeanEffectTimer; /* 0x674: Pickup_ApplyEuropeanExtendedPowerup, powerup 1801 */
    f32 rangeTimer; /* 0x678: Player_UpdatePlayerEffectLights */
    struct CDLight_t *rangeNodes[3]; /* 0x67C: created by Gdynlight_AllocateLightNode */
    u8 tuning[16]; /* 0x688 */
    union { void *weaponAnimation; struct Controller * controller698; char * emitter; char * title; s32 menuValue; }; /* 0x698 */
    f32 steer; /* 0x69C */
    f32 pitch; /* 0x6A0 */
    f32 strafe; /* 0x6A4 */
    f32 forward; /* 0x6A8 */
    s32 inputFlags; /* 0x6AC */
    s32 actionFlags; /* 0x6B0 */
    s32 buttonHistory[2]; /* +0x6B4: history words of the controller input */
    s32 buttonState; /* +0x6BC: button state word of the controller input */
    f32 stick; /* 0x6C0 */
    f32 lateralSpeed; /* +0x6C4: leap direction and landing damping */
    union { f32 landing; f32 cameraBobSpeed; }; /* 0x6C8 */
    union { s32 landingLateral; f32 lastVelY; }; /* 0x6CC */
    s32 active; /* 0x6D0 */
    union { s32 activeElapsed; f32 forwardBoostSpeed; };
    union { s32 activeBlend; f32 boostStrength; };
    union { s32 activeResidual; f32 boostCooldown; };
    f32 movementScale; /* 0x6E0 */
    f32 jumpDelay; /* +0x6E4: grounded jump delay */
    CVector3 previousPosition; /* 0x6E8 */
    union { f32 heightDelta; s32 heightDeltaWord; }; /* 0x6F4: the controller reset clears it as a word */
    CVector3 previousTarget; /* 0x6F8 */
    f32 rideLiftTimer; /* +0x704: counts down while a mount lifts the rider */
    f32 pitchBias;
    f32 pitchBlendStart;
    f32 pitchBlendTarget;
    f32 pitchBlendProgress;
    f32 crouchDepth; /* 0x718 */
    s32 forceCrouch; /* 0x71C */
    f32 eyeOffset; /* 0x720 */
    f32 pitchOffset; /* 0x724 */
    f32 kickYaw; /* 0x728: Player_BuildPlayerViewTransform adds it to the heading */
    f32 lean; /* 0x72C: kick roll */
    f32 sway[3]; /* 0x730: pitch, yaw, roll sway angles */
    f32 sideOffset; /* 0x73C: weapon side offset (x) */
    f32 baseHeight; /* 0x740 */
    f32 forwardOffset; /* 0x744: weapon forward offset (z) */
    union { CVector3 velocity; Triple velocityWords; }; /* 0x748: the controller reset clears it as words */
    f32 velocityScale; /* 0x754 */
    union { s32 state758; f32 bobStrength; };
    union { s32 state75C; f32 bobSpeed; };
    CQuatern cameraOrientation; /* +0x760: copied from the following camera at HUD initialization */
    s16 weapon; /* 0x770 */
    CVector3 requestedPosition; /* 0x774 */
    union { f32 cameraOffset; s32 cameraOffsetWord; }; /* 0x780: the controller reset clears it as a word */
    f32 cameraScale; /* 0x784 */
    s32 controllerMode; /* 0x788 */
    f32 controllerTimer; /* 0x78C */
    s32 reservedWord790; /* +0x790: cleared when the controller initializes */
    void *controllerOwner; /* +0x794: controlled-actor owner */
    s32 aimModelResource; /* +0x798: crosshair icon id of the aim point, -1 for none */
    union { CVector3 crosshairPosition; Triple crosshairPositionWords; }; /* +0x79C: sprung crosshair position */
    union { CVector3 crosshairVelocity; Triple crosshairVelocityWords; }; /* +0x7A8: spring velocity of the crosshair */
    struct LevelActor *candidateTarget; /* +0x7B4: actor under the crosshair, waiting to take the lock */
    s32 lockedAimModelResource; /* +0x7B8: crosshair icon id of the lock marker, -1 for none */
    union { s32 cinemaTimer; f32 timer; }; /* 0x7BC */
    CVector3 aimSpringPosition; /* +0x7C0: sprung position that follows the target */
    CVector3 aimSpringVelocity; /* +0x7CC: spring velocity of aimSpringPosition */
    CQuatern aimRotation; /* +0x7D8: aim rotation toward the target, identity after a controller reset */
    s32 chargeEnabled; /* 0x7E8: ContPad_BuildControllerState */
    f32 chargeBlend; /* 0x7EC */
    f32 chargeBlendTarget; /* 0x7F0: charge effect blend target */
    union { s32 modelState; f32 travelElapsed; }; /* +0x7F4: model-effect state or travel timer */
    f32 modelDistance; /* +0x7F8: horizontal angle of model-effect displacement */
    void *effectModel; /* +0x7FC: model entry returned for the effect */
    CVector3 effectPosition; /* +0x800: model-effect origin */
    union { s32 controllerEnabled; struct Mount * mount; }; /* 0x80C */
    s32 kind810; /* +0x810 */
    Triple offset; /* +0x814 */
    u8 reservedBytes820[0x18];
    f32 rideWaveTime; /* +0x838: time driving the sway wave of a ride */
    f32 rideBumpDistance; /* +0x83C: distance ridden since the last bump */
    union { f32 recoveryTime; s32 surfaced; s32 effectTimer; }; /* +0x840: Playerai_ApplyDamageOverTime tick accumulator */
    u8 pad844[4];
    s32 collisionState; /* +0x848: landing / damage reaction state */
    s32 periodicTick; /* +0x84C */
    s32 shortSequenceState; /* +0x850: gates the short round-end sequence */
    f32 effectCountdown; /* +0x854 */
    s32 alternateDialogFlag; /* +0x858: set by the player menu to open the alternate dialog */
    s32 playerStateDirty; /* +0x85C: menu controller-profile state needs refresh */
    f32 roundEndWait; /* +0x860: elapsed round-end wait */
    s32 reservedWord864; /* +0x864: cleared at spawn */
    s32 reservedWord868; /* +0x868: cleared at spawn */
    s32 animation; /* 0x86C */
    s32 secondEffectId; /* 0x870 */
    u8 pad874[4];
    union { PlayerHudEffect hud; Shared_Effect effect; }; /* 0x878 */
    u8 pad934[4];
    s32 weaponBusy; /* 0x938 */
    u8 pad93C[0x37C];
    s32 weaponLocked; /* 0xCB8 */
    u8 padCBC[4];
    s32 pendingWeapon; /* 0xCC0: weapon to switch to (Player_AddAmmo_PickupApplyspecialpickup, Pickup_HandlePowerWeaponPickup) */
    u8 reservedBytesCC4[0x8];
    s32 teamWheel; /* +0xCCC */
    u8 reservedBytesCD0[0x70];
    CItemMenu itemMenu; /* +0xD40 */
    struct COverlay hudMovers[15]; /* +0xE2C: round-reset HUD widgets */
    s32 deathCount; /* 0x11B0 */
    s32 locked; /* 0x11B4 */
    s32 lockState; /* 0x11B8 */
    void *firstHandle; /* 0x11BC */
    void *secondHandle; /* 0x11C0 */
    union { s32 killCount; f32 soundTime; }; /* 0x11C4 */
    u8 pad11C8[4];
    s32 scoreSpriteFrame; /* +0x11CC: animation frame of the score sprite */
    s32 captureIconFrame; /* +0x11D0: animation frame of the capture icon */
    s32 fragTagIconFrame; /* +0x11D4: animation frame of the frag tag icon */
    f32 cooldown; /* 0x11D8 */
    union { f32 impulse; f32 bonusDuration; }; /* +0x11DC: accumulated impulse; a pickup reaction lengthens it */
    f32 timeScale; /* +0x11E0 */
    f32 pending; /* 0x11E4 */
    struct LevelActor *carriedActor; /* +0x11E8: actor the player carries, released on respawn */
    f32 glow; /* 0x11EC: Geometry_DrawCharacterEffectParts */
    s32 weaponDraftHold; /* +0x11F0: cleared when the requested weapon changes */
    f32 fireSpin; /* 0x11F4 */
    s32 fireFrame; /* 0x11F8 */
    union { f32 zoom; s32 idleAnimationState; }; /* +0x11FC */
    CVector3 aimPosition; /* 0x1200 */
    union { s32 zoomMode; s32 forceMarkerModelSelector; }; /* 0x120C */
    s32 overlay; /* 0x1210 */
    s32 overlayState; /* 0x1214 */
    s32 damageToggle; /* +0x1218: flips on every hit the player lands */
    s32 projectileBase; /* +0x121C: ammo-drop definition group */
    s32 projectileIndex; /* +0x1220: alternating ammo-drop slot */
    void *projectiles[2]; /* +0x1224: Pickup_DispatchHandler clears lock-on targets */
    union { s32 reactionFlags; u32 flags; }; /* 0x122C */
    f32 fxTime; /* +0x1230: time left of the pickup flash, cleared on death */
    f32 fxSpeed; /* +0x1234: speed of the pickup flash, cleared on death */
    s32 fxStage; /* +0x1238: flash stage, -1 for none */
    u8 color[3]; /* 0x123C: Player_DrawPlayerBodyAndWeapon */
    union { f32 opacity; f32 fxLevel; }; /* 0x1240 */
    f32 rightAxisValue; /* +0x1244 */
    Timer damageTimers[5]; /* +0x1248: damage over time effects */
    f32 reserve; /* +0x12C0: reserve depleted before damage dispatch */
    struct Player *lastCountRuleVictim; /* +0x12C4: last victim scored under frag tag */
    struct Player *lastSquadVictim; /* +0x12C8: last victim under capture the flag */
    struct Player *killHistory[8]; /* +0x12CC: ring of recent victims */
    struct Player *partner; /* 0x12EC: player that last killed this one; Player_FormatPlayerPartnerStatus reads it */
    u32 partnerStatus; /* 0x12F0: localized partner-status selector */
    s32 killHistoryTimers[8]; /* +0x12F4: display alpha of each kill history entry */
    s32 killNameWidths[8]; /* +0x1314: drawn width of each name in the kill ticker */
    s32 killHistoryOldest; /* +0x1334: oldest entry of the kill history still shown */
    s32 killHistoryIndex; /* +0x1338: newest entry of the kill history */
    s32 countdown; /* 0x133C: Player_UpdateRunEndPlayer */
    s32 resetState; /* 0x1340 */
    u8 messageHistory[5][0x15]; /* +0x1344: circular message text buffers */
    s32 messageIndex; /* +0x13B0: circular message slot */
    union { void *animationTable; struct Mode * actionDefinitions; struct Shared_StateInfo * states; struct StateInfo * states13B4; }; /* 0x13B4 */
    s32 weaponChanged; /* +0x13B8: Weaponai_ApplyWeaponSwitch */
    s32 secondaryChanged; /* +0x13BC */
    s32 specialChanged; /* +0x13C0 */
    u8 specialState; /* +0x13C4 */
    s32 overkill; /* 0x13C8: Player_ApplyPlayerDamage, Player_DrawPlayerBodyAndWeapon */
    u8 pad13CC[8];
    union { s32 toggle; s32 toggleState; }; /* 0x13D4 */
    union { void *reactionOwner; struct Held * held; }; /* 0x13D8 */
    s32 reservedWord13DC; /* +0x13DC: cleared on respawn */
    union { struct Player *effectSource; s32 pickupExpiryKind; }; /* +0x13E0: Player_StartSourceEffect; a special pickup clears the expiry kind */
    s32 attachedSpecialEffectCount; /* +0x13E4: limited type 298/306 contact attachment */
    union { s32 scoreResetFlag; s32 messageIndex13E8; }; /* 0x13E8 */
    u8 effectPayload[100]; /* +0x13EC: formatted source-effect message */
    s32 computer; /* 0x1450 */
    struct AiController * controller; /* 0x1454 */
    CVector3 aimPoint; /* +0x1458 */
    CVector3 aimPoint2; /* +0x1464 */
    CVector3 aimNormal; /* +0x1470 */
    void *aimTarget; /* +0x147C */
    Matrix beams[2]; /* +0x1480 */
    Matrix lasers[2]; /* +0x1500 */
    Matrix dots[2]; /* +0x1580 */
    f32 transform1600[16]; /* +0x1600 */
    UnitMtx aimMarkers[2]; /* +0x1640: aim marker or view matrix of each display buffer */
    f32 turnAccumulator; /* +0x16C0 */
    CVector3 resetPosition; /* +0x16C4 */
    s32 transitionParameter; /* +0x16D0: parameter carried into the transition state */
    s32 pickupEffectToggle; /* +0x16D4: Pickup_ToggleEffectAndFlash */
    u16 pendingBonus; /* +0x16D8 */
    u8 pad16DC[4];
    struct Player *next; /* +0x16E0: g_transientPlayerList link */
    u8 pad16E4[4]; /* Allocation stride: 0x16E8. */
};



typedef struct Player Player;

extern struct Player *g_playerSequenceActor;



#include "Common/screenmessagesubstitution.h"





struct CollisionQuery;
typedef struct CollisionQuery CollisionQuery;





/**
 * @behavior Camera text message node in a doubly linked pool. Holds timing, alpha, kind, text pointer, position and scale.
 */
typedef struct CCameraText_t {
    struct CCameraText_t *prev; /* 0x00 */
    struct CCameraText_t *next; /* 0x04: traversal from the message pool head */
    f32 m_Time; /* 0x08 */
    f32 m_DisplayTime;
    f32 alpha;
    s32 kind;
    s32 m_nAlpha;
    s32 target;
    s32 forceScaledText; /* 0x20: flagged posts force the scaled-text draw branch. */
    u8 *text;
    f32 m_ModeTime;
    /* 0x2C: reset on posting; five-region census: four zero-store writer sites per region, no message-pointer read. */
    s32 postResetWord;
    f32 x;
    f32 y;
    f32 m_XScale;
    f32 m_YScale;
} CCameraText_t;




struct Body;
struct Character;
struct Controller;
struct Controls;
struct Ctrl;
struct Held;
struct Mode;
struct Model;
struct Mount;
struct Profile;
struct PlayerOptions;
struct Record;
struct Rider;
struct Settings;
struct Shared_PlayerSettingsRecord;
struct Shared_Body;
struct Shared_Hud;
struct Shared_Model;
struct Shared_Profile;
struct Shared_StateInfo;
struct Shared_Voice;
struct StateInfo;
struct TeamInfo;
struct PlayerCamera;


extern int g_fragTagModelId;


typedef struct CCameraText_t CCameraText;









struct ModelBlend;
/**
 * @behavior Model blend record of an actor. Holds the kind, model index, blend target, effect offset, collision flags and options, material flags and height.
 */
struct ModelBlend {
    s32 kind; /* 0x00 */
    s32 flags; /* 0x04 */
    u8 reservedBytes8[0x10];
    s32 modelId; /* +0x18: frag tag health base */
    u8 reservedBytes1C[4];
    f32 scalar; /* 0x20: scalar the surface key returns */
    u8 padBeforeModelIndex[4];
    s16 modelIndex; /* +0x28: kind-3 actor definition selects a model */
    u8 pad2A[2];
    f32 blend; /* 0x2C: model-specific player interpolation target */
    f32 speedFactor; /* 0x30: factor Player_UpdateMovementSpeedFactor multiplies into the player's camera scale */
    CVector3 effectOffset; /* 0x34 */
    u8 pad40[4];
    s32 collisionFlags; /* 0x44: model collision eligibility */
    char pad48[4];
    u32 collisionOptions; /* 0x4C */
    char pad50[2];
    u16 materialFlags; /* 0x52 */
    char pad54[4];
    u8 byte58; /* model byte queried by Region_GetModelBlendByte58 */
    u8 byte59; /* model byte queried by Region_GetModelBlendByte59 */
    u8 reservedBytes5A[3];
    u8 currentStrength; /* 0x5D: push strength of the surface current */
    u8 unusedAfterCurrentStrength;
    s8 currentX; /* 0x5F: push direction of the surface current */
    s8 currentY;
    s8 currentZ;
    u8 reservedBytes62[0x92];
    f32 height; /* 0xF4 */
    f32 kind11InactiveHeight; /* 0xF8: InstHdr_GetInactiveActorHeight returns it for kind 11 */
    CVector3 initialScale; /* 0xFC: scale the owning actor takes when it starts */
};













struct ModelBlend;
typedef struct ModelBlend ModelBlend;







struct AnimationEventHeader;
/**
 * @behavior Header of the event section of an animation resource. Holds the event count at offset 0x4, and the event entries start eight bytes in.
 */
struct AnimationEventHeader {
    s32 leadingWord; /* 0x0: not read by the animation code */
    s32 eventCount; /* 0x4 */
};








extern int g_characterModelIds[];





struct CollisionQuery;
/**
 * @behavior Collision query record made of seven 32 bit words.
 */
struct CollisionQuery {
    s32 w[7];
};


#endif
