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

### Events_ComputeDamageScale

```c
f32 Events_ComputeDamageScale(ActorEventsComputeDamageScale *self, Target *target, CVector3 position, f32 radius, s32 falloff, s32 flags, Shield **found);
```

Computes the share of a hit that reaches the victim after shields and distance falloff.

Behavior:

- Picks the shield covering the position, or the carried shield when self is the current actor with a selection, for a category 2 dealer other than types 1026 and 1028, which also disables falloff. It reports the shield, applies its factor and then the falloff against the victim's body height.

Parameters:

- `self`: Actor that takes the damage.
- `target`: Actor or object that deals it.
- `position`: Centre of the hit.
- `radius`: Radius of the hit.
- `falloff`: Nonzero when damage drops with distance.
- `flags`: Damage flags; 0x200 ignores the shield factor in local play.
- `found`: Receives the shield, or 0.

Returns: The damage multiplier, 0 beyond reach.

### Events_SpawnRiderImpactEffect

```c
void Events_SpawnRiderImpactEffect(Player *target, ActorEventsSpawnRiderImpactEffect *actor, Triple position, CVector3 direction, s32 kind);
```

Spawns the deflected-hit spark and event clips for an actor when a player has a rider.

Behavior:

- Does nothing without target's rider. Otherwise it turns the mirrored direction into the view of the actor's player, spawns effect 233 on the actor above the position (size 3 for kind 5, else 1) and starts group 3 clips in the player's effect pool.

Parameters:

- `target`: Player whose rider gates the effect.
- `actor`: Actor the effect is spawned on.
- `position`: Point of impact.
- `direction`: Direction of the hit.
- `kind`: Impact variant.

### Events_ApplyDirectDamage

```c
void Events_ApplyDirectDamage(unsigned char *source, s32 target, s32 kind, Triple position, struct IntPair params);
```

Contact handler for undiminished damage to a player.

Behavior:

- Only when the receiver's first byte is 1, applies Events_ApplyDamageEvent without falloff or turning, with flags 0x80.

Parameters:

- `source`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `position`: Hit position.
- `params`: Damage parameters.

### Events_ApplyRadialDamage

```c
void Events_ApplyRadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

Contact handler for damage with distance falloff and damage flag 0x80.

Behavior:

- Calls Events_ApplyDamageEvent with falloff and no turning.

Parameters:

- `source`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `position`: Hit position.
- `params`: Damage parameters.

### Events_ApplyRadialDamageWithKnockback

```c
void Events_ApplyRadialDamageWithKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

Contact handler for damage with distance falloff and turning, with damage flag 0x80.

Behavior:

- Calls Events_ApplyDamageEvent with falloff and turning.

Parameters:

- `source`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `position`: Hit position.
- `params`: Damage parameters.

### Events_PreserveEventArgument

```c
void Events_PreserveEventArgument(int source, int target, int kind, int eventArgument);
```

Contact handler that has no effect.

Behavior:

- Stores its last argument back into itself; nothing outside the call changes.

Parameters:

- `source`: Not read.
- `target`: Not read.
- `kind`: Not read.
- `eventArgument`: Rewritten with its own value.

### Events_RunActorNodeOperation

```c
void Events_RunActorNodeOperation(s32 actor, s32 unusedTarget, s32 unusedKind, CVector3 position);
```

Contact handler that sets the group flag of the node under the event.

Behavior:

- Calls Events_UpdateNodeAtPosition with the flag enabled.

Parameters:

- `actor`: Actor used to resolve the node.
- `unusedTarget`: Not read.
- `unusedKind`: Not read.
- `position`: Event position.

### Events_RunSecondNodeOperation

```c
void Events_RunSecondNodeOperation(s32 actor, s32 unusedTarget, s32 unusedKind, CVector3 position);
```

Contact handler that clears the group flag of the node under the event.

Behavior:

- Calls Events_UpdateNodeAtPosition with the flag disabled.

Parameters:

