<!-- cakeunbake:generated, do not edit by hand -->

[Prev](early_math_literals.md) | [Up](../../Home.md) | [Next](gdynlight.md)

# events

Source: `Include/Engine/events.h`, `Source/Engine/events.c`

## Data

### struct Extra

```c
struct Extra
```

Effect id and scale pair.

Behavior:

- Holds the id of an effect and the scale it plays at.

### struct Shield

```c
struct Shield
```

Shield of an actor that scales and reflects incoming damage.

Behavior:

- The factor scales the damage the shield takes, and the effect kind selects the reflect response, 4 or 5.

### struct Target

```c
struct Target
```

Head of an actor record that names its kind and type.

Behavior:

- Holds the actor category byte and its 16-bit object type.

### struct ActorEventsComputeDamageScale

```c
struct ActorEventsComputeDamageScale
```

Fields of an actor that the damage scale reads.

Behavior:

- Holds the actor position, height, flag word and its player pointer.

### struct NodeEventsStartCameraFadeAtPoint

```c
struct NodeEventsStartCameraFadeAtPoint
```

Link of the camera list that the fade event walks.

Behavior:

- Holds the link to the next camera of the list.

### struct ActorEventBitWord

```c
struct ActorEventBitWord
```

Word of an actor record that holds its event bits.

Behavior:

- Holds the event bit word at offset 0x2E0.

### struct TripleEventsFireWithinHeightRange

```c
struct TripleEventsFireWithinHeightRange
```

Event position as passed by the fire within height range event.

Behavior:

- Holds the x and z words and the height float of the event position.

### struct Spawn

```c
struct Spawn
```

Request to spawn an effect.

Behavior:

- Holds the spawn position, the effect kind and the effect size.

### struct Shared_DamageParameters

```c
struct Shared_DamageParameters
```

Damage packet passed by value to the area-hit callbacks.

Behavior:

- Holds the hit radius, the damage amount and a control word whose low byte is the impulse.

### struct EventCallbackEntry

```c
struct EventCallbackEntry
```

Entry of the event callback table.

Behavior:

- Holds the handler that Events_DispatchCallback calls for an event kind.

### struct ActorEventsSpawnRiderImpactEffect

```c
struct ActorEventsSpawnRiderImpactEffect
```

Actor fields the rider impact effect reads.

Behavior:

- Holds the player pointer at offset 0x1D8.

### struct Vec4s

```c
struct Vec4s
```

Four signed 16-bit values.

Behavior:

- Holds the x, y, z and w of an event value.

### struct s_CEventValueFormat7a

```c
struct s_CEventValueFormat7a
```

Event value that starts a camera fade.

Behavior:

- Holds the fade step, the fade red and the fade blue with four more bytes of fade settings.

### struct PushStrength

```c
struct PushStrength
```

No docblock yet.

## Functions

### dispatchEffect

```c
static inline void dispatchEffect(void *object, void *source, s32 effect, CVector3 position, ContactEffectStyle style);
```

Calls the handler of an effect kind when it has one.

Parameters:

- `object`: Object that receives the effect.
- `source`: Object that caused it.
- `effect`: Effect kind.
- `position`: World position.
- `style`: Style of the contact effect.

### Events_DeliverContactEffect

```c
void Events_DeliverContactEffect(void *target, void *source, s32 effect, s32 contactArg, CVector3 position, ContactEffectStyle style);
```

Delivers a contact effect to objects.

Behavior:

- Does nothing unless the world is in mode 4 or the effect's flags carry 0x10. The effect's handler from the callback table runs on the target alone, or, for a broadcast effect (flag 2), on every other object: the world's actor array when flag 8 is set or its registered list otherwise, then the chained player list, skipping the target.

Parameters:

- `target`: Object that received the contact.
- `source`: Object that caused the contact.
- `effect`: Effect index into the callback table.
- `contactArg`: Contact argument, not used.
- `position`: Contact position.
- `style`: Contact effect style.

### canDamage

```c
static inline s32 canDamage(DamageActor *source, DamageActor *actor);
```

Decides whether one actor may damage another: always in local play, never within a team, and otherwise by the source's flags and definition kind.

Parameters:

- `source`: Actor that deals the damage.
- `actor`: Actor that would take it.

Returns: 1 when damage is allowed, otherwise 0.

### Events_CanDamageActor

```c
s32 Events_CanDamageActor(DamageActor *source, DamageActor *target);
```

Tells whether one actor may damage another.

