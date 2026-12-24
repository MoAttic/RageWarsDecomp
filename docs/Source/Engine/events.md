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

Runs the contact handler registered for an effect kind on one object.

Behavior:

- Calls the handler of g_effectCallbackFlags[effect] when it is not null; whatever the handler changes is its side effect.

Parameters:

- `object`: Object that receives the effect.
- `source`: Object that caused it.
- `effect`: Index into the callback table.
- `position`: World position of the contact.
- `style`: Contact effect style passed to the handler.

### Events_DeliverContactEffect

```c
void Events_DeliverContactEffect(void *target, void *source, s32 effect, s32 contactArg, CVector3 position, ContactEffectStyle style);
```

Delivers a contact effect to its target, or to every other object for a broadcast effect.

Behavior:

- Does nothing unless the world is in mode 4 or the effect has flag 0x10. Without flag 2 the handler runs on the target alone. With it the handler runs on every other world actor (flag 8) or registered object, then on every player in the transient list, skipping the target and its player.

Parameters:

- `target`: Object that received the contact.
- `source`: Object that caused the contact.
- `effect`: Effect index into the callback table.
- `contactArg`: Not read.
- `position`: Contact position.
- `style`: Contact effect style.

Note: A broadcast does not skip the source object.

### canDamage

```c
static inline s32 canDamage(DamageActor *source, DamageActor *actor);
```

Applies the game mode, team, flag and definition rules to a pair of actors.

Behavior:

- Reads the local-play setting, world visibility and both actors; writes nothing.

Parameters:

- `source`: Actor that would be damaged; its flags and definition kind are tested.
- `actor`: Actor that would deal the damage; only its team and visibility flags are used.

Returns: 1 when damage is allowed, otherwise 0.

Note: Local play always allows it.

### Events_CanDamageActor

```c
s32 Events_CanDamageActor(DamageActor *source, DamageActor *target);
```

Tells whether a damage dealer is allowed to hurt an actor.

Behavior:

- Refuses self-damage and a player victim that cannot receive interaction. A player dealer goes through the team rules. A category 2 dealer is also refused when its player owner fails those rules, when the victim owns it and it has property 0x40, or for kind 20 against a kind 1 victim on team 202.

Parameters:

- `source`: Actor that would be damaged.
- `target`: Actor or object that would deal the damage.

Returns: 1 when the damage is allowed, otherwise 0.

Note: The parameter names are the reverse of the roles. Dealers of other categories are allowed.

### isReflectShield

```c
static inline s32 isReflectShield(ReactionShield *shield);
```

Tests whether a shield is one of the two reflecting impact variants.

Behavior:

- Reads the shield only.

Parameters:

- `shield`: Shield to test.

Returns: 1 for effect kind 4 or 5, otherwise 0.

### applyShieldReaction

```c
static inline void applyShieldReaction(ReactionActor *target, ReactionPlayer *player, CVector3 position, CVector3 impulse, s32 effectKind);
```

Shows the spark and event clips of a hit deflected by a reflecting shield.

Behavior:

- Does nothing without a player display. Otherwise it takes the player of target, turns the mirrored impulse into that player's view, spawns effect 233 on target above the hit point (size 3 for kind 5, else 1) and starts group 3 event clips at the player's sound base plus 320.

Parameters:

- `target`: Actor the effect is spawned on.
- `player`: Player tested for a display, then replaced by the target's player.
- `position`: Point of contact.
- `impulse`: Impulse of the hit, used for the spark direction.
- `effectKind`: Shield impact variant, 4 or 5.

### Events_ApplyDamageReaction

```c
void Events_ApplyDamageReaction(void *sourceObject, char *targetObject, s32 absorbImpulse, CVector3 position, CVector3 impulse, s32 applyTurn, ReactionShield *shield, u32 hitFlags);
```

Applies the feedback of a landed hit: dealer hit flag, victim camera shake, shield spark and knockback.

Behavior:

- For a player dealer it sets the dealer's event flag 0x8000, shakes the victim's view by the dealer's effect flags and, when absorbed, shows a reflect-shield spark and zeroes the impulse; hit flag 0x200 dispatches actor link event 16. A victim of definition kind 1 or 11 then gets the impulse added to its velocity and may turn toward the dealer.

Parameters:

- `sourceObject`: Actor that was damaged.
- `targetObject`: Actor or object that dealt the damage.
- `absorbImpulse`: Nonzero to cancel the knockback.
- `position`: Hit position.
- `impulse`: Knockback impulse.
- `applyTurn`: Nonzero turns the victim toward the dealer.
- `shield`: Shield that took the hit, or 0.
- `hitFlags`: Damage flags of the hit.

Note: The names sourceObject and targetObject are the reverse of the attack direction.

### storeActorHealth

```c
static inline void storeActorHealth(Shared_ReactionActor *actor, s32 value);
```

Stores the health of an actor.

Behavior:

- Writes actor->health.

Parameters:

- `actor`: Actor to change.
- `value`: New health.

### storePlayerHealth

```c
static inline void storePlayerHealth(Shared_ReactionPlayer *player, s32 value);
```

Stores the health of a player and mirrors it to the player's actor.

Behavior:

- Writes the player's health and actorHealth and the health of its embedded actor.

Parameters:

- `player`: Player to change.
- `value`: New health.

### buildDamage

```c
static inline void buildDamage(CDamageInfo *event, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield);
```

Fills a damage packet from a damage value truncated to a whole number.

Behavior:

- Writes the packet through Barrel_FillDamagePacket with the current value of the shield slot.

Parameters:

- `event`: Packet to fill.
- `target`: Actor recorded as the damage source.
- `damage`: Damage value.
- `radius`: Damage radius.
- `flags`: Damage flags.
- `shield`: Address of the shield slot.

### reflectedProjectile

```c
static inline void reflectedProjectile(Shared_ReactionPlayer *player, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield);
```

Turns a reflected projectile hit back on the player who fired it, at twice its damage.

Behavior:

- Builds a packet with the doubled damage and runs the player's damage hook when the damage times its scale constant is above zero.

Parameters:

- `player`: Player who takes the reflected damage.
- `target`: Actor recorded in the packet as the source.
- `damage`: Damage before doubling.
- `radius`: Damage radius.
- `flags`: Damage flags.
- `shield`: Address of the shield slot.

### reflectedActor

```c
static inline void reflectedActor(Shared_ReactionPlayer *player, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield);
```

Turns a scaled share of a player hit back on the player who dealt it.

Behavior:

- Scales the damage by its reflection constant, builds a packet and runs the player's damage hook when the result is above zero.

Parameters:

- `player`: Player who takes the reflected damage.
- `target`: Actor recorded in the packet as the source.
- `damage`: Damage before the reflection scale.
- `radius`: Damage radius.
- `flags`: Damage flags.
- `shield`: Address of the shield slot.

### adjustHit

```c
static inline s32 adjustHit(Shared_ReactionActor *target, CVector3 *position);
```

Pulls the hit point of a player's main body part toward the player when weapon 0, 16 or 17 is selected.

Behavior:

- When it applies, it moves position three quarters of the way toward the player and raises it by a share of the player's height.

Parameters:

- `target`: Actor or object that deals the hit.
- `position`: Hit position, changed in place.

Returns: 1 when the position moved, otherwise 0.

### hitSize

```c
static inline f32 hitSize(Shared_ReactionActor *target);
```

Chooses the size factor applied to a damage radius.

Behavior:

- Reads the actor only.

Parameters:

- `target`: Actor or object that deals the damage.

Returns: The root mean square scale of a player, or the default size constant.

### hitImpulse

```c
static inline void hitImpulse(Shared_ReactionActor *source, Shared_ReactionActor *target, Shared_DamageParameters copied, CVector3 *out);
```

Computes the push away from a blast, weakening with distance.

Behavior:

- Zeroes out, then for a category 2 dealer inside the scaled radius writes a vector pointing from the dealer to the victim.

Parameters:

- `source`: Actor being damaged and pushed.
- `target`: Actor or object dealing the damage.
- `copied`: Damage parameters giving the radius and impulse.
- `out`: Receives the impulse.

Note: DE builds give no push when the victim has no health left.

### scaleHit

```c
static inline f32 scaleHit(Shared_ReactionActor *self, Shared_ReactionActor *target, CVector3 position, f32 radius, s32 falloff, s32 flags, Shield **found);
```

Computes the share of a hit that reaches the victim after shields and distance falloff.

Behavior:

- Picks the shield covering the position, or the fallback shield for a selected current actor hit by a category 2 dealer other than types 1026 and 1028, which also disables falloff. It reports the shield, applies its factor and then the falloff against the victim's body height.

Parameters:

- `self`: Actor that takes the damage.
- `target`: Actor or object that deals it.
- `position`: Centre of the hit.
- `radius`: Radius of the hit.
- `falloff`: Nonzero when damage drops with distance.
- `flags`: Damage flags; 0x200 ignores the shield factor in local play.
- `found`: Receives the shield, or 0.

Returns: The damage multiplier, 0 beyond reach.

### Events_ApplyDamageEvent

```c
void Events_ApplyDamageEvent(Shared_ReactionActor *source, Shared_ReactionActor *target, s32 kind, CVector3 position, Shared_DamageParameters params, s32 falloff, s32 knockback, s32 flags);
```

Original bug: When victim flag 0x1000 converts a projectile into health, the victim's new health is capped by the projectile owner's maximum, not the victim's.

Applies one hit of damage to an actor, with shields, falloff, player power flags and knockback.

Behavior:

- When allowed, scales the damage and applies player flags of both sides: life steal, reflection, immunity and damage scaling, which change health, reaction flags and timers. Remaining nonzero damage runs the victim's damage hook and Events_ApplyDamageReaction.

Parameters:

- `source`: Actor that takes the damage.
- `target`: Actor or object that deals the damage.
- `kind`: Not read.
- `position`: Hit position.
- `params`: Damage amount, radius and impulse.
- `falloff`: Nonzero applies distance falloff.
- `knockback`: Nonzero lets the hit turn the victim toward the dealer.
- `flags`: Damage flags.

Note: The names source and target are the reverse of the attack direction.

### Events_DispatchCallback

```c
void Events_DispatchCallback(void *sourceActor, void *targetActor, s32 eventKind, CVector3 eventPosition, ResourceManagerState eventParams);
```

Runs the contact handler registered for an event kind.

Behavior:

- Calls the handler of g_effectCallbackFlags[eventKind] when it is not null; no world mode or broadcast flags are applied.

Parameters:

- `sourceActor`: First handler argument, the receiver.
- `targetActor`: Second handler argument, the causer.
- `eventKind`: Index into the callback table.
- `eventPosition`: Event position.
- `eventParams`: Event parameters, passed on as a contact effect style.

### Events_ForwardCallback

```c
void Events_ForwardCallback(void *sourceActor, void *targetActor, s32 eventKind, CVector3 eventPosition, ResourceManagerState eventParams);
```

Forwards an event to the contact handler of its kind.

Behavior:

- Same as Events_DispatchCallback: calls the table handler when it is not null.

Parameters:

- `sourceActor`: First handler argument, the receiver.
- `targetActor`: Second handler argument, the causer.
- `eventKind`: Index into the callback table.
- `eventPosition`: Event position.
- `eventParams`: Event parameters, passed on as a contact effect style.

### Events_UpdateNodeAtPosition

```c
void Events_UpdateNodeAtPosition(void *actor, CVector3 input, s32 enableNodeFlag);
```

Sets or clears the group flag of the model node under a position.

Behavior:

- Resolves the node from the actor and position, then calls Region_SetNodeGroupFlag or Region_ClearNodeGroupFlag on it.

Parameters:

- `actor`: Actor used to resolve the node.
- `input`: World position.
- `enableNodeFlag`: Nonzero sets the flag, zero clears it.

### Events_GetActorSizeScale

```c
f32 Events_GetActorSizeScale(u8 *other);
```

Gets the size factor of an actor for damage radius tests.

Behavior:

- Reads the actor only.

Parameters:

- `other`: Actor whose first byte is its category.

Returns: The root mean square scale for category 1, otherwise k_damageDefaultScale.

### Events_PlayClipEvent

```c
void Events_PlayClipEvent(s32 unusedSource, BoxContactActor *targetActor, s32 unusedEventKind, CVector3 soundPosition, Clip clipParams);
```

Plays the positioned sound of a clip event.

Behavior:

- Does nothing while the game clock is paused. Otherwise it plays the clip's sound at the position with an owner taken from the second actor: kind 0 gives its shape bank, kinds 1 and 2 the actor itself. A kind 1 actor whose pointed kind is 1 also takes a volume scale from session flags 0x40 or 0x20.