- `actor`: Actor used to resolve the node.
- `unusedTarget`: Not read.
- `unusedKind`: Not read.
- `position`: Event position.

### Events_StartCameraFadeAtPoint

```c
void Events_StartCameraFadeAtPoint(s32 source, s32 target, s32 kind, Triple testPoint, CEventValueFormat7a fadeParams);
```

Starts a screen fade on every gameplay camera that can see the event point.

Behavior:

- Walks g_gameplayCameraList and calls Gsky_StartFade on each camera for which the point is visible.

Parameters:

- `source`: Not read.
- `target`: Not read.
- `kind`: Not read.
- `testPoint`: Point the cameras must see.
- `fadeParams`: Fade mode, range, step and colour.

### Events_ConsumeEventArgument

```c
void Events_ConsumeEventArgument(int source, int target, int kind, int eventArgument);
```

Contact handler that has no effect.

Behavior:

- Stores its last argument back into itself; nothing outside the call changes.

Parameters:

- `source`: Not read.
- `target`: Not read.
- `kind`: Not read.
- `eventArgument`: Rewritten with its own value.

### Events_RequestActorPosition

```c
void Events_RequestActorPosition(s32 source, void *target, s32 kind, CVector3 position, struct IntPair positionParams);
```

Pointer hazard: The controller is used as a player without checking the actor kind or for null.

Asks the player behind an actor to move to a position and shows the fire effect.

Behavior:

- Writes the position into the player's requestedPosition and calls Weapon_SpawnTargetPlayerFireEffect with the parameter mode.

Parameters:

- `source`: Not read.
- `target`: Level actor whose controller is a player.
- `kind`: Not read.
- `position`: Requested position.
- `positionParams`: First word is the fire effect id.

### Events_StartEnabledCameraEmitter

```c
void Events_StartEnabledCameraEmitter(s32 sourceActor, s32 targetActor, s32 eventKind, Triple t, Vec4s v);
```

Contact handler that adds a camera shake emitter with its value set to 1.

Behavior:

- Calls Gsky_StartEmitter on g_frontendScreenStatus at the event position.

Parameters:

- `sourceActor`: Not read.
- `targetActor`: Not read.
- `eventKind`: Not read.
- `t`: Emitter position.
- `v`: x, y and z are the three shake rates, w the unscaled radius.

### Events_StartDisabledCameraEmitter

```c
void Events_StartDisabledCameraEmitter(s32 sourceActor, s32 targetActor, s32 eventKind, Triple t, Vec4s v);
```

Contact handler that adds a camera shake emitter with its value set to 0.

Behavior:

- Calls Gsky_StartEmitter on g_frontendScreenStatus at the event position.

Parameters:

- `sourceActor`: Not read.
- `targetActor`: Not read.
- `eventKind`: Not read.
- `t`: Emitter position.
- `v`: x, y and z are the three shake rates, w the unscaled radius.

### Events_PostGameplayMessage

```c
void Events_PostGameplayMessage(void *owner, LevelActor *actor, s32 event, Triple position, ResourceManagerState params);
```

Posts the on-screen message of a gameplay event and plays its dialog.

Behavior:

- A player actor's message goes to that player's camera, if it has one; any other actor's goes to the fallback camera. When the entry has a hook value, that dialog group is played.

Parameters:

- `owner`: Not read.
- `actor`: Actor that decides which view gets the message.
- `event`: Not read.
- `position`: Not read.
- `params`: Its active field is the message table index.

### Events_ApplyFlag100RadialDamage

```c
void Events_ApplyFlag100RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

Contact handler for falloff damage with damage flag 0x100.

Behavior:

- Calls Events_ApplyDamageEvent with falloff and no turning.

Parameters:

- `source`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `position`: Hit position.
- `params`: Damage parameters.

### Events_ApplyFlag100RadialKnockback

```c
void Events_ApplyFlag100RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

Contact handler for falloff damage and turning with damage flag 0x100.

Behavior:

- Calls Events_ApplyDamageEvent with falloff and turning.

Parameters:

- `source`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `position`: Hit position.
- `params`: Damage parameters.

### Events_ApplyFlag200RadialDamage

```c
void Events_ApplyFlag200RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

Contact handler for falloff damage with damage flag 0x200.

Behavior:

- Calls Events_ApplyDamageEvent with falloff and no turning.

Parameters:

- `source`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `position`: Hit position.
- `params`: Damage parameters.

### Events_ApplyFlag200RadialKnockback

```c
void Events_ApplyFlag200RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

Contact handler for falloff damage and turning with damage flag 0x200.

Behavior:

- Calls Events_ApplyDamageEvent with falloff and turning.

Parameters:

- `source`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `position`: Hit position.
- `params`: Damage parameters.

### Events_ApplyFlag400RadialDamage

```c
void Events_ApplyFlag400RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

Contact handler for falloff damage with damage flag 0x400.

Behavior:

- Calls Events_ApplyDamageEvent with falloff and no turning.

Parameters:

- `source`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `position`: Hit position.
- `params`: Damage parameters.

### fire

```c
static inline void fire(char *sourceActor, s32 target, s32 kind, Triple position, struct IntPair params);
```

Applies falloff damage with damage flag 0x200 for the height-limited handler.

Behavior:

- Calls Events_ApplyDamageEvent with falloff and no turning.

Parameters:

- `sourceActor`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `position`: Hit position.
- `params`: Damage parameters.

### Events_ApplyFlag400RadialKnockback

```c
void Events_ApplyFlag400RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

Contact handler for falloff damage and turning with damage flag 0x400.

Behavior:

- Calls Events_ApplyDamageEvent with falloff and turning.

Parameters:

- `source`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `position`: Hit position.
- `params`: Damage parameters.

### Events_StartActorEmitter

```c
void Events_StartActorEmitter(ActorEmitterSource *sourceActor, ContextEventsStartActorEmitter *targetContext, s32 eventKind, Triple emitterPosition, ParamsEventsStartActorEmitter emitterParams);
```

Starts the event clips of a contact for a player's own effect pool or for the world.

Behavior:

- A player source starts them in the effect pool of the target context's resource at the origin; any other source starts them in g_controllerRumblePool at the event position. Both use the parameter group and two scaled values.

Parameters:

- `sourceActor`: Actor that selects the pool.
- `targetContext`: Context that reaches the player's pool; read only for a player source.
- `eventKind`: Not read.
- `emitterPosition`: Event position.
- `emitterParams`: Clip group and the two values before scaling.

### Events_IgnoreEvent

```c
void Events_IgnoreEvent(int unusedSource, int unusedTarget, int unusedKind, int unusedPosition, ...);
```

Contact handler for event kinds with no effect.

Behavior:

- Does nothing.

Parameters:

- `unusedSource`: Not read.
- `unusedTarget`: Not read.
- `unusedKind`: Not read.
- `unusedPosition`: Not read.

### Events_PlayTeamClip

```c
void Events_PlayTeamClip(LevelActor *sourceActor, LevelActor *targetActor, s32 unusedEventKind, CVector3 soundPosition, EventCounterParameters clipParams);
```

Plays a clip sound when the event's team matches the actors.

Behavior:

- Does nothing while the clock is paused. A kind 0 second actor plays only if the first actor's definition team matches; a kind 1 one only if its mask has the team bit, with a volume scale from session flags. Other kinds always play.

Parameters:

- `sourceActor`: Actor whose definition team is compared.
- `targetActor`: Actor whose kind selects the test and the sound owner.
- `unusedEventKind`: Not read.
- `soundPosition`: World position of the sound.
- `clipParams`: Sound id and team number.

### Events_SpawnFilteredActorEffect

```c
void Events_SpawnFilteredActorEffect(void *actor, Filter *filter, s32 unusedEventKind, Triple position, struct IntPair effectParams);
```