Behavior:

- Never itself, and not when the source is a player whose hit the interaction check refuses. A stand-in target (category 2) is safe when its owner is a player that the team check protects, when the source owns it and it has property 0x40, or for source kind 1 on team 0xCA against kind 0x14. Player targets (category 1) go through the team check.

Parameters:

- `source`: Attacker.
- `target`: Victim.

Returns: 1 when the damage is allowed, otherwise 0.

### isReflectShield

```c
static inline s32 isReflectShield(ReactionShield *shield);
```

Tests whether a shield reflects what hits it.

Parameters:

- `shield`: Shield to test.

Returns: 1 for the two reflecting effect kinds, otherwise 0.

### applyShieldReaction

```c
static inline void applyShieldReaction(ReactionActor *target, ReactionPlayer *player, CVector3 position, CVector3 impulse, s32 effectKind);
```

Shows a player's shield reacting to a hit: turns the impulse into the player's view and starts the shield's clips at the point of contact.

Parameters:

- `target`: Actor that was hit.
- `player`: Player that owns the shield.
- `position`: Point of contact.
- `impulse`: Impulse of the hit.
- `effectKind`: Effect kind of the hit.

### Events_ApplyDamageReaction

```c
void Events_ApplyDamageReaction(void *sourceObject, char *targetObject, s32 absorbImpulse, CVector3 position, CVector3 impulse, s32 applyTurn, ReactionShield *shield, u32 hitFlags);
```

Applies the reaction of a hit.

Behavior:

- A player victim gets its hit flag set and the attacker's view shakes when the victim's effect flags ask for it. When the hit is absorbed by a reflect shield it spawns a spark and plays a sound with the impulse cancelled. Walking and flying attackers then take the impulse and optionally turn toward the target.

Parameters:

- `sourceObject`: Attacker.
- `targetObject`: Victim.
- `absorbImpulse`: Nonzero when the hit is absorbed.
- `position`: Hit position.
- `impulse`: Hit impulse.
- `applyTurn`: Nonzero turns the attacker toward the victim.
- `shield`: Shield of the victim, or 0.
- `hitFlags`: Flags of the hit.

### storeActorHealth

```c
static inline void storeActorHealth(Shared_ReactionActor *actor, s32 value);
```

Stores the health of an actor.

Parameters:

- `actor`: Actor to change.
- `value`: New health.

### storePlayerHealth

```c
static inline void storePlayerHealth(Shared_ReactionPlayer *player, s32 value);
```

Stores the health of a player and copies it to the player's actor.

Parameters:

- `player`: Player to change.
- `value`: New health.

### buildDamage

```c
static inline void buildDamage(CDamageInfo *event, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield);
```

Fills a damage packet from a damage value, truncating it to a whole number.

Parameters:

- `event`: Packet to fill.
- `target`: Actor that takes the damage.
- `damage`: Damage value.
- `radius`: Radius of the damage.
- `flags`: Damage flags.
- `shield`: Address of the shield that applies.

### reflectedProjectile

```c
static inline void reflectedProjectile(Shared_ReactionPlayer *player, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield);
```

Turns a reflected projectile back on the player who fired it, at twice its damage.

Behavior:

- Runs the player's damage hook when the scaled damage is above zero.

Parameters:

- `player`: Player who takes the reflected damage.
- `target`: Actor named in the damage packet.
- `damage`: Damage of the projectile before doubling.
- `radius`: Radius of the damage packet.
- `flags`: Flags of the damage packet.
- `shield`: Shield slot passed to the damage packet.

### reflectedActor

```c
static inline void reflectedActor(Shared_ReactionPlayer *player, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield);
```

Turns a share of reflected actor damage back on the attacking player.

Behavior:

- Runs the player's damage hook when the scaled damage is above zero.

Parameters:

- `player`: Player who takes the reflected damage.
- `target`: Actor named in the damage packet.
- `damage`: Damage before the reflection scale.
- `radius`: Radius of the damage packet.
- `flags`: Flags of the damage packet.
- `shield`: Shield slot passed to the damage packet.

### adjustHit

```c
static inline s32 adjustHit(Shared_ReactionActor *target, CVector3 *position);
```

Moves a hit toward the body of a player whose weapon slot sits at 0, 16 or 17, and raises it by a share of the player's height.

Parameters:

- `target`: Actor that was hit.
- `position`: Hit position, changed in place.

Returns: 1 when the position moved, otherwise 0.

### hitSize

