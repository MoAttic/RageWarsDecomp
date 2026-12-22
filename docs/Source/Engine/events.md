<!-- cakeunbake:generated, do not edit by hand -->

[Prev](early_math_literals.md) | [Up](../../Home.md) | [Next](gdynlight.md)

# events

Source: `Include/Engine/events.h`, `Source/Engine/events.c`

## Data

### struct Extra

```c
struct Extra
```

No docblock yet.

### struct Shield

```c
struct Shield
```

No docblock yet.

### struct Target

```c
struct Target
```

No docblock yet.

### struct ActorEventsComputeDamageScale

```c
struct ActorEventsComputeDamageScale
```

No docblock yet.

### struct NodeEventsStartCameraFadeAtPoint

```c
struct NodeEventsStartCameraFadeAtPoint
```

No docblock yet.

### struct ActorEventBitWord

```c
struct ActorEventBitWord
```

No docblock yet.

### struct TripleEventsFireWithinHeightRange

```c
struct TripleEventsFireWithinHeightRange
```

No docblock yet.

### struct CameraEventsSpawnAttachedEffect

```c
struct CameraEventsSpawnAttachedEffect
```

No docblock yet.

### struct EffectSpawnSourceView

```c
struct EffectSpawnSourceView
```

No docblock yet.

### struct Spawn

```c
struct Spawn
```

No docblock yet.

### struct EffectSpawnModeView

```c
struct EffectSpawnModeView
```

No docblock yet.

### struct Shared_DamageParameters

```c
struct Shared_DamageParameters
```

No docblock yet.

### struct EventCallbackEntry

```c
struct EventCallbackEntry
```

No docblock yet.

### struct ClipEventTargetView

```c
struct ClipEventTargetView
```

No docblock yet.

### struct ActorEventsSpawnRiderImpactEffect

```c
struct ActorEventsSpawnRiderImpactEffect
```

No docblock yet.

### struct Carrier

```c
struct Carrier
```

No docblock yet.

### struct Vec4s

```c
struct Vec4s
```

No docblock yet.

### struct s_CEventValueFormat7a

```c
struct s_CEventValueFormat7a
```

No docblock yet.

### struct ContactNode

```c
struct ContactNode
```

No docblock yet.

### struct DamageDefinition

```c
struct DamageDefinition
```

No docblock yet.

### struct DamageActor

```c
struct DamageActor
```

No docblock yet.

### struct ReactionDisplay

```c
struct ReactionDisplay
```

No docblock yet.

### struct ReactionPlayer

```c
struct ReactionPlayer
```

No docblock yet.

### struct ReactionActor

```c
struct ReactionActor
```

No docblock yet.

### struct ReactionShield

```c
struct ReactionShield
```

No docblock yet.

### struct PushStrength

```c
struct PushStrength
```

No docblock yet.

### struct PushScale

```c
struct PushScale
```

No docblock yet.

## Functions

### dispatchEffect

```c
static inline void dispatchEffect(void *object, void *source, s32 effect, CVector3 position, ContactEffectStyle style);
```

No docblock yet.

### Events_DeliverContactEffect

```c
void Events_DeliverContactEffect(void *target, void *source, s32 effect, s32 contactArg, CVector3 position, ContactEffectStyle style);
```

No docblock yet.

### canDamage

```c
static inline s32 canDamage(DamageActor *source, DamageActor *actor);
```

No docblock yet.

### Events_CanDamageActor

```c
s32 Events_CanDamageActor(DamageActor *source, DamageActor *target);
```

No docblock yet.

### isReflectShield

```c
static inline s32 isReflectShield(ReactionShield *shield);
```

No docblock yet.

### applyShieldReaction

```c
static inline void applyShieldReaction(ReactionActor *target, ReactionPlayer *player, CVector3 position, CVector3 impulse, s32 effectKind);
```

No docblock yet.

### Events_ApplyDamageReaction

```c
void Events_ApplyDamageReaction(void *sourceObject, char *targetObject, s32 absorbImpulse, CVector3 position, CVector3 impulse, s32 applyTurn, ReactionShield *shield, u32 hitFlags);
```

No docblock yet.

### storeActorHealth

```c
static inline void storeActorHealth(Shared_ReactionActor *actor, s32 value);
```

No docblock yet.