Spawns an actor effect only when the filter's team test passes.

Behavior:

- Filter type 0 requires the actor's team to equal the parameter team and type 1 requires that team's bit in the filter mask; other types always pass. On a pass it calls Barrel_SpawnActorEffect.

Parameters:

- `actor`: Level actor that receives the effect.
- `filter`: Object whose type and mask select the test.
- `unusedEventKind`: Not read.
- `position`: Effect position.
- `effectParams`: First word is the effect number, second the team.

### Events_FireWithinHeightRange

```c
void Events_FireWithinHeightRange(LevelActor *sourceActor, s32 target, s32 kind, struct TripleEventsFireWithinHeightRange eventPosition, struct IntPair params);
```

Contact handler that damages only when the event height is close to the actor's.

Behavior:

- When the event lies no further above the actor than k_eventLowerHeightRange or below it than k_eventUpperHeightRange, applies falloff damage with flag 0x200.

Parameters:

- `sourceActor`: Actor that receives the damage.
- `target`: Actor or object that deals it.
- `kind`: Event kind, passed on.
- `eventPosition`: Event position.
- `params`: Damage parameters.

### Events_SetActorEventBit

```c
void Events_SetActorEventBit(void *sourceActor, s32 targetActor, s32 eventKind, s32 eventPositionBase, s32 eventPositionY, s32 eventPositionZ, s32 eventParams);
```

Pointer hazard: Indexes past one parameter into the following stack arguments, which requires them to be contiguous.

Sets one bit in the event word of a kind 1 actor.

Behavior:

- ORs in 1 shifted by the fourth word counted from eventPositionBase; other actor kinds are unchanged.

Parameters:

- `sourceActor`: Actor to change.
- `targetActor`: Not read.
- `eventKind`: Not read.
- `eventPositionBase`: First of four consecutive argument words.
- `eventPositionY`: Second word.
- `eventPositionZ`: Third word.
- `eventParams`: Fourth word, the bit number.

### Events_ClearActorEventBit

```c
void Events_ClearActorEventBit(void *actor, s32 targetActor, s32 eventKind, s32 eventPositionWord, s32 eventPositionY, s32 eventPositionZ, s32 eventParams);
```

Pointer hazard: Indexes past one parameter into the following stack arguments, which requires them to be contiguous.

Clears one bit in the event word of a kind 1 actor.

Behavior:

- Clears the bit numbered by the fourth word counted from eventPositionWord; other actor kinds are unchanged.

Parameters:

- `actor`: Actor to change.
- `targetActor`: Not read.
- `eventKind`: Not read.
- `eventPositionWord`: First of four consecutive argument words.
- `eventPositionY`: Second word.
- `eventPositionZ`: Third word.
- `eventParams`: Fourth word, the bit number.

### Events_SpawnAttachedEffect

```c
void Events_SpawnAttachedEffect(LevelActor *source, void *hostObject, s32 eventKind, Spawn spawn);
```

Spawns a scene animation effect at an actor and links it to its host where the kind requires.

Behavior:

- Spawns at the source position with its velocity (none for actor kind 0). Kind 1036 starts at the current collision actor's stored point and follows the host's effect resource. Kinds 1140 to 1143 link to the host player, or are released at once for a non-player host.

Parameters:

- `source`: Actor that supplies the position, velocity and model.
- `hostObject`: Level actor the effect may attach to.
- `eventKind`: Not read.
- `spawn`: Effect kind and uniform size; its position is overwritten.

Note: DE builds ignore kind 801.

### Events_SpawnPositionedEffect

```c
s32 Events_SpawnPositionedEffect(s32 sourceActor, LevelActor *targetActor, s32 eventKind, Triple eventPosition, Extra effectParams);
```

Spawns a pooled model effect at an actor's position.

Behavior:

- Calls SetN64_SpawnModelEffect on g_modelEffectPool with zero rotation, owner and lifetime. The scale parameter has no effect.

Parameters:

- `sourceActor`: Not read.
- `targetActor`: Actor that supplies the position.
- `eventKind`: Not read.
- `eventPosition`: Not read.
- `effectParams`: Model id of the effect; its scale is unused.

Returns: The effect slot as an integer, or 0.

### Events_PlayTeamEffect

```c
void Events_PlayTeamEffect(LevelActor *actor, LevelActor *source, s32 eventKind, CVector3 position, EventCounterParameters params);
```

Plays a positioned team sound when the actor's motion index matches the team.

Behavior:

- Silent when front-end status byte 7 is set or the motion index differs from the team. A kind 0 source passes its resource flags as sound owner; a kind 1 source with an actor of definition kind 1 takes its volume from settings flags 0x40 and 0x20.

Parameters:

- `actor`: Actor that receives the event.
- `source`: Actor that caused it.
- `eventKind`: Not read.
- `position`: World position of the sound.
- `params`: Sound id and team number.

### Events_SetActorLoopingSound

```c
void Events_SetActorLoopingSound(void *sourceActor, LevelActor *object, s32 third, struct IntPair pair, s32 fifth, s32 sixth);
```

Contact handler that starts a looping sound on a kind 1 actor.

Behavior:

- When the clock runs and the second actor is kind 1, calls Barrel_SetLoopingSound with its behavior state.

Parameters:

- `sourceActor`: Not read.
- `object`: Actor that plays the loop; may be null.
- `third`: Not read.
- `pair`: Not read.
- `fifth`: Not read.
- `sixth`: Sound id.

### Events_StopActorLoopingSound

```c
void Events_StopActorLoopingSound(void *sourceActor, LevelActor *object, s32 third, struct IntPair pair);
```

Contact handler that stops the looping sound of a kind 1 actor.

Behavior:

- When the second actor is kind 1, calls Barrel_StopActorLoopingSound with its behavior state.

Parameters:

- `sourceActor`: Not read.
- `object`: Actor whose loop stops; may be null.
- `third`: Not read.
- `pair`: Not read.

### Events_IncrementNearbyPlayerCounter

```c
void Events_IncrementNearbyPlayerCounter(LevelActor *sourceActor, Player *player, s32 unusedKind, Blast blast);
```

Adds to a nearby player's event counter, more the closer the player is to the event actor.

Behavior:

- For a player-controlled source actor whose owner has pickupEffectToggle set and lies within the radius of player, adds the damage times the remaining fraction of the squared radius to the owner's capped counter.

Parameters:

- `sourceActor`: Actor whose owning player gains the counter.
- `player`: Object whose position is the centre.
- `unusedKind`: Not read.
- `blast`: Radius, scaled to world units, and the full counter amount.

### Events_SetActorEffectMode

```c
void Events_SetActorEffectMode(LevelActor *actor, int unusedTarget, int unusedKind, Blast blast);
```

Contact handler that sets an actor's effect mode.

Behavior:

- Writes the low byte of the blast radius word to actor->effectMode.

Parameters:

- `actor`: Actor to change.
- `unusedTarget`: Not read.
- `unusedKind`: Not read.
- `blast`: Parameter record; only its radius word is read.

### Events_DeactivateActor

```c
void Events_DeactivateActor(LevelActor *object, s32 second, s32 third, struct IntPair pair);
```

Contact handler that switches an actor's sound, flags and scene effect off.

Behavior:

- Stops the looping sound, sets behavior flag 0x20, clears actor flags 0x10000, 0x2000 and 0x100 and, when flag 0x80000 is set, releases the actor as a scene effect.

Parameters:

- `object`: Actor to deactivate.
- `second`: Not read.
- `third`: Not read.
- `pair`: Not read.

### Events_ComputeDamageScale

```c
f32 Events_ComputeDamageScale(ActorEventsComputeDamageScale *self, Target *target, CVector3 position, f32 radius, s32 falloff, s32 flags, Shield **found);
```

No docblock yet.

### Events_SpawnRiderImpactEffect