Parameters:

- `unusedSource`: Not read.
- `targetActor`: Actor that supplies the sound owner, or 0 for none.
- `unusedEventKind`: Not read.
- `soundPosition`: World position of the sound.
- `clipParams`: Clip whose frames field is the sound id.

### Events_StopClipEvent

```c
void Events_StopClipEvent(s32 source, s32 target, s32 kind, s32 eventPositionWord, s32 positionYWord, s32 positionZWord, s32 eventParams);
```

Pointer hazard: Indexes past one parameter into the following stack arguments, which requires them to be contiguous.

Plays the dialog group named by an event's parameter word.

Behavior:

- Calls SoundElement_PlayDialogGroup with the fourth word counted from eventPositionWord; despite the name it stops nothing.

Parameters:

- `source`: Not read.
- `target`: Not read.
- `kind`: Not read.
- `eventPositionWord`: First of four consecutive argument words.
- `positionYWord`: Second word.
- `positionZWord`: Third word.
- `eventParams`: Fourth word, the dialog group.

### Events_SpawnActorEffect

```c
void Events_SpawnActorEffect(void *actor,int target,int kind,Triple input,int event);
```

Spawns a numbered actor effect for a contact event.

Behavior:

- Calls Barrel_SpawnActorEffect on the actor at the position with no flags.

Parameters:

- `actor`: Actor that receives the effect.
- `target`: Not read.
- `kind`: Not read.
- `input`: Effect position.
- `event`: Effect number.

### Events_AdjustWeaponHitPosition

```c
s32 Events_AdjustWeaponHitPosition(LevelActor *levelActor, CVector3 *hitPosition);
```

Pulls the hit point of a player's main body part toward the player when weapon 0, 16 or 17 is selected.

Behavior:

- Applies to a kind 1 actor with flags 0x300000 that is its player's second actor part. It moves the hit position three quarters of the way toward the player position and raises it by a share of the player's height.

Parameters:

- `levelActor`: Actor to test.
- `hitPosition`: Hit position, adjusted in place.

Returns: 1 when the position was adjusted, otherwise 0.

### Events_CanAffectActor

```c
s32 Events_CanAffectActor(LevelActor *actor, LevelActor *target);
```

Decides whether one actor may affect another.

Behavior:

- Always allows it in local play. Otherwise refuses actors of equal type, a target without flags 0x310000 and, while visibility is on, a pair with neither flag 0x300000, then allows only target definition kinds 1, 4, 7 and 11.

Parameters:

- `actor`: First actor; its type and flags are read.
- `target`: Second actor; its type, flags and definition kind are read.

Returns: 1 when allowed, otherwise 0.

### Events_ComputeRadialImpulse

```c
void Events_ComputeRadialImpulse(struct Player *actor, Player *other, PushStrength strength, PushScale scale, CVector3 *out);
```

Computes the push of a radial effect on an actor, away from a category 2 source of the blast.

Behavior:

- Zeroes out. When other is of kind 2 and within the strength radius scaled by its size, writes a vector pointing from other toward actor that weakens with distance.

Parameters:

- `actor`: Actor being pushed.
- `other`: Actor or object the push comes from.
- `strength`: Damage radius, scaled to world units.
- `scale`: Signed impulse magnitude.
- `out`: Receives the impulse.

Note: DE builds also require actor to be active.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../Include/Ai/Nav/Patrol/patrol.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [model_tree_region_operations](../../Include/Common/model_tree_region_operations.md), [output](../../Include/Common/output.md), [particle_lighting](../../Include/Common/particle_lighting.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [small_records](../../Include/Common/small_records.md), [vector4f](../../Include/Common/vector4f.md), [events_layouts](../../Include/Engine/events_layouts.md), [rangenode](../../Include/Render/rangenode.md), [contact_effect](../../Include/System/contact_effect.md), [types](../../Include/types.md), [cbarrel](../Ai/cbarrel.md), [gobjinst](Instance/gobjinst.md), [Source/Engine/session](session.md)
- Used By: [actionhit](../Ai/Devices/actionhit.md), [nav](../Ai/nav.md), [gobjinst](Instance/gobjinst.md), [instcol](Unicol/instcol.md), [geometry](geometry.md), [particle](particle.md), [playerstate](../Menu/Misc/playerstate.md)
- Related Blobs: none