```c
static inline f32 hitSize(Shared_ReactionActor *target);
```

Chooses the size of the effect a hit shows.

Parameters:

- `target`: Actor that was hit.

Returns: The mean scale of a player, or the default size.

### hitImpulse

```c
static inline void hitImpulse(Shared_ReactionActor *source, Shared_ReactionActor *target, Shared_DamageParameters copied, CVector3 *out);
```

Computes the push of a hit, which weakens with the distance between the two actors. Only targets of category 2 inside the radius are pushed.

Parameters:

- `source`: Actor that deals the damage.
- `target`: Actor that takes it.
- `copied`: Damage parameters with the radius and impulse.
- `out`: Receives the impulse.

### scaleHit

```c
static inline f32 scaleHit(Shared_ReactionActor *self, Shared_ReactionActor *target, CVector3 position, f32 radius, s32 falloff, s32 flags, Shield **found);
```

Computes how much of a hit reaches the target after distance falloff and shields.

Parameters:

- `self`: Actor that deals the damage.
- `target`: Actor that takes it.
- `position`: Center of the hit.
- `radius`: Radius of the hit.
- `falloff`: Nonzero when the damage drops with distance.
- `flags`: Damage flags.
- `found`: Receives the shield that took the hit.

Returns: The share of the damage that applies.

### Events_ApplyDamageEvent

```c
void Events_ApplyDamageEvent(Shared_ReactionActor *source, Shared_ReactionActor *target, s32 kind, CVector3 position, Shared_DamageParameters params, s32 falloff, s32 knockback, s32 flags);
```

Applies the damage of a hit to a target.

Behavior:

- Does nothing when the source may not damage the target. Otherwise it scales the damage by the shield and the distance falloff, and fills a damage packet. Player flags then adjust it: reflected hits go back at the attacker, life-steal flags restore health, and the invulnerability flags zero the damage. Remaining damage runs the damage hook of the source and then applies the hit reaction.

Parameters:

- `source`: Attacker.
- `target`: Victim.
- `kind`: Damage kind, not used.
- `position`: Hit position.
- `params`: Damage amount, radius and impulse.
- `falloff`: Nonzero applies distance falloff.
- `knockback`: Nonzero lets the hit turn the attacker toward the victim.
- `flags`: Damage flags.

### Events_DispatchCallback

```c
void Events_DispatchCallback(void *sourceActor, void *targetActor, s32 eventKind, CVector3 eventPosition, ResourceManagerState eventParams);
```

Runs the handler of an event kind.

Behavior:

- Calls the handler registered for the event kind in the callback table with the two actors, the position and the parameters. A kind with no handler does nothing.

Parameters:

- `sourceActor`: Actor causing the event.
- `targetActor`: Actor receiving the event.
- `eventKind`: Index into the callback table.
- `eventPosition`: Event position.
- `eventParams`: Event parameters, passed on as a contact effect style.

### Events_ForwardCallback

```c
void Events_ForwardCallback(void *sourceActor, void *targetActor, s32 eventKind, CVector3 eventPosition, ResourceManagerState eventParams);
```

Forwards an event to the handler of its kind.

Behavior:

- Calls the handler registered for the event kind in the callback table with the two actors, the position and the parameters. A kind with no handler does nothing.

Parameters:

- `sourceActor`: Actor causing the event.
- `targetActor`: Actor receiving the event.
- `eventKind`: Index into the callback table.
- `eventPosition`: Event position.
- `eventParams`: Event parameters, passed on as a contact effect style.

### Events_UpdateNodeAtPosition

```c
void Events_UpdateNodeAtPosition(void *actor, CVector3 input, s32 enableNodeFlag);
```

Sets or clears the group flag of the model node at a position.

Behavior:

- Finds the model node under the position through the actor and sets its group flag when enableNodeFlag is nonzero and clears it otherwise.

Parameters:

- `actor`: Actor used to find the node.
- `input`: Position to look at.
- `enableNodeFlag`: Nonzero sets the flag.

### Events_GetActorSizeScale

```c
f32 Events_GetActorSizeScale(u8 *other);
```

Gives the size scale of an actor for radius tests.

Behavior:

- A player (first byte 1) gives its root mean square scale. Any other actor gives the default damage scale.

Parameters:

- `other`: Actor whose first byte is its category.

Returns: The size scale.

### Events_PlayClipEvent

```c
void Events_PlayClipEvent(s32 unusedSource, BoxContactActor *targetActor, s32 unusedEventKind, CVector3 soundPosition, Clip clipParams);
```