```c
void Events_SpawnRiderImpactEffect(Player *target, ActorEventsSpawnRiderImpactEffect *actor, Triple position, CVector3 direction, s32 kind);
```

No docblock yet.

### Events_ApplyDirectDamage

```c
void Events_ApplyDirectDamage(unsigned char *source, s32 target, s32 kind, Triple position, struct IntPair params);
```

No docblock yet.

### Events_ApplyRadialDamage

```c
void Events_ApplyRadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

No docblock yet.

### Events_ApplyRadialDamageWithKnockback

```c
void Events_ApplyRadialDamageWithKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

No docblock yet.

### Events_PreserveEventArgument

```c
void Events_PreserveEventArgument(int source, int target, int kind, int eventArgument);
```

No docblock yet.

### Events_RunActorNodeOperation

```c
void Events_RunActorNodeOperation(s32 actor, s32 unusedTarget, s32 unusedKind, CVector3 position);
```

No docblock yet.

### Events_RunSecondNodeOperation

```c
void Events_RunSecondNodeOperation(s32 actor, s32 unusedTarget, s32 unusedKind, CVector3 position);
```

No docblock yet.

### Events_StartCameraFadeAtPoint

```c
void Events_StartCameraFadeAtPoint(s32 source, s32 target, s32 kind, Triple testPoint, CEventValueFormat7a fadeParams);
```

No docblock yet.

### Events_ConsumeEventArgument

```c
void Events_ConsumeEventArgument(int source, int target, int kind, int eventArgument);
```

No docblock yet.

### Events_RequestActorPosition

```c
void Events_RequestActorPosition(s32 source, void *target, s32 kind, CVector3 position, struct IntPair positionParams);
```

No docblock yet.

### Events_StartEnabledCameraEmitter

```c
void Events_StartEnabledCameraEmitter(s32 sourceActor, s32 targetActor, s32 eventKind, Triple t, Vec4s v);
```

No docblock yet.

### Events_StartDisabledCameraEmitter

```c
void Events_StartDisabledCameraEmitter(s32 sourceActor, s32 targetActor, s32 eventKind, Triple t, Vec4s v);
```

No docblock yet.

### Events_PostGameplayMessage

```c
void Events_PostGameplayMessage(void *owner, LevelActor *actor, s32 event, Triple position, ResourceManagerState params);
```

No docblock yet.

### Events_ApplyFlag100RadialDamage

```c
void Events_ApplyFlag100RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

No docblock yet.

### Events_ApplyFlag100RadialKnockback

```c
void Events_ApplyFlag100RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

No docblock yet.

### Events_ApplyFlag200RadialDamage

```c
void Events_ApplyFlag200RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

No docblock yet.

### Events_ApplyFlag200RadialKnockback

```c
void Events_ApplyFlag200RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

No docblock yet.

### Events_ApplyFlag400RadialDamage