### storePlayerHealth

```c
static inline void storePlayerHealth(Shared_ReactionPlayer *player, s32 value);
```

No docblock yet.

### buildDamage

```c
static inline void buildDamage(CDamageInfo *event, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield);
```

No docblock yet.

### reflectedProjectile

```c
static inline void reflectedProjectile(Shared_ReactionPlayer *player, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield);
```

No docblock yet.

### reflectedActor

```c
static inline void reflectedActor(Shared_ReactionPlayer *player, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield);
```

No docblock yet.

### adjustHit

```c
static inline s32 adjustHit(Shared_ReactionActor *target, CVector3 *position);
```

No docblock yet.

### hitSize

```c
static inline f32 hitSize(Shared_ReactionActor *target);
```

No docblock yet.

### hitImpulse

```c
static inline void hitImpulse(Shared_ReactionActor *source, Shared_ReactionActor *target, Shared_DamageParameters copied, CVector3 *out);
```

No docblock yet.

### scaleHit

```c
static inline f32 scaleHit(Shared_ReactionActor *self, Shared_ReactionActor *target, CVector3 position, f32 radius, s32 falloff, s32 flags, Shield **found);
```

No docblock yet.

### Events_ApplyDamageEvent

```c
void Events_ApplyDamageEvent(Shared_ReactionActor *source, Shared_ReactionActor *target, s32 kind, CVector3 position, Shared_DamageParameters params, s32 falloff, s32 knockback, s32 flags);
```

No docblock yet.

### Events_DispatchCallback

```c
void Events_DispatchCallback(void *sourceActor, void *targetActor, s32 eventKind, CVector3 eventPosition, ResourceManagerState eventParams);
```

No docblock yet.

### Events_ForwardCallback

```c
void Events_ForwardCallback(void *sourceActor, void *targetActor, s32 eventKind, CVector3 eventPosition, ResourceManagerState eventParams);
```

No docblock yet.

### Events_UpdateNodeAtPosition

```c
void Events_UpdateNodeAtPosition(void *actor, CVector3 input, s32 enableNodeFlag);
```

No docblock yet.

### Events_GetActorSizeScale

```c
f32 Events_GetActorSizeScale(u8 *other);
```

No docblock yet.

### Events_PlayClipEvent

```c
void Events_PlayClipEvent(s32 unusedSource, ClipEventTargetView *targetActor, s32 unusedEventKind, CVector3 soundPosition, Clip clipParams);
```

No docblock yet.

### Events_StopClipEvent

```c
void Events_StopClipEvent(s32 source, s32 target, s32 kind, s32 eventPositionWord, s32 positionYWord, s32 positionZWord, s32 eventParams);
```

No docblock yet.

### Events_SpawnActorEffect

```c
void Events_SpawnActorEffect(void *actor,int target,int kind,Triple input,int event);
```

No docblock yet.

### Events_AdjustWeaponHitPosition

```c
s32 Events_AdjustWeaponHitPosition(LevelActor *levelActor, CVector3 *hitPosition);
```

No docblock yet.

### Events_CanAffectActor

```c
s32 Events_CanAffectActor(LevelActor *actor, LevelActor *target);
```

No docblock yet.

### Events_ComputeRadialImpulse

```c
void Events_ComputeRadialImpulse(struct Player *actor, Player *other, PushStrength strength, PushScale scale, CVector3 *out);
```

No docblock yet.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../Include/Ai/Nav/Patrol/patrol.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [model_tree_region_operations](../../Include/Common/model_tree_region_operations.md), [output](../../Include/Common/output.md), [particle_lighting](../../Include/Common/particle_lighting.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [small_records](../../Include/Common/small_records.md), [vector4f](../../Include/Common/vector4f.md), [rangenode](../../Include/Render/rangenode.md), [contact_effect](../../Include/System/contact_effect.md), [types](../../Include/types.md), [cbarrel](../Ai/cbarrel.md), [gobjinst](Instance/gobjinst.md), [Source/Engine/session](session.md)
- Used By: [nav](../Ai/nav.md), [gobjinst](Instance/gobjinst.md), [instcol](Unicol/instcol.md), [geometry](geometry.md), [particle](particle.md), [playerstate](../Menu/Misc/playerstate.md)
- Related Blobs: none