Plays the positioned sound of a clip event.

Behavior:

- Does nothing while the game clock is paused. A target of type 1 picks the volume scale from the session flags 0x40 and 0x20 and is the sound's attached object, type 2 attaches its own object and type 0 attaches its stored value. The clip frames play at the sound position with that scale.

Parameters:

- `unusedSource`: Source actor, not used.
- `targetActor`: Target the sound follows, or 0.
- `unusedEventKind`: Event kind, not used.
- `soundPosition`: Sound position.
- `clipParams`: Clip to play.

### Events_StopClipEvent

```c
void Events_StopClipEvent(s32 source, s32 target, s32 kind, s32 eventPositionWord, s32 positionYWord, s32 positionZWord, s32 eventParams);
```

Plays the dialog group a clip event names.

Behavior:

- Plays the dialog group held in the fourth word of the event parameters.

Parameters:

- `source`: Source actor, not used.
- `target`: Target actor, not used.
- `kind`: Event kind, not used.
- `eventPositionWord`: First word of the event position and parameters.
- `positionYWord`: Second word.
- `positionZWord`: Third word.
- `eventParams`: Fourth word, the dialog group.

### Events_SpawnActorEffect

```c
void Events_SpawnActorEffect(void *actor,int target,int kind,Triple input,int event);
```

Spawns an actor effect for a contact event.

Behavior:

- Spawns the effect numbered by event at the input position on the actor, with no flags.

Parameters:

- `actor`: Actor that receives the effect.
- `target`: Target actor, not used.
- `kind`: Event kind, not used.
- `input`: Effect position.
- `event`: Effect number.

### Events_AdjustWeaponHitPosition

```c
s32 Events_AdjustWeaponHitPosition(LevelActor *levelActor, CVector3 *hitPosition);
```

Moves a hit on a player's weapon toward the player's body.

Behavior:

- Applies only to a player weapon part (kind 1, flags 0x300000) whose player is in action 0, 16 or 17. The hit position is pulled three quarters of the way toward the player position and raised by a share of the player's height.

Parameters:

- `levelActor`: Actor that was hit.
- `hitPosition`: Hit position, adjusted in place.

Returns: 1 when the position was adjusted, otherwise 0.

### Events_CanAffectActor

```c
s32 Events_CanAffectActor(LevelActor *actor, LevelActor *target);
```

Decides whether one actor may affect another.

Behavior:

- Always when the local override is set. Never for actors of the same type or a target lacking flags 0x310000, nor, while visibility is on, when neither actor carries 0x300000. Otherwise it allows the effect only when the target's definition kind is 1, 4, 7 or 11.

Parameters:

- `actor`: Actor causing the effect.
- `target`: Actor that would be affected.

Returns: 1 when the target may be affected, otherwise 0.

### Events_ComputeRadialImpulse

```c
void Events_ComputeRadialImpulse(struct Player *actor, Player *other, PushStrength strength, PushScale scale, CVector3 *out);
```

Computes the push of a radial effect on another actor.

Behavior:

- The push is zero unless the other actor is kind 2. Otherwise it is the direction from the source to the other, scaled by the falloff of its distance inside the radius, which is scaled by the other actor's size.

Parameters:

- `actor`: Source of the effect.
- `other`: Actor that is pushed.
- `strength`: Push strength that sets the radius.
- `scale`: Push scale applied to the falloff.
- `out`: Receives the impulse vector.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../Include/Ai/Nav/Patrol/patrol.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [model_tree_region_operations](../../Include/Common/model_tree_region_operations.md), [output](../../Include/Common/output.md), [particle_lighting](../../Include/Common/particle_lighting.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [small_records](../../Include/Common/small_records.md), [vector4f](../../Include/Common/vector4f.md), [events_layouts](../../Include/Engine/events_layouts.md), [rangenode](../../Include/Render/rangenode.md), [contact_effect](../../Include/System/contact_effect.md), [types](../../Include/types.md), [cbarrel](../Ai/cbarrel.md), [gobjinst](Instance/gobjinst.md), [Source/Engine/session](session.md)
- Used By: [actionhit](../Ai/Devices/actionhit.md), [nav](../Ai/nav.md), [gobjinst](Instance/gobjinst.md), [instcol](Unicol/instcol.md), [geometry](geometry.md), [particle](particle.md), [playerstate](../Menu/Misc/playerstate.md)
- Related Blobs: none