```c
void Events_ApplyFlag400RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

No docblock yet.

### fire

```c
static inline void fire(char *sourceActor, s32 target, s32 kind, Triple position, struct IntPair params);
```

No docblock yet.

### Events_ApplyFlag400RadialKnockback

```c
void Events_ApplyFlag400RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
```

No docblock yet.

### Events_StartActorEmitter

```c
void Events_StartActorEmitter(ActorEmitterSource *sourceActor, ContextEventsStartActorEmitter *targetContext, s32 eventKind, Triple emitterPosition, ParamsEventsStartActorEmitter emitterParams);
```

No docblock yet.

### Events_IgnoreEvent

```c
void Events_IgnoreEvent(int unusedSource, int unusedTarget, int unusedKind, int unusedPosition, ...);
```

No docblock yet.

### Events_PlayTeamClip

```c
void Events_PlayTeamClip(LevelActor *sourceActor, LevelActor *targetActor, s32 unusedEventKind, CVector3 soundPosition, EventCounterParameters clipParams);
```

No docblock yet.

### Events_SpawnFilteredActorEffect

```c
void Events_SpawnFilteredActorEffect(void *actor, Filter *filter, s32 unusedEventKind, Triple position, struct IntPair effectParams);
```

No docblock yet.

### Events_FireWithinHeightRange

```c
void Events_FireWithinHeightRange(LevelActor *sourceActor, s32 target, s32 kind, struct TripleEventsFireWithinHeightRange eventPosition, struct IntPair params);
```

No docblock yet.

### Events_SetActorEventBit

```c
void Events_SetActorEventBit(void *sourceActor, s32 targetActor, s32 eventKind, s32 eventPositionBase, s32 eventPositionY, s32 eventPositionZ, s32 eventParams);
```

No docblock yet.

### Events_ClearActorEventBit

```c
void Events_ClearActorEventBit(void *actor, s32 targetActor, s32 eventKind, s32 eventPositionWord, s32 eventPositionY, s32 eventPositionZ, s32 eventParams);
```

No docblock yet.

### Events_SpawnAttachedEffect

```c
void Events_SpawnAttachedEffect(LevelActor *source, void *hostObject, s32 eventKind, Spawn spawn);
```

No docblock yet.

### Events_SpawnPositionedEffect

```c
s32 Events_SpawnPositionedEffect(s32 sourceActor, LevelActor *targetActor, s32 eventKind, Triple eventPosition, Extra effectParams);
```

No docblock yet.

### Events_PlayTeamEffect

```c
void Events_PlayTeamEffect(LevelActor *actor, LevelActor *source, s32 eventKind, CVector3 position, EventCounterParameters params);
```

Plays a positioned team sound event.

Behavior:

- Plays the sound only when the actor's motion index is the event's team and no session block is set. A source of kind 0 passes on its owner, and a player actor picks its gain from the session options.

Parameters:

- `actor`: Actor that receives the event.
- `source`: Actor that causes the event.
- `eventKind`: Kind of the event, not read.
- `position`: Position of the sound.
- `params`: Sound and team of the event.

### Events_SetActorLoopingSound

```c
void Events_SetActorLoopingSound(void *sourceActor, LevelActor *object, s32 third, struct IntPair pair, s32 fifth, s32 sixth);
```

No docblock yet.

### Events_StopActorLoopingSound

```c
void Events_StopActorLoopingSound(void *sourceActor, LevelActor *object, s32 third, struct IntPair pair);
```

No docblock yet.

### Events_IncrementNearbyPlayerCounter

```c
void Events_IncrementNearbyPlayerCounter(LevelActor *sourceActor, Player *player, s32 unusedKind, Blast blast);
```

No docblock yet.

### Events_SetActorEffectMode

```c
void Events_SetActorEffectMode(LevelActor *actor, int unusedTarget, int unusedKind, Blast blast);
```

No docblock yet.

### Events_DeactivateActor

```c
void Events_DeactivateActor(LevelActor *object, s32 second, s32 third, struct IntPair pair);
```

No docblock yet.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../Include/Ai/Nav/Patrol/patrol.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [model_tree_region_operations](../../Include/Common/model_tree_region_operations.md), [output](../../Include/Common/output.md), [particle_lighting](../../Include/Common/particle_lighting.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [small_records](../../Include/Common/small_records.md), [vector4f](../../Include/Common/vector4f.md), [events_layouts](../../Include/Engine/events_layouts.md), [rangenode](../../Include/Render/rangenode.md), [contact_effect](../../Include/System/contact_effect.md), [types](../../Include/types.md), [cbarrel](../Ai/cbarrel.md), [gobjinst](Instance/gobjinst.md), [Source/Engine/session](session.md)
- Used By: [actionhit](../Ai/Devices/actionhit.md), [nav](../Ai/nav.md), [gobjinst](Instance/gobjinst.md), [instcol](Unicol/instcol.md), [geometry](geometry.md), [particle](particle.md), [playerstate](../Menu/Misc/playerstate.md)
- Related Blobs: none
