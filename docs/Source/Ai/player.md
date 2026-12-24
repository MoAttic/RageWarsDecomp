<!-- cakeunbake:generated, do not edit by hand -->

[Prev](nav.md) | [Up](../../Home.md) | [Next](player_updateplayercamera.md)

# player

Source: `Source/Ai/player.c`

## Data

### struct Position

```c
struct Position
```

No docblock yet.

### struct PlayerModelDefinition

```c
struct PlayerModelDefinition
```

No docblock yet.

## Functions

### Playerai_HandlePlayerDeath

```c
void Playerai_HandlePlayerDeath(struct Player *player, void *attacker, s32 damageFlags, s32 state);
```

Runs the death of a player: releases what it owns, applies game-mode rules and enters a death state.

Behavior:

- Clears controller profile mode, stun (cooldown), force marker (zoom), damage timers, sound handles and list-two particle effects, and dispatches links on the attacker. When the flow is active and the dead profile is character 14, counts it and revives or re-places players by m_nTalsetLives; below 3 it enters state 46 and returns. Otherwise, with frontend settings.local, drops an ammo pickup, returns the frag tag marker and cancels delayed damage this player caused. Then plays death sounds, may spawn a gib effect and sets a death state.

Parameters:

- `player`: Player that died.
- `attacker`: Attacker passed to the link dispatch and to each state change.
- `damageFlags`: Flags of the killing hit; bits 0x4000, 0x1000 and 0x200 select overkill and death states.
- `state`: Death state to force, or -1 to choose one from pose, speed, flags and specialState.

Note: The pickup carries a random share of one of the three ammo types; no drop happens if the share is 0 or the model is one of the first two special ids. The dead player's ammo counts are not reduced here.

### Player_ApplyPlayerDamage

```c
void Player_ApplyPlayerDamage(void *player, void *attacker, s32 amount, s32 damageFlags, s32 kind);
```

Applies damage to a player, honouring protections and shields, and starts death when health reaches zero.

Behavior:

- Does nothing during a cinema sequence, round end or frozen world, in pose 0 or 1, or (unless kind is 32) while settings flag 1 or damageCooldown is set. A mount cuts damage to a fifth. The character 11 Bastille shield absorbs it and on breaking sets its timer and state 45. Writes health and overkill, may move a flag-0x100 player to a spawn point on crossing half, quarter or eighth health, plays a hurt sound at random, and on death calls Playerai_HandlePlayerDeath. A survivor gets a low health message, rumble and a damage screen effect.

Parameters:

- `player`: Player that takes the damage.
- `attacker`: Attacker forwarded to the death handler.
- `amount`: Damage in 24.8 fixed point health.
- `damageFlags`: Damage flags, forwarded to the death handler.
- `kind`: Death state forwarded to the death handler (-1 lets it choose); 32 bypasses the flag and cooldown.

Note: In VERSION_DE and VERSION_EU_X the shield applies only to computer players with profile enabled set.
Note: The counter passed to Playerai_AddCappedEventCounter is amount times 15 capped at 100; amount is 24.8 fixed point, so nearly any hit saturates it.

### Playerai_ApplyProjectileStatus

```c
void Playerai_ApplyProjectileStatus(void *playerObject, void *linkedActor, s32 statusArg, void *projectileEvent);
```

Applies the special effect of a projectile type to a living, unprotected player.

Behavior:

- Ignored when health is 0, in a round end state, during damageCooldown, behind the character 11 Bastille shield or with reactionFlags 0x8000. By particle type: 1019/1229, 1021/1231 and 1022/1232 drain 0.1, 0.125 and 0.3 reserve; 1074/1251 start an inflator damage timer; 1032/1248 add 0.25 reaction reserve; 1049/1235 start the source effect; 297 clears stun and pending, records the reaction owner and enters state 38.

Parameters:

- `playerObject`: Player that is hit.
- `linkedActor`: Not used.
- `statusArg`: Not used.
- `projectileEvent`: Projectile particle; its type selects the effect and its owner is credited.

Note: In VERSION_DE and VERSION_EU_X the shield blocks the effect only when the profile enabled byte is set.

### Player_DrawRedMarkerPrism

```c
void Player_DrawRedMarkerPrism(Player *player, void *camera);
```

Draws the red translucent beam of a player's sight, and its dot when the aim ray has a target.

Behavior:

- When overlayState is nonzero, loads lasers[g_lightingBufferIndex], rewrites the eight vertices of g_playerDeathEffectVertices (alpha 150 and 100) and appends eight triangles to the display list. When aimTarget is set it also draws Fx_DrawRedParticleQuad with dots[g_lightingBufferIndex].

Parameters:

- `player`: Player holding the matrices built by Player_BuildAimMarkerMatrices.
- `camera`: Not used.

### Player_DrawPlayerModel

```c
void Player_DrawPlayerModel(void *player, void *camera);
```

Lights, selects the model for and draws a player's body, plus its sight beam while alternate fire is held.

Behavior:

- Samples world lighting above the player into lighting[g_lightingBufferIndex]. Uses model 102, or when g_gameSettings.local is set the frag tag model for a marker carrier with g_resultExitPending set, else the character model and profile variant. Sets two-cycle mode, fog and clip ratio, draws the actor and calls Player_DrawRedMarkerPrism when the overlay word is nonzero.

Parameters:

- `player`: Player to draw.
- `camera`: View passed to the actor and marker drawing.

### Player_DrawHeldWeapon

```c
void Player_DrawHeldWeapon(void *player, GameplayCamera *camera);
```

Draws the first person weapon model of a player over a freshly cleared depth rectangle.

Behavior:

- Does nothing when selectedAction is -1 or respawnHealth is 0. Otherwise sets texture filtering, clears depth in the rectangle given by the weapon's scopeBounds scaled into the camera view, changes fog and clip settings, and draws actorParts[1].

Parameters:

- `player`: Player whose weapon is drawn.
- `camera`: Camera supplying view size, origin and monochrome flag.

### Weapons_TargetShielded

```c
static inline s32 Weapons_TargetShielded(NavActor *target);
```

Tells whether a target's screen view currently has its shield on.

Behavior:

- Reads target->player.view and its shieldActive field.

Parameters:

- `target`: Target to test; it must be a player, since the player view pointer is read.

Returns: 1 when the view exists and shieldActive is nonzero, otherwise 0.

### Playerai_CanLockTarget

```c
s32 Playerai_CanLockTarget(Player *attacker, NavActor *target);
```

Decides whether the attacker's selected weapon may lock onto a target.

Behavior:

- Weapon 18 accepts player targets (flags 0x300000) with definition flag 0x20, and kind 1 actors with definition flags 0x2400, excluding some animation markers, with a clear eye line. Otherwise kind 4 needs an active target in clear line, kind 11 needs an active, unshielded target outside markers 18 and 38, and every other kind is refused.

Parameters:

- `attacker`: Player whose selectedAction and motion state are used.
- `target`: Candidate target; its definition must be valid.

Returns: 1 when the target can be locked, otherwise 0.

Note: The kind 11 path performs no line of sight test.

### Playerai_ComputeAimRotation

```c
CQuatern Playerai_ComputeAimRotation(DraftAimPlayer *player, DraftAimPlayer **target, CVector3 *targetPosition);
```

Original bug: Only the world candidate loop records the direction used for the rotation axis. When the best target comes from the player list loop, the axis is built from a zero vector, so no turn toward that player is produced.

Finds the lockable target closest to the aim direction inside the weapon's cone and bends the aim toward it.

Behavior:

- Scans the player list (only when frontend settings.local is set) and g_playerAimCandidateActors, keeping the best dot product above the cosine of the scaled weapon angle. Writes the chosen target and its aim point, stores a sine in g_turretAimSine and returns the facing quaternion rotated part of the way to the target.

Parameters:

- `player`: Aiming player.
- `target`: Receives the chosen target, or NULL.
- `targetPosition`: Receives the target's aim point, or zero.

Returns: The bent aim rotation; the default (0, 0, 0, g_playerAimDefaultRotationW) without a target.

### aimAbs

```c
static inline f32 aimAbs(f32 value);
```

Gives the magnitude of a float.

Behavior:

- Returns the value negated when it is below zero, otherwise unchanged.

Parameters:

- `value`: Input value.

Returns: The absolute value.

### Player_BuildAimMarkerMatrices

```c
void Player_BuildAimMarkerMatrices(Player *player, CVector3 *target, CVector3 *normal);
```

Builds the matrices that draw a player's sight: the eye line, the weapon beam and the surface dot.

Behavior:

- Writes beams[], lasers[] and, when a normal is given, dots[] at g_lightingBufferIndex, and sets overlayState to 1. The eye comes from the view position or Player_GetPlayerViewTranslation. The weapon beam runs from actorParts[0].secondaryAttachmentPosition toward aimPoint2, with its height lowered by the eye offset when a view exists.

Parameters:

- `player`: Player whose marker matrices are written.
- `target`: World point where the eye line ends and the dot is placed.
- `normal`: Surface normal that orients the dot, or NULL to leave the dot matrix unchanged.

### Playerai_UpdateAimAndLockMarker

```c
void Playerai_UpdateAimAndLockMarker(AimPlayer *player);
```

Pointer hazard: Reads g_collisionCurrentActor->vecF0 for the dot normal even when the sweep reported no hit.

Updates a player's aim point, target lock and crosshair positions for the frame.

Behavior:

- Casts aim rays from the view, writing aim, target and aim2 and, when enabled, the sight matrices. Chooses the crosshair icon from the weapon and fire mode. Weapons 1 and 18 lock a target through a lockState machine with a delay; other weapons with an active controller only bend player->rotation. Springs the smooth and out positions toward the aim and writes aimModelResource and lockedAimModelResource.

Parameters:

- `player`: Aiming player.

### Playerai_DrawProjectedAimIcon

```c
void Playerai_DrawProjectedAimIcon(PlayerCamera *view, CVector3 *point, s32 icon, f32 frame, f32 scale, f32 size);
```

Draws an aim icon at a projected world point, or at the view centre for the fixed crosshair icons.

Behavior:

- Icons 700, 730, 740 and 751 to 754 go to the viewport centre. Others are drawn only when the point passes the view plane test and projects within 64 pixels of the screen, remapped into the viewport when g_gameSettings.local is set. Draws with OnScreen_DrawSpriteResource.

Parameters:

- `view`: View with viewport and view plane.
- `point`: World point to project.
- `icon`: Sprite resource id.
- `frame`: Sprite frame or animation time.
- `scale`: Half extent used to centre the sprite.
- `size`: Sprite scale factor on both axes.

### Playerai_DrawAimHud

```c
void Playerai_DrawAimHud(Player *player, void *view);
```

Draws a player's lock marker and crosshair unless the mode or state hides them.

Behavior:

- Always advances player->timer. Returns when controllerMode is 0, for a remote-1 profile in frag tag, in pose 39, for gear 2 with weapon 3, or while the frontend is active. Replaces icon 730 in reservedWord798 by 751, 753 or 770 by gear and model, resetting the icon timer, then draws the icons in reservedWord7B8 and reservedWord798, hiding icon 730 by g_playerAimHudEnabled when frontend settings.local is set.

Parameters:

- `player`: Player whose aim icons are drawn.
- `view`: View the icons are drawn in.

### placePlayerLight

```c
static inline void placePlayerLight(struct Player *player, CDLight *light, f32 offsetZ, const f32 *heightScale, const f32 *radius);
```

Enables a dynamic light and positions it relative to a player's aim.

Behavior:

- Rotates (0, 0, offsetZ) by the actor aim, adds the player position, raises it by actor height times *heightScale, and stores the integer coordinates, m_bEnabled = 1 and m_ColorFade = *radius.

Parameters:

- `player`: Player the light follows.
- `light`: Light to fill; MUST NOT be NULL.
- `offsetZ`: Forward offset along the aim.
- `heightScale`: Fraction of the actor height for the light height.
- `radius`: Value stored in m_ColorFade.

### Player_UpdatePlayerEffectLights

```c
void Player_UpdatePlayerEffectLights(struct Player *player, void *actor);
```

Keeps a player's timed and mode dynamic lights allocated, placed and flickering.

Behavior:

- With settings flag 0x4000 it zeroes rangeTimer and keeps light rangeNodes[2], toggling its pattern when actionFlags 0x20 is set; without the flag it releases that light. While rangeTimer is nonzero it keeps lights 0 and 1 and flickers them at random near the end; otherwise it releases them.

Parameters:

- `player`: Player whose lights are updated.
- `actor`: Not used.

### Playerai_DrawAmmoCounters

```c
void Playerai_DrawAmmoCounters(PowerHudPlayer *player, GameplayCamera *view);
```

Draws the three ammo counters of the power HUD and restarts their slide animation when a count changes.

Behavior:

- Starts a mover script for each counter whose count differs from its last value or has its refresh flag set, choosing scripts by Frontend_GetScreenMode, and records the value. When the selected weapon has an ammo icon and weapon is below 18, draws icons 3050 to 3052 with the counts for counters that have an object and state.

Parameters:

- `player`: Power HUD view of the player.
- `view`: Screen view giving size and origin.

### try_jump_Player_UpdateFlyMode

```c
static inline s32 try_jump_Player_UpdateFlyMode(Player *player, BodyPlayerUpdateStandingState *body);
```

Starts a jump from the standing state when input, surface and timers allow it.

Behavior:

- Enters state 5 when chargeEnabled is 0, jumpDelay is at most 11.25, body flags 0xC0000 are clear, the surface has flag 2, actionFlags 0x10 is set and the player has no stun cooldown.

Parameters:

- `player`: Player to test.
- `body`: Body with the flags and surface; its surface MUST NOT be NULL.

Returns: 1 when state 5 was requested, otherwise 0.

### Player_UpdateFlyMode

```c
void Player_UpdateFlyMode(void *player, void *bodyActor);
```

Runs one frame of free flight: steering, thrust, vertical movement and the exit combination.

Behavior:

- Eases body yaw and pitchOffset from the stick, accelerates or decays forward and lateral speed, rises on input 0x10 and falls on 0x2020, adds the frame's motion to previousPosition and updates the floor polygon. When pose is 1 and all of input 0xE000 is held with an 0xE000 action bit, enters state 2 and posts the fly mode off message. Also sets pose 1 from 0 once no 0xE000 input is held, and zeroes lean.

Parameters:

- `player`: Player in fly mode.
- `bodyActor`: Body actor whose yaw, vertical speed and floor are updated.

### Player_UpdateStandingState

```c
void Player_UpdateStandingState(Player *player, BodyPlayerUpdateStandingState *body);
```

Runs one frame of the standing state: view, jump, transition to walking and idle animation.

Behavior:

- Updates weapon sway and view angles (table chosen by crouchDepth over 5.12), may jump to state 5, and enters state 3 on strafe input or forward input (unless chargeEnabled is 2). Unless a listed one-shot animation is unfinished, picks the idle animation: fidgets 1 and 2 for the frag tag model, turn or 0xC0000 flag animations otherwise.

Parameters:

- `player`: Standing player.
- `body`: Body with heading and flags.

Note: After requesting state 3 the function still overwrites the animation.

### Playerai_UpdateWalkingMovement

```c
void Playerai_UpdateWalkingMovement(void *playerContext, void *bodyContext);
```

Runs one frame of ground movement: view, thrust, jump, stop and the walk or strafe animation.

Behavior:

- Eases lean to 0, updates view angles and ground thrust with tables chosen by crouchDepth, and may jump to state 5. When both speeds are 0 enters state 2. Advances soundTime on body flags 0x4000, then picks the animation by model, body flags 0xC0000 and whether forward or lateral speed dominates, letting fire animations 24150 and up play for a set time first.

Parameters:

- `playerContext`: Walking player.
- `bodyContext`: Body with flags and definition.

Note: The step timer is only advanced and wrapped here; no step sound is played. The state change to 2 does not stop the animation selection that follows.

### try_jump_Player_UpdateWadingState

```c
static inline s32 try_jump_Player_UpdateWadingState(Player *player, BodyPlayerUpdateWadingState *body);
```

Starts a jump from the wading state when input, surface and timers allow it.

Behavior:

- Enters state 5 when chargeEnabled is 0, jumpDelay is at most 11.25, body flags 0xC0000 are clear, the surface has flag 2, actionFlags 0x10 is set and the player has no stun cooldown.

Parameters:

- `player`: Wading player.
- `body`: Body with the flags and surface; its surface MUST NOT be NULL.

Returns: 1 when state 5 was requested, otherwise 0.

### Player_UpdateWadingState

```c
void Player_UpdateWadingState(Player *player, BodyPlayerUpdateWadingState *body);
```

Runs one frame of wading: movement, water exit, dive input, camera sway, jump and animation.

Behavior:

- Sets pose 9 when still or 10 when moving, updates view and thrust, and enters state 3 when body flag 0x2000 is gone. Looking down past 40 degrees while moving forward lowers previousPosition.y by 10.24 and sets g_globalGameplayFlags bit 0x100000, otherwise clears it. Writes sway, tries to jump, then sets the animation and plays the stroke sound while moving.

Parameters:

- `player`: Wading player.
- `body`: Body with flags and position.

### Player_UpdateFloatingState

```c
void Player_UpdateFloatingState(Player *player, BodyPlayerUpdateFloatingState *body);
```

Runs one frame of floating in water: view sway, thrust, leaving the water and swim sounds.

Behavior:

- Sets pose 11 when still or 12 when moving, updates view angles, sway and flying thrust. After 2 time units without body flag 0x1000 it plays sound 734, clears surfaced and enters state 2 (body flags 3) or 10. Sets animation 20, 2210 or 2215 by speed and, while moving, plays stroke sounds on a randomised timer.

Parameters:

- `player`: Floating player.
- `body`: Body with flags, stroke counter and position.

### Player_UpdateSwimmingState

```c
void Player_UpdateSwimmingState(Player *player, Player *body);
```

Runs one frame of movement on a surface with body flag 0x100: turning, pitch, strides, jump off and animation.

Behavior:

- Without flag 0x100 it levels the view, backs the player off if InstHdr_GetActorMotionState is 0 and enters state 5. Otherwise steers within limits, may jump off with a displacement, accelerates forward and strafe speeds, moves previousPosition, and at each stride flips the roll side, damps speed and, when g_gameSettings.local is set, plays a surface sound. Sets animation 2620/2630 (24103/24104 for the special table).

Parameters:

- `player`: Player in this state.
- `body`: Body with flags, heading and position.

Note: The tuning symbols read here are the g_playerClimb set.

### Playerai_ResetPlayerAfterDeath

```c
void Playerai_ResetPlayerAfterDeath(Player *player, Player *body);
```

Pointer hazard: The mode 14 player pointer is NULL when none exists among the first 8, yet it is dereferenced or passed to Player_PlacePlayerForRound.

Stops a dead player and offers the death or respawn dialog, reviving the squad when all are down.

Behavior:

- Clears actorMotionWords and sound handles. With g_gameSettings.local, a human gets the dialog for slot 0 to 3, and in an enabled mode with every active player at 0 health, players are placed for a new round by m_nTalsetLives and the mode 14 player. Otherwise a player with a view gets one of two respawn dialogs by respawnHealth.

Parameters:

- `player`: Dead player.
- `body`: Body whose motion words are cleared.

### Playerai_TryStartPlayerSequence

```c
void Playerai_TryStartPlayerSequence(Player *playerActor, void *bodyActor, s32 sequenceType);
```

Plays a scripted camera sequence for a player when the world, player and model allow it.

Behavior:

- Refuses when world visibility is enabled, sequenceFlags has 0x8000, there are 2 or more players, the type is 12, or the model record forbids it (0x1000000, or 0x80000 except types 20, 30, 40). Stores the result in shortSequenceState. If allowed, type 50 saves view bytes, and the track is requested for g_playerSequenceActor. In all cases copies the scale of actor definition 3141, when found, into the player.

Parameters:

- `playerActor`: Player with the model pointer, view and scale.
- `bodyActor`: Not used.
- `sequenceType`: Cinema track type.

### Playerai_UpdateTravelSequence

```c
void Playerai_UpdateTravelSequence(Player *player, void *body);
```

Flies a player along an arc to a travel target while turning to the travel heading.

Behavior:

- Updates view angles. With a target in effectModel, advances travelElapsed, turns heading and actorParts[1].yaw toward modelDistance by the shorter way, and while elapsed is below duration times 15 sets previousPosition on a parabola from effectPosition to the target. Without a target or when time is up, enters state 2.

Parameters:

- `player`: Travelling player.
- `body`: Body passed to the view update and state change.

### Playerai_UpdateMountedMovement

```c
void Playerai_UpdateMountedMovement(Player *player, Player *body);
```

Runs one frame of riding a mount: steering with gait sway, charge input, thrust, shake and seat offset.

Behavior:

- Eases body heading and lean from the stick and a ride wave and updates view angles. Input 0x8 requests mount state 46 and sets speed. Accumulated travel past a threshold damps speed (except in state 46) and shakes the view. Applies one of two thrust tables by speed sign, and for kind810 310 computes a rotated seat offset.

Parameters:

- `player`: Riding player; mount MUST NOT be NULL.
- `body`: Body with heading and position.

### Playerai_UpdateHazardDamage

```c
void Playerai_UpdateHazardDamage(Player *player);
```

Pointer hazard: When held is not a type 1 actor with flags 0x300000, the local owner pointer is NULL and owner->options is still read.

Keeps a player held by an actor until its timer ends, then releases and damages it.

Behavior:

- With a view, about one frame in five flashes the screen and starts an emitter. Counts down actorParts[0].holdTime; at expiry or zero health clears weaponFlags 0x800000, enters state 2, clears held and applies damage from the holder: 0x30200 if its options have 0x200, else 0x4600, with damage flags 128.

Parameters:

- `player`: Held player; held MUST NOT be NULL.

### Playerai_UpdateTargetFacing

```c
void Playerai_UpdateTargetFacing(void *player, void *body);
```

Turns a player's body toward an auto aim target while alternate fire is held.

Behavior:

- Updates view angles. When overlay is set and Playerai_ComputeAimRotation finds a target within the distance limit whose sweep is clear or hits the target, eases body yaw to the target's horizontal angle, adding a period to one angle to avoid turning the long way.

Parameters:

- `player`: Player facing the target.
- `body`: Body whose yaw is turned.

### findModel

```c
static inline PlayerModelDefinition *findModel(s32 kind, s32 id);
```

Looks up an actor definition in g_world by kind and id.

Behavior:

- Calls Scene_FindActorDefinition and casts the result to a player model definition.

Parameters:

- `kind`: Definition kind, or -1 as passed for the generic fallback.
- `id`: Definition id, or -1 as passed for the generic fallback.

Returns: The definition, or NULL when the lookup finds none.

### startHealth

```c
static inline s32 startHealth(Player *player);
```

Computes the health a player starts with.

Behavior:

- In an enabled mode with an enabled profile, characters 11 and 12 get 0x19000 and 13 and 14 get 76800; otherwise uses the definition's startHealth shifted by 8. Adds g_characterHealthBonuses[slot] for a human when controllerMode is 1.

Parameters:

- `player`: Player with definition and profile set.

Returns: Health in 24.8 fixed point.

### Playerai_InitializePlayerHealth

```c
void Playerai_InitializePlayerHealth(Player *player);
```

Pointer hazard: The result of the last fallback lookup is dereferenced without a NULL check.

Binds a player to its model definition and sets its body scale and starting health.

Behavior:

- Looks up kind 11 by player->state (id 19 for a frag tag carrier), falling back to (11, -1) and (-1, -1), stores definition and scale, then writes health and actorParts[0].active: 2560 for a frag tag carrier, else the starting health, also setting playerId to -1.

Parameters:

- `player`: Player to initialize.

Note: The frag tag path returns before playerId is written.

### Player_AllocPlayerList

```c
void Player_AllocPlayerList(PlayerList *list, int count);
```

Pointer hazard: The allocation result is not checked for NULL.

Allocates one zeroed block holding the player records and their AI records and links them.

Behavior:

- Allocates from the resource cache, stores handle, count and players in the list, clears both arrays and points each player's controller at its AI record.

Parameters:

- `list`: List that receives the allocation.
- `count`: Number of players.

### Player_UpdateWorldPlayers

```c
void Player_UpdateWorldPlayers(struct WorldWeaponsUpdateWorldPlayers *world);
```

Runs the per-frame update of every player, the pause triggers and the round rules.

Behavior:

- Does nothing in round states 8 and 11. Advances world->spin by 5 (mod 360); for each player builds controller state, builds eye markers in team modes, updates movement unless the clock is paused and updates the camera. Then handles sequence skip and the pause frontend on start, updates round limits, frag tag selection and waiting players, and restores g_frameElapsedTime.

Parameters:

- `world`: World with the player list and spin counter.

### Player_BuildPlayerOrientation

```c
void Player_BuildPlayerOrientation(Player *player, CQuatern *output);
```

Builds the world orientation of a player from its view angles, sway and base orientation.

Behavior:

- Combines pitch (pitchOffset + sway[0] - pitchBias), yaw (heading + kickYaw + sway[1]), the player's orientation and roll (lean + sway[2]) into one quaternion. Uses g_turretAimSine as scratch.

Parameters:

- `player`: Player whose angles are read.
- `output`: Receives the orientation.

### Player_BuildPlayerViewTransform

```c
void Player_BuildPlayerViewTransform(Player *player, f32 out[4][4]);
```

Builds the camera matrix at a player's eye from its view angles and position.

Behavior:

- Eye height is baseHeight + cameraOffset - crouchDepth, at least 40.96. Composes view rotation (pitch, yaw, roll with sway), the height lift, the player's orientation and the position including sideOffset and forwardOffset. Uses g_turretAimSine as scratch.

Parameters:

- `player`: Player whose view is built.
- `out`: Receives the 4x4 transform.

### Playerai_ApplyStun

```c
void Playerai_ApplyStun(Player *player, f32 amount);
```

Adds stun time to a player, up to 75, unless it is protected.

Behavior:

- Ignored for zero amount, stun already at 75, damageCooldown, the Bastille shield or reactionFlags 0x8000. Adds amount times 15 to cooldown, requests state 2 on the weapon part, cancels alternate fire (entering state 2 if alive), clears weaponFlags 0x01000000 and starts or refreshes the screen effect on the player's view.

Parameters:

- `player`: Player to stun.
- `amount`: Stun in units of 15 cooldown time.

Note: In VERSION_DE and VERSION_EU_X the shield also requires a nonzero controls->team.
Note: The fade's last colour argument is cooldown - 22.5 cast through u32, which is negative for small stuns.

### Playerai_FindHighestScoringPlayerIndex

```c
s32 Playerai_FindHighestScoringPlayerIndex(struct CPlayerPool_t *game);
```

Finds which of five teams has the most kills.

Behavior:

- Sums each active player's kills[] against the other 7 slots into its profile's team total and picks the highest, keeping the lowest team index on a tie.

Parameters:

- `game`: Player pool with the active list and player array.

Returns: Team index 0 to 4; 0 also when no kills exist or as soon as any player has team 0xFF.

### Playerai_SelectCharacterSound

```c
s32 Playerai_SelectCharacterSound(struct Player *player, s32 baseSoundId);
```

Converts a base voice sound id into the variant for the player's model or character.

Behavior:

- Adds an offset: for the frag tag model by m_nFragTagSkin, for the two ids before g_fragTagModelId 400 and 1000, otherwise by profile->character. An out of range skin or character is reset to 0 in place.

Parameters:

- `player`: Player whose model and profile are read.
- `baseSoundId`: Sound id of the base variant.

Returns: The base id plus the offset.

### Playerai_DrawAimMarker

```c
void Playerai_DrawAimMarker(Player16C0 *player);
```

Draws the green translucent pyramid marker of a living player.

Behavior:

- When alive is nonzero, loads markers[0] while the frontend is active or markers[g_lightingBufferIndex] otherwise, rewrites the five vertices of g_playerAimMarkerVertices and appends four triangles.

Parameters:

- `player`: Player with the marker matrices.

### Playerai_CreditDamageSource

```c
void Playerai_CreditDamageSource(Player *damagedPlayer, TransientPlayerDamagePacket *damagePacket);
```

Resolves who dealt a damage packet and rescales or cancels its damage accordingly.

Behavior:

- Takes the source's linked player, a projectile owner (or its linked player for object 1036), or the damaged player when there is no source. Scales self hits from own projectiles, scales damage from computer players by difficulty (invalid values reset to 0), and zeroes same-team damage in team play when multiplayerRuleBytes[0] is 0 and either side is human.

Parameters:

- `damagedPlayer`: Player taking the damage.
- `damagePacket`: Packet whose amount is modified in place.

Note: Self and sourceless damage credit the damaged player, so the same-team test also zeroes it for humans.

### Playerai_RotatePlayerPoseBuffers

```c
void Playerai_RotatePlayerPoseBuffers(struct CPlayerPool_t *playerPool);
```

Advances the pose matrix buffers of every active player before the frame is built.

Behavior:

- Marks the pool resource in use, then for each active player rotates the buffers of the body and actorParts[1], calls Playerai_DrawCachedModelAndShadow without shadow and, when g_gameSettings.local is set, builds the animated pose.

Parameters:

- `playerPool`: Player pool with the active list.

### Playerai_UpdatePlayerRenderResources

```c
void Playerai_UpdatePlayerRenderResources(struct CPlayerPool_t *playerPool, void *world);
```

Registers the interactable players in the world's per-frame object lists.

Behavior:

- Zeroes eyeHeight of both parts of each active player. When InstHdr_CanActorReceiveInteraction accepts it, appends the player to two world lists, with limits of 512 and 128 entries.

Parameters:

- `playerPool`: Player pool with the active list.
- `world`: World that owns the two lists and their counts.

### Playerai_DrawPlayersForCamera

```c
void Playerai_DrawPlayersForCamera(void *world, void *view);
```

Draws the player bodies visible to one view, omitting the view's own player in first person.

Behavior:

- Inside a model batch, calls Player_DrawPlayerModel for each listed player unless its view is this view, bobSuppressed is not 1 and cinema sequence flag two is clear.

Parameters:

- `world`: World with the player list.
- `view`: View being drawn.

### Playerai_DrawViewPlayer

```c
void Playerai_DrawViewPlayer(void *world, void *view);
```

Draws the first person weapon of the player that owns a view.

Behavior:

- For each listed player with this view, when bobSuppressed is 0 and its model is not the frag tag model, calls Player_DrawHeldWeapon.

Parameters:

- `world`: World with the player list.
- `view`: View being drawn.

Note: In VERSION_US_REV1 nothing is drawn unless g_playerViewRenderingEnabled is nonzero.

### Playerai_UpdateViewPlayerProjection

```c
void Playerai_UpdateViewPlayerProjection(void *roundContext, void *entity);
```

Sets up a view's projection and draws the HUD of the player using it.

Behavior:

- Calls Gsky_LoadProjectionMatrix, then Player_DrawHeadsUpDisplay for each player whose camera is the entity.

Parameters:

- `roundContext`: Round with the player list.
- `entity`: Camera being drawn.

Note: In VERSION_US_REV1 nothing happens unless g_playerViewRenderingEnabled is nonzero.

### Playerai_DrawViewMatchCountdown

```c
void Playerai_DrawViewMatchCountdown(void *roundContext, void *viewState);
```

Draws the match countdown on a view.

Behavior:

- Forwards both arguments to Player_DrawMatchCountdown.

Parameters:

- `roundContext`: First argument of Player_DrawMatchCountdown, which does not use it.
- `viewState`: View the countdown is drawn on.

### Playerai_GetFirstPlayer

```c
int Playerai_GetFirstPlayer(void *world);
```

Gives the head of the player list for iteration.

Behavior:

- Reads the head field of the context.

Parameters:

- `world`: Context holding the list.

Returns: Address of the first player, or 0 when the list is empty.

### Playerai_FindTransientPlayer

```c
void *Playerai_FindTransientPlayer(struct Context *context);
```

Finds the player currently carrying the frag tag marker.

Behavior:

- Returns nothing while frag tag is on and m_FragTagFlipTimer is nonzero; otherwise scans the list for profile->bonus equal to 1.

Parameters:

- `context`: Context with the player list head.

Returns: The first such player, or NULL.

### Playerai_FindNearestPlayer

```c
void *Playerai_FindNearestPlayer(void *world, CVector3 point);
```

Finds the player closest to a world point.

Behavior:

- Compares squared distances of all listed players, alive or not, against the limit (&g_playerDamageAndDistanceConstants)[1].

Parameters:

- `world`: World with the player list.
- `point`: Point to measure from.

Returns: The nearest player inside the limit, or NULL.

### Playerai_FindNearestLivePlayer

```c
void *Playerai_FindNearestLivePlayer(struct Context *context, CVector3 position, void *excludedPlayer);
```

Finds the closest player with health, ignoring one player.

Behavior:

- Compares squared distances against g_playerNearestLiveDistanceLimit.

Parameters:

- `context`: Context with the player list head.
- `position`: Point to measure from.
- `excludedPlayer`: Player to skip; may be any pointer not in the list.

Returns: The nearest qualifying player, or NULL.

### Player_GetPlayerIndex

```c
s32 Player_GetPlayerIndex(void *world, unsigned int playerAddress);
```

Pointer hazard: The address is not range checked.

Converts a player record address into its array index.

Behavior:

- Divides the byte offset from m_Players by the 5864 byte record size.

Parameters:

- `world`: Player pool holding the array base.
- `playerAddress`: Address of a record in that array.

Returns: The index of the record.

### Playerai_FindPlayerByController

```c
void *Playerai_FindPlayerByController(char *object, s32 controllerAddress);
```

Finds the player that owns a given controller.

Behavior:

- Compares each listed player's weaponAnimation pointer with the address.

Parameters:

- `object`: Round with the player list.
- `controllerAddress`: Controller address to match.

Returns: The player, or NULL.

### Playerai_GetPlayerByIndex

```c
void *Playerai_GetPlayerByIndex(void *world, u32 playerIndex);
```

Returns the player at a position in the list.

Behavior:

- Walks the list, only for indices below 8.

Parameters:

- `world`: Context with the player list head.
- `playerIndex`: Zero based list position.

Returns: The player, or NULL for an index of 8 or more or beyond the end of the list.

### Playerai_GetPlayerByViewIndex

```c
void *Playerai_GetPlayerByViewIndex(struct Context *context, u32 viewPlayerIndex);
```

Returns the nth player that owns a screen view.

Behavior:

- Counts, in list order, players whose camera exists and has messageList.flag equal to 0.

Parameters:

- `context`: Context with the player list head.
- `viewPlayerIndex`: Zero based index among those players, below 8.

Returns: The player, or NULL when there is none.

### Playerai_BeginRoundEnd

```c
int Playerai_BeginRoundEnd(char *forcePlayerList);
```

Starts the round end once a player has flagged it and nothing blocks it.

Behavior:

- Refuses during a cinema sequence or its window, with a frozen world, or unless counters state is 0 and elapsed is nonzero. Counts profiles with roundFlags[1] equal to 1 and, if any, sets state to 1 and elapsed to 0.

Parameters:

- `forcePlayerList`: Player list to scan.

Returns: 1 when the round end was started, otherwise 0.

### Playerai_EndRound

```c
void Playerai_EndRound(void *roundContext);
```

Ends the running round and puts every player into the round end state.

Behavior:

- Does nothing unless counters elapsed and state are both 0. Sets controller mode 0. In team play sets round to 1 and enters state 21 only if round was 0; otherwise sets elapsed to 1 and enters state 21. Then raises g_playerRoundEndSignal and sets playerStateDirty to 0 and roundFlags[1] on every player.

Parameters:

- `roundContext`: Round with the player list.

### Playerai_FindPlayerWithMarker

```c
void *Playerai_FindPlayerWithMarker(char *object);
```

Finds the first player holding or assigned the frag tag marker.

Behavior:

- Matches profile->bonus equal to 1 or profile->state90 equal to 1.

Parameters:

- `object`: Context with the player list head.

Returns: The player, or NULL.

### Playerai_ResetPlayerControllers

```c
void Playerai_ResetPlayerControllers(struct Context *object);
```

Pointer hazard: Each player's weaponAnimation controller pointer is used without a NULL check.

Stops all rumble on every player's controller.

Behavior:

- For each player frees the controller's rumble pool nodes and clears its `pakAmount`.

Parameters:

- `object`: Context with the player list head.

### Playerai_SetAllPlayerTimeScales

```c
void Playerai_SetAllPlayerTimeScales(char *object, f32 timeScale);
```

Applies one time scale to every player.

Behavior:

- Writes the timeScale field of each listed player.

Parameters:

- `object`: Menu data block with the player list.
- `timeScale`: Factor to store.

### Playerai_CountLocalActivePlayers

```c
s32 Playerai_CountLocalActivePlayers(struct Context *context);
```

Counts the human players whose sixth ammo entry is nonzero.

Behavior:

- Scans the list for ammo[5] != 0 with computer == 0.

Parameters:

- `context`: Context with the player list head.

Returns: The number of matching players.

### Playerai_SetTrackedRecordValue

```c
void Playerai_SetTrackedRecordValue(PlayerHudEffect *record, int newValue);
```

Stores a value in a record and marks when the same value is set again.

Behavior:

- Sets flags to 1 when owner already equals the new value, then writes owner. The flag is never cleared here.

Parameters:

- `record`: Record to change.
- `newValue`: Value to store in owner.

### Playerai_StopActiveEffect

```c
void Playerai_StopActiveEffect(Shared_Effect *effect);
```

Asks a running effect to end.

Behavior:

- Changes state to 3 when it is neither 0 nor already 3.

Parameters:

- `effect`: Effect to stop.

### Playerai_UpdateHeldWeaponPose

```c
void Playerai_UpdateHeldWeaponPose(void *player);
```

Animates the held weapon part and keeps it attached to the player.

Behavior:

- Updates the actorParts[1] controller and, when not stunned, its root displacement, restoring g_frameElapsedTime afterwards. Clears animationPending if the animation id changed, then copies position, yaw, floor model and rotation from the player to the part.

Parameters:

- `player`: Player whose weapon part is updated.

### Playerai_GetSequenceFade

```c
f32 Playerai_GetSequenceFade(Player *rampState);
```

Computes the remaining fade from a player's recovery time.

Behavior:

- Returns 1 - min((recoveryTime - 285) / 15, 1), or 0 when collisionState is nonzero.

Parameters:

- `rampState`: Player with recoveryTime and collisionState.

Returns: 1 at recovery time 285 falling to 0 at 300 and beyond.

Note: There is no upper clamp: recovery times below 285 give values above 1.

### Playerai_GetWeaponFireMode

```c
s32 Playerai_GetWeaponFireMode(AimPlayer *aimPlayer, s32 weaponId);
```

Pointer hazard: weaponId is not bounds checked.

Selects the fire mode value of a weapon for the player's action mode.

Behavior:

- Returns primaryFireMode when weaponActionMode is 1, otherwise alternateFireMode, from g_weaponInfoByType[weaponId].

Parameters:

- `aimPlayer`: Player with the action mode.
- `weaponId`: Weapon table index.

Returns: The selected fire mode value.

### Playerai_GetWeaponClassId

```c
s32 Playerai_GetWeaponClassId(Player *player, s32 weaponId);
```

Pointer hazard: weaponId is not bounds checked.

Gives the ammo class a weapon uses with the player's current gear.

Behavior:

- Reads weaponClass when gear is 1, otherwise alternateClass.

Parameters:

- `player`: Player with the gear.
- `weaponId`: Weapon table index.

Returns: The class id, or -1 when the weapon has none.

### Playerai_GetWeaponAmmo

```c
s32 Playerai_GetWeaponAmmo(void *actor, s32 weaponId);
```

Pointer hazard: weaponId is not bounds checked.

Gives the ammo the player has for a weapon.

Behavior:

- Resolves the ammo class by gear and reads ammo[class]. Weapon 1 reports no count when owned.

Parameters:

- `actor`: Player whose ammo is read.
- `weaponId`: Weapon table index.

Returns: The ammo count, or -1 for owned weapon 1 or a weapon without an ammo class.

### Playerai_GetSelectedAmmoIcon

```c
s32 Playerai_GetSelectedAmmoIcon(void *player);
```

Pointer hazard: selectedAction indexes the weapon table without a check, including the value -1.

Gives the HUD icon for the ammo of the selected weapon.

Behavior:

- Resolves the ammo class of selectedAction by gear and looks it up in g_ammoClassIconIds.

Parameters:

- `player`: Player with the selected weapon.

Returns: The icon id, or -1 when the weapon has no ammo class.

### Player_GetMaxHealth

```c
s32 Player_GetMaxHealth(void *player);
```

Gives the health cap of a player for its character and mode.

Behavior:

- In an enabled mode with an enabled profile, characters 11 and 12 cap at 0x19000 and 13 and 14 at 76800; otherwise the definition health shifted by 8. Adds the slot bonus for a human when controllerMode is 1.

Parameters:

- `player`: Player with definition and profile set.

Returns: Maximum health in 24.8 fixed point.

### Player_GetAmmoCapacity

```c
int Player_GetAmmoCapacity(PlayerWeaponsGetAmmoCapacity *player, int slot);
```

Pointer hazard: Other slot values are not bounds checked.

Gives how much of one ammo type a player may carry.

Behavior:

- Outside controllerMode 1 returns the loadout capacity. In mode 1 returns the base table value plus, for humans and slots 0 to 2, the character profile bonus.

Parameters:

- `player`: Player whose loadout and profile are read.
- `slot`: Ammo slot index, or -1 for none.

Returns: The capacity, or 0 for slot -1.

### Playerai_IsHealthBelowThreshold

```c
int Playerai_IsHealthBelowThreshold(struct Player *object, s32 choiceId);
```

Tests whether a player is below 100 health.

Behavior:

- Compares health with 25600 (24.8 fixed point).

Parameters:

- `object`: Player to test.
- `choiceId`: Not used.

Returns: 1 when below, otherwise 0.

### Playerai_GetObjectOwnerHeight

```c
f32 Playerai_GetObjectOwnerHeight(void *actorObject);
```

Gives the eye reference height derived from an object's owner record.

Behavior:

- Returns the owner height times g_playerOwnerHeightScale, or g_playerDefaultOwnerHeight without an owner.

Parameters:

- `actorObject`: Object with the owner pointer.

Returns: The height in world units.

### Playerai_GetDefinedActorHeight

```c
f32 Playerai_GetDefinedActorHeight(LevelActor *actor);
```

Gives an actor's height, with a fallback for actors without a definition.

Behavior:

- Returns Gobjinst_GetActorHeight when definition is set, else g_playerUndefinedActorHeight.

Parameters:

- `actor`: Actor to measure.

Returns: The height in world units.

### Playerai_SetPositionAndFloor

```c
int Playerai_SetPositionAndFloor(void *player, void *newPosition);
```

Pointer hazard: Scene_FindFloorPolygon is called through a one argument cast; its point argument is never passed explicitly and relies on the second argument register still holding newPosition.

Teleports a player and its weapon part to a position and floor polygon.

Behavior:

- Looks up the floor polygon, then writes position and floor to the player and actorParts[1], even when no floor was found.

Parameters:

- `player`: Player to move.
- `newPosition`: Destination CVector3.

Returns: 1 when a floor polygon was found, otherwise 0.

### Playerai_StartPrimaryAttachedSound

```c
void Playerai_StartPrimaryAttachedSound(Player *actor, s32 soundId);
```

Plays a sound that follows the player in its primary voice slot.

Behavior:

- Unless the world is frozen or the clock paused, stops firstHandle and stores a new spatial sound that tracks the camera position, or the player position without a camera.

Parameters:

- `actor`: Player that emits the sound.
- `soundId`: Sound id.

### Playerai_StopPrimaryAttachedSound

```c
void Playerai_StopPrimaryAttachedSound(void *player);
```

Silences the player's primary attached sound.

Behavior:

- Stops the voice in firstHandle and clears the handle.

Parameters:

- `player`: Player whose sound stops.

### Playerai_StartSecondaryAttachedSound

```c
void Playerai_StartSecondaryAttachedSound(Player *actor, s32 soundId);
```

Plays a sound that follows the player in its secondary voice slot.

Behavior:

- Unless the world is frozen or the clock paused, stops secondHandle and stores a new spatial sound that tracks the camera position, or the player position without a camera.

Parameters:

- `actor`: Player that emits the sound.
- `soundId`: Sound id.

### Playerai_StopSecondaryAttachedSound

```c
void Playerai_StopSecondaryAttachedSound(void *player);
```

Silences the player's secondary attached sound.

Behavior:

- Stops the voice in secondHandle and clears the handle.

Parameters:

- `player`: Player whose sound stops.

### Playerai_StartTransitionState

```c
void Playerai_StartTransitionState(void *player, s32 transitionParameter);
```

Sends a player into state 16 with a parameter for it.

Behavior:

- Stores transitionParameter, then calls Player_SetPlayerState with state 16.

Parameters:

- `player`: Player to change.
- `transitionParameter`: Value the state reads.

### Player_SetPlayerResetPosition

```c
void Player_SetPlayerResetPosition(void *actorObject, CVector3 *newResetPosition);
```

Sends a player into state 17 with the position it is to be reset to.

Behavior:

- Copies the position into resetPosition, then calls Player_SetPlayerState with state 17.

Parameters:

- `actorObject`: Player to change.
- `newResetPosition`: Position to copy.

### Player_TransformPointByViewOrOwnerMatrix

```c
void Player_TransformPointByViewOrOwnerMatrix(void *player, CVector3 *point);
```

Converts a point from a player's view space to world space.

Behavior:

- Uses the viewOrient matrix of transformOwner when set, otherwise builds the player's view transform.

Parameters:

- `player`: Player supplying the transform.
- `point`: Point transformed in place.

### Playerai_AddCappedEventCounter

```c
void Playerai_AddCappedEventCounter(void *player, s32 increment);
```

Raises the player's pendingBonus counter without letting it exceed 100.

Behavior:

- Adds in 16 bits, then clamps the stored value to 100.

Parameters:

- `player`: Player whose counter changes.
- `increment`: Amount to add.

Note: The sum wraps at 65536 before the clamp.

### Player_GetPlayerViewTranslation

```c
void Player_GetPlayerViewTranslation(void *player, f32 *origin);
```

Gives the world position of a player's eye.

Behavior:

- Builds the view transform and extracts its translation.

Parameters:

- `player`: Player whose view is built.
- `origin`: Receives three floats.

### Playerai_IsPlayerInactive

```c
int Playerai_IsPlayerInactive(struct Player *player);
```

Tests whether a player is out of health.

Behavior:

- Compares health with 0.

Parameters:

- `player`: Player to test.

Returns: 1 when health is 0, otherwise 0.

### Playerai_IsAlternateFireHeld

```c
int Playerai_IsAlternateFireHeld(struct Player *object);
```

Reports the player's alternate fire marker.

Behavior:

- Returns the overlay word.

Parameters:

- `object`: Player to read.

Returns: Nonzero while alternate fire is held, otherwise 0.

### Player_ReleasePlayerParticleEmitters

```c
void Player_ReleasePlayerParticleEmitters(s32 actor);
```

Ends the particle emitters that belong to an actor.

Behavior:

- Calls Particle_ReleaseOwnerEmitters on g_actorParticleEffectSystem.

Parameters:

- `actor`: Address of the owning actor.

### buildForceMarkerTransform

```c
static inline void buildForceMarkerTransform(Player *player, s32 attract, CVector3 *normal);
```

Orients and stores the matrix of a force marker on a surface.

Behavior:

- Builds a matrix along the normal, places it 5.12 units off aimPosition, swaps up and forward and writes transform1600. Compiled only outside VERSION_EU and VERSION_EU_X.

Parameters:

- `player`: Player that owns the marker.
- `attract`: Not used.
- `normal`: Surface normal.

### Playerai_ToggleForceMarker

```c
void Playerai_ToggleForceMarker(Player *player, s32 attract);
```

Places a force marker at the aim point, or removes the one already placed.

Behavior:

- Only when aimTarget is nonzero. With zoom above 0, clears it. Otherwise copies aimPoint, stores the mode, sets the 150 unit timer and builds the marker matrix. Plays sound 1400 and posts the matching message when the player has a camera. Not compiled in VERSION_EU and VERSION_EU_X.

Parameters:

- `player`: Player toggling the marker.
- `attract`: Nonzero for an attract marker, zero for repulse.

### Playerai_FindNearestForceMarker

```c
void *Playerai_FindNearestForceMarker(ForcePlayerList *forcePlayerList, void *position);
```

Finds the player whose force marker is closest to a point.

Behavior:

- Considers players with nonzero actorState and zoom, comparing squared distance to aimPosition.

Parameters:

- `forcePlayerList`: Player list to scan.
- `position`: Point to measure from.

Returns: The owner of the nearest marker, or NULL when none is placed.

### Playerai_BuildForceMarkerTransform

```c
void Playerai_BuildForceMarkerTransform(char *actorView, s32 markerContext, CVector3 *direction);
```

Rebuilds the matrix of a player's force marker for a surface direction.

Behavior:

- Builds a matrix along the direction, places it 5.12 units off aimPosition, swaps up and forward and writes transform1600.

Parameters:

- `actorView`: Player that owns the marker.
- `markerContext`: Not used.
- `direction`: Surface direction.

### Playerai_HasForceMarker

```c
int Playerai_HasForceMarker(char *object);
```

Tests whether a player has a live force marker.

Behavior:

- Checks that the zoom timer is above 0.

Parameters:

- `object`: Player to test.

Returns: 1 when a marker exists, otherwise 0.

### Playerai_DrawForceMarker

```c
void Playerai_DrawForceMarker(char *player);
```

Queues the model of a player's force marker for drawing.

Behavior:

- Uses model 3204 when forceMarkerModelSelector is nonzero, else 3205, and queues it with transform1600 when the model is found.

Parameters:

- `player`: Player that owns the marker.

### Playerai_ClearDamageTimers

```c
void Playerai_ClearDamageTimers(s32 player);
```

Cancels all damage over time effects on a player.

Behavior:

- Zeroes m_FramesRemaining of the five timer slots.

Parameters:

- `player`: Address of the player record.

### Playerai_ResetDamageTimers

```c
void Playerai_ResetDamageTimers(s32 playerAddress);
```

Cancels all damage over time effects on a player, as done when it dies.

Behavior:

- Zeroes m_FramesRemaining of the five timer slots.

Parameters:

- `playerAddress`: Address of the player record.

### Playerai_StartDamageTimer

```c
void Playerai_StartDamageTimer(PlayerEffectTimerSet *obj, float target, float rate, int kind, int tag);
```

Starts a damage over time effect in a free timer slot.

Behavior:

- Fills the first of five slots with no time left: source, total damage, zero issued, inflator flag, duration of rate times g_playerDamageTimerDurationScale and damage per frame. Does nothing when all slots are busy.

Parameters:

- `obj`: Player record viewed as its timer set.
- `target`: Total damage to deal.
- `rate`: Duration before scaling; MUST NOT be 0.
- `kind`: Damage source address, stored for crediting.
- `tag`: Nonzero marks an inflator effect, which also feeds the reaction reserve.

### Playerai_UpdateReactionReserve

```c
void Playerai_UpdateReactionReserve(void *player);
```

Lets a living player's reserve drift back to its resting value.

Behavior:

- When health is nonzero, moves reserve toward g_playerReactionReserveTarget by g_playerReactionReserveApproachRate.

Parameters:

- `player`: Player to update.

### Playerai_AddReactionReserve

```c
void Playerai_AddReactionReserve(void *actorObject, f32 amount, void *source);
```

Raises a player's reserve and damages the player when it reaches the maximum.

Behavior:

- Adds the amount, clamped to gReactionReserveMaximum. At the maximum applies a packet of 0x40000 damage with damage flags 128 from the source.

Parameters:

- `actorObject`: Player whose reserve rises.
- `amount`: Amount to add.
- `source`: Damage source recorded in the packet.

### Player_StartSourceEffect

```c
void Player_StartSourceEffect(void *actor, void *effectSource);
```

Arms the delayed effect of a source on a player and tells the victim about it.

Behavior:

- Ignored while pending is nonzero. Plays sound 2885, sets pending and effectSource, and posts a start message to the camera. For a player source (kind 1, flags 0x300000) also posts its name, formatted into effectPayload, and a final message. Playerai_UpdateDelayedDamage deals the damage when pending runs out.

Parameters:

- `actor`: Player that receives the effect.
- `effectSource`: Source of the effect, may be NULL.

Note: VERSION_EU and VERSION_EU_X pick the texts by settings language; other builds use entry 0.

### Playerai_UpdateDelayedDamage

```c
void Playerai_UpdateDelayedDamage(void *player);
```

Counts down a player's pending effect and deals its damage at expiry.

Behavior:

- Subtracts g_frameElapsedTime from pending while positive. On reaching 0, unless settings flag 1 is set, applies damage of actorParts[0].active plus 6400 with damage flags 0x4000 from effectSource.

Parameters:

- `player`: Player with the pending effect.

Note: If settings flag 1 is set on the expiry frame the damage is dropped, not deferred.

### Playerai_HasActiveCamera

```c
int Playerai_HasActiveCamera(void *object);
```

Tell whether the shield of the camera that follows the player is active.

Behavior:

- Reads camera->shieldActive of the player. Writes nothing.

Parameters:

- `object`: Player record; MUST NOT be null. Its camera pointer may be null.

Returns: 1 when a camera exists and its shieldActive field is nonzero, otherwise 0.

### Player_IsClockPaused

```c
int Player_IsClockPaused(void);
```

Tell whether the game session clock is paused.

Behavior:

- Reads g_gameSession.clockPaused. Writes nothing.

Returns: 1 when clockPaused is nonzero, otherwise 0.

### Playerai_LoadActorModel

```c
void Playerai_LoadActorModel(void *actor);
```

Pointer hazard: The result of the last fallback lookup is dereferenced without a null check.

Bind the player to its model definition and adopt that definition's scale.

Behavior:

- Looks up a type 11 definition in g_world for the player's state field, using id 19 instead when frag tag is on and profile->bonus is 1. Falls back to any type 11 definition, then to any definition. Stores the result in definition and copies its scaleX, scaleY and scaleZ into the actor scale.

Parameters:

- `actor`: Player record; MUST NOT be null and MUST have a valid profile when frag tag is on.

### Playerai_UpdateCharacterModel

```c
void Playerai_UpdateCharacterModel(void *actor);
```

Give the player's body instance the model that fits the current rules and character.

Behavior:

- Picks model 102 when g_gameSettings.local is 0, else g_fragTagModelId when fragTagEnabled is set and profile->bonus is nonzero, else g_characterModelIds[definition->character]. Only that last case also copies profile->variant into playerId. Applies the model through Scene_ChangeInstanceModel with the current animation.

Parameters:

- `actor`: Player record; MUST have a valid profile, and a definition when the character model is selected.

### Playerai_UpdateHeldWeaponModel

```c
void Playerai_UpdateHeldWeaponModel(Player *actor);
```

Pointer hazard: selectedAction is not range checked and weaponAnimationTable is not null checked.

Match the held weapon instance to the selected weapon.

Behavior:

- Adds 23 to the weapon's model id for a computer player while transitionActive is 0. Otherwise adds 0 when g_playerWeaponClassMode is 1 and 23 when it is not. Applies the model to actor->weaponModel through Scene_ChangeInstanceModel with weaponAnimationTable->defaultAnimation.

Parameters:

- `actor`: Player whose weaponModel is updated; selectedAction indexes g_weaponInfoByType.

### Playerai_DrawCachedModelAndShadow

```c
void Playerai_DrawCachedModelAndShadow(void *actorIn, s32 shadowMode);
```

Pointer hazard: The controller pointer is not checked before its camera is read.

Refresh a player's model bounds from its cached resource and optionally draw its blob shadow.

Behavior:

- Does nothing unless actor flag 0x40000 is set. Requests the actor resource from the cache, updates the model bounds from section 0 of the pack and, when shadowMode is nonzero and the owning player has a camera, calls GameObject_DrawBlobShadow with the horizontal offset from the actor to the camera. Unlocks the resource afterwards.

Parameters:

- `actorIn`: Actor record whose controller field points to the player; MUST NOT be null.
- `shadowMode`: 0 draws no shadow; any other value is passed to GameObject_DrawBlobShadow as its raised flag.

### Playerai_SetInheritedMotionFlags

```c
void Playerai_SetInheritedMotionFlags(void *player, void *source, s32 enabled);
```

Run the damage and drain effects selected by the motion state bits of a source surface or actor.

Behavior:

- Does nothing when enabled is 0. Bit 0x1000 of source motionState calls Playerai_ApplyDamageOverTime; when clear, the player's effectTimer (the same storage as recoveryTime) is zeroed. Bit 0x8000 calls the empty Playerai_NoopDamageSourceCallback_de. Bit 0x10000 calls Playerai_ApplyPeriodicHazardDamage.

Parameters:

- `player`: Player record that receives the effects; MUST NOT be null.
- `source`: Actor record whose motionState is read; MUST NOT be null when enabled is nonzero.
- `enabled`: Nonzero to evaluate the source bits.

### Playerai_ApplyDamageOverTime

```c
void Playerai_ApplyDamageOverTime(Player *player, void *source);
```

Damage a player repeatedly while it stays exposed, hitting harder the lower its health is.

Behavior:

- Adds g_frameElapsedTime to recoveryTime. Once it exceeds 300, sets collisionState to 1 and calls Player_ApplyPlayerDamage with kind 31 and (150 - health/256) / 15 health points (at least 1), then lowers recoveryTime by 22.5, so further hits follow every 22.5 time units.

Parameters:

- `player`: Player that takes the damage; MUST NOT be null.
- `source`: Passed to Player_ApplyPlayerDamage as the attacker.

### Playerai_SelectedWeaponUsesAmmo

```c
int Playerai_SelectedWeaponUsesAmmo(Player *actor);
```

Pointer hazard: selectedAction is used as a table index without a range check.

Tell whether the selected weapon has an ammo capacity.

Behavior:

- Reads the capacity of g_weaponInfoByType[selectedAction]. Writes nothing.

Parameters:

- `actor`: Player record; MUST NOT be null.

Returns: 1 when the capacity is greater than 0, otherwise 0.

### Playerai_NoopDamageSourceCallback_de

```c
void Playerai_NoopDamageSourceCallback_de(void *player, void *damageSource);
```

Placeholder effect for the 0x8000 motion state bit.

Behavior:

- Does nothing. Playerai_SetInheritedMotionFlags calls it when that bit is set.

Parameters:

- `player`: Unused.
- `damageSource`: Unused.

### Playerai_ApplyPeriodicDamage

```c
void Playerai_ApplyPeriodicDamage(void *player, s32 damageSource, s32 period, s32 kind);
```

Pointer hazard: A mounted player with a period below 5 makes the modulo divisor 0.

Drain one unit from each of the first three ammo pools every few calls while the player is exposed.

Behavior:

- Returns during a cinema sequence, a round end state, a frozen world, when bit 0 of g_gameSettings.flags is set, when pose is below 2, or when damageCooldown is positive and kind is not 32. Divides period by 5 when mount is nonzero. Advances periodicTick modulo period and, when it wraps to 0, lowers ammo[0..2] by 1, not below 0. Health is not changed.

Parameters:

- `player`: Player record; MUST NOT be null.
- `damageSource`: Unused.
- `period`: Number of calls between drains; MUST be nonzero, and at least 5 for a mounted player.
- `kind`: Only compared with 32, which bypasses the damageCooldown check.

### getEye

```c
static inline void getEye(Player1680 *player, CVector3 *pos);
```

Get the world position of the player's eye.

Behavior:

- Copies mount->position when the player is mounted. Otherwise builds the view transform with Player_BuildPlayerViewTransform and takes its translation.

Parameters:

- `player`: Player record; MUST NOT be null.
- `pos`: Receives the eye position.

### getYaw

```c
static inline float getYaw(void);
```

Give the current yaw of the eye marker in radians.

Behavior:

- Returns g_playerEyeMarkerAngle multiplied by the degrees to radians factor in g_playerEyeMarkerYawAndHeight.first.

Returns: Marker yaw in radians.

### Playerai_ApplyPeriodicHazardDamage

```c
void Playerai_ApplyPeriodicHazardDamage(s32 player, s32 damageSource);
```

Apply the hazard ammo drain at its fixed rate.

Behavior:

- Calls Playerai_ApplyPeriodicDamage with period 5 and kind 27, which drains the first three ammo pools and leaves health unchanged.

Parameters:

- `player`: Address of the player record.
- `damageSource`: Address of the hazard source, passed on and not used.

### Playerai_UpdateModelBlend

```c
void Playerai_UpdateModelBlend(void *actorView, void *bodyActor);
```

Ease the player's camera offset toward the blend target of a model record.

Behavior:

- When the body actor has a model record, moves cameraOffset toward its blend value by the fraction g_playerModelBlendRate (0.2) of the difference. The step is per call and ignores frame time.

Parameters:

- `actorView`: Player record whose cameraOffset is updated.
- `bodyActor`: Actor whose model record is looked up.

### Playerai_UpdateCountdown

```c
void Playerai_UpdateCountdown(void *player);
```

Run down the player's range timer.

Behavior:

- When rangeTimer is positive, subtracts g_frameElapsedTime and clamps the result at 0.

Parameters:

- `player`: Player record; MUST NOT be null.

### Playerai_InitializeLivesAndRespawn

```c
void Playerai_InitializeLivesAndRespawn(Player *player);
```

Pointer hazard: slot indexes g_localPlayerProfiles without a range check.

Set the player's starting tries and respawn value for the current mode.

Behavior:

- When g_gameSettings.local is nonzero, a human in controllerMode 1 gets countdown = level progress / 2 + 1, a human in controllerMode 4 gets countdown = g_currentStagePreset->laps when a preset exists, and respawnHealth becomes 1. Otherwise respawnHealth becomes 3. Always clears overkill.

Parameters:

- `player`: Player record; MUST NOT be null and MUST have a valid profile and slot.

### Playerai_DrawHudSprite1FC

```c
void Playerai_DrawHudSprite1FC(char *player, char *view);
```

Draw HUD image resource 0x1FC near the bottom right corner of a player's view.

Behavior:

- Sets up sprite mode, scales by the view size over the HUD reference size, and draws resource 508 at the view's right and bottom edges offset by -50 scaled pixels. The image number is player->timer truncated to an integer. Player_DrawHeadsUpDisplay calls it under frag tag rules.

Parameters:

- `player`: Player record that supplies timer.
- `view`: Camera that supplies viewLeft, viewTop, viewWidth and viewHeight.

### Playerai_DrawHudSprite1FB

```c
void Playerai_DrawHudSprite1FB(void *unusedPlayer, struct ScreenRectangle *viewport);
```

Draw HUD image resource 0x1FB slightly up and left of the centre of a view.

Behavior:

- Sets up sprite mode and draws image 0 of resource 507 at the view centre minus 32 scaled pixels on each axis, scaled by the view size over the HUD reference size.

Parameters:

- `unusedPlayer`: Unused.
- `viewport`: Record read at offset 0x29C; MUST NOT be null.

Note: The fields named x and y hold the view size, and width and height hold the view's left and top edges.

### Playerai_DrawHudSprite201

```c
void Playerai_DrawHudSprite201(char *player, char *view);
```

Draw HUD image resource 0x201 near the bottom right corner of a player's view.

Behavior:

- Sets up sprite mode and draws resource 513 at the view's right and bottom edges offset by -50 scaled pixels, with the vertical scale multiplied by 1.5. The image number is player->timer truncated to an integer. Player_DrawHeadsUpDisplay calls it under capture the flag rules.

Parameters:

- `player`: Player record that supplies timer.
- `view`: Camera that supplies viewLeft, viewTop, viewWidth and viewHeight.

### Playerai_ResetProfileState

```c
void *Playerai_ResetProfileState(void *actorObject);
```

Clear the frag tag assignment byte of the player's profile.

Behavior:

- Writes 0 to profile->state90.

Parameters:

- `actorObject`: Player record; MUST NOT be null and MUST have a profile.

Returns: The player's profile pointer.

### Playerai_IsRoundEndState

```c
s32 Playerai_IsRoundEndState(void *actorObject);
```

Tell whether the player is in one of the round end states.

Behavior:

- Compares pose with 19, 20 and 21. Writes nothing.

Parameters:

- `actorObject`: Player record; MUST NOT be null.

Returns: 1 when pose is 19, 20 or 21, otherwise 0.

### Playerai_BuildEyeMarkerTransform

```c
void Playerai_BuildEyeMarkerTransform(Player1680 *player);
```

Build the fixed point transform that places the player's eye marker for the current frame.

Behavior:

- Takes the eye position, builds a yaw rotation from getYaw, translates it to 20 units above the eye and converts it into player->views[g_lightingBufferIndex].

Parameters:

- `player`: Player record; MUST NOT be null.

### Playerai_GetEligiblePlayerByIndex

```c
void *Playerai_GetEligiblePlayerByIndex(void *playerWorld, u32 eligiblePlayerIndex);
```

Find the Nth player whose frag tag assignment byte is clear.

Behavior:

- Walks the world's player list, counting only players with profile->state90 equal to 0. Writes nothing.

Parameters:

- `playerWorld`: World record that holds the player list.
- `eligiblePlayerIndex`: Zero based position among the eligible players; values of 8 or more find nothing.

Returns: The matching player, or null when the index is 8 or more or too few players are eligible.

### Playerai_ClearPlayerResetFlags

```c
void Playerai_ClearPlayerResetFlags(char *object);
```

Release the frag tag assignment of every player that holds it.

Behavior:

- Walks the world's player list and writes 0 to each profile->state90 that equals 1. Other values stay.

Parameters:

- `object`: World record that holds the player list.

### Playerai_ResetAllPlayerHealth

```c
void Playerai_ResetAllPlayerHealth(void *object);
```

Strip the frag tag bonus from all players and give them fresh health.

Behavior:

- Walks the world's player list, writes 0 to profile->bonus and calls Playerai_InitializePlayerHealth, which also reloads each model definition and scale.

Parameters:

- `object`: World record that holds the player list.

### Playerai_CountEligiblePlayers

```c
s32 Playerai_CountEligiblePlayers(char *object);
```

Count the players that are not yet assigned in the frag tag rotation.

Behavior:

- Walks the world's player list and counts profiles with state90 equal to 0. Writes nothing.

Parameters:

- `object`: World record that holds the player list.

Returns: Number of such players.

### Playerai_CountActivePlayers

```c
s32 Playerai_CountActivePlayers(char *object);
```

Count the players that are active.

Behavior:

- Walks the world's player list and counts records with a nonzero actorState. Writes nothing.

Parameters:

- `object`: World record that holds the player list.

Returns: Number of active players.

### Player_InitRecordDefaults

```c
void Player_InitRecordDefaults(void *recordMemory);
```

Pointer hazard: Two defaults are read 4 bytes past a scalar constant, so the constants MUST stay adjacent in data.

Put a HUD effect record into its default state.

Behavior:

- Zeroes flags, state, count, mode, frame and phase; sets owner and slot to -1; sets the position to (437.5, -675), the scale to (0.25, 0.1875, 0.25) and angle to pi/2 from the k_playerRecordDefault constants.

Parameters:

- `recordMemory`: PlayerHudEffect record to initialize; MUST NOT be null.

### Playerai_TryEnterMotionFlagState

```c
s32 Playerai_TryEnterMotionFlagState(void *player, void *bodyActor);
```

Start the floating state when the player's actor reports the float motion bit.

Behavior:

- Does nothing in pose 19 to 21, 13 or 14, or when motionState bit 0x20000 is clear. Otherwise requests state 13 through Player_SetPlayerState.

Parameters:

- `player`: Player record; MUST NOT be null.
- `bodyActor`: Actor whose motionState is read, passed on as the state context.

Returns: 1 when the state change was requested, even if Player_SetPlayerState refused it, otherwise 0.

### Playerai_TryEnterBodyFlagState

```c
s32 Playerai_TryEnterBodyFlagState(void *player, void *bodyActor);
```

Start the swimming state when an actor that can swim is in the matching motion state.

Behavior:

- Requires a pose outside 19 to 21 and 38, sequenceFlags bit 0x8000 clear, definition flag 1 and motionState bit 0x80. Then sets motionState bit 0x100 and requests state 15 through Player_SetPlayerState.

Parameters:

- `player`: Player record; MUST NOT be null.
- `bodyActor`: Actor whose definition and motionState are used; MUST have a definition.

Returns: 1 when the state change was requested, even if Player_SetPlayerState refused it, otherwise 0.

### Player_TryStartJump

```c
s32 Player_TryStartJump(void *player, LevelActor *actor);
```

Start a jump when the jump input and the player's situation permit it.

Behavior:

- Requires chargeEnabled 0, jumpDelay at most 11.25, motionState bits 0xC0000 clear, definition flag 2, actionFlags bit 0x10 and cooldown not above 0. Then requests state 5 through Player_SetPlayerState.

Parameters:

- `player`: Player record; MUST NOT be null.
- `actor`: Player's actor; MUST have a definition.

Returns: 1 when the jump state was requested, otherwise 0.

### Player_ReturnZeroStub

```c
int Player_ReturnZeroStub(void *player, void *actor, s32 *stateFlags);
```

Stubbed hook run after the player's movement collides.

Behavior:

- Changes nothing. Player_UpdatePlayerCamera calls it and discards the result.

Parameters:

- `player`: Unused.
- `actor`: Unused.
- `stateFlags`: Unused.

Returns: Always 0.

### Player_ZeroBodyVelocity

```c
void Player_ZeroBodyVelocity(void *unusedPlayer, LevelActor *actor);
```

Stop the actor's motion.

Behavior:

- Zeroes the three components of the actor velocity (position1). It is the entry handler of state 0.

Parameters:

- `unusedPlayer`: Unused.
- `actor`: Actor whose velocity is cleared; MUST NOT be null.

### Player_StartMovingOnStickInput

```c
void Player_StartMovingOnStickInput(struct Player *player, void *bodyActor);
```

Leave standing for walking when movement speed is already present on entry.

Behavior:

- Requests state 3 through Player_SetPlayerState when stick or lateralSpeed is nonzero. It is the entry handler of state 2.

Parameters:

- `player`: Player record; MUST NOT be null.
- `bodyActor`: State context passed to Player_SetPlayerState.

### Player_EmptyHandlerAfterStartMovingOnStickInput_de

```c
void Player_EmptyHandlerAfterStartMovingOnStickInput_de(void);
```

Empty entry handler of the walking state (state 3).

Behavior:

- Does nothing.

### Player_EmptyHandlerBeforeUpdateGroundMoveState_de

```c
void Player_EmptyHandlerBeforeUpdateGroundMoveState_de(void);
```

Empty entry handler of ground movement state 4.

Behavior:

- Does nothing.

### Player_UpdateGroundMoveState

```c
void Player_UpdateGroundMoveState(struct Player *player, void *bodyActor);
```

Run one update of ground movement state 4 and choose its animation from the movement direction.

Behavior:

- Eases the eye height and returns lean to 0, updates view angles and ground thrust. With inputFlags bit 0x10 clear, requests state 2 and sets animation 24100 (g_playerSpecialAnimationTable) or 1. Otherwise sets animation 2660 at rest; 2663 or 2662 when stick is less than lateralSpeed (by the sign of lateralSpeed); else 2661 or 2664 (by the sign of stick).

Parameters:

- `player`: Player record; MUST NOT be null.
- `bodyActor`: Player's actor, passed to the view, thrust and state routines.

Note: The direction test compares signed speeds, not magnitudes, so a small forward speed with a large negative lateral speed still selects 2661.

### Player_BeginJump

```c
void Player_BeginJump(Player *player, void *bodyActor);
```

Launch the player upward, carrying over the motion of an attached actor.

Behavior:

- Sets the vertical velocity to the definition's baseOffset times 389.12, or 481.28 when g_activeActorKind is 7601. Adds the target offset of the enabled attached actor, if any, to the velocity. A player with profile->bonus 1 under frag tag rules plays sound 6305, 6505 or 6405 for skin 0, 1 or 2. It is the entry handler of state 5.

Parameters:

- `player`: Player record; MUST NOT be null.
- `bodyActor`: Player's actor; MUST have a definition.

### Player_UpdateJumpAscent

```c
void Player_UpdateJumpAscent(void *player, LevelActor *actor);
```

Sustain the rising part of a jump while its input and time limit allow.

Behavior:

- Requests state 6 when a computer player's poseTimer reaches 3, or when a human releases inputFlags bit 0x10 or reaches 3. Otherwise resets the vertical velocity to baseOffset times 389.12 (481.28 when g_activeActorKind is 7601). In both cases it then runs Player_UpdateJumpAirMotion.

Parameters:

- `player`: Player record; MUST NOT be null.
- `actor`: Player's actor; MUST have a definition.

### Player_UpdateJumpAirMotion

```c
void Player_UpdateJumpAirMotion(void *player, void *body);
```

Steer a jumping player in the air and finish the jump on landing.

Behavior:

- Eases lean to 0, updates view angles and, unless flags660 bit 0x8000 is set, jump thrust. With vertical velocity at or below 0 and a ground motion state, requests state 2. While that velocity is still at or below 0 and the shadow ground height is within 61.44 of zero, sets animation 24110 (special table) or 2040.

Parameters:

- `player`: Player record; MUST NOT be null.
- `body`: Player's actor.

Note: The landing animation test compares the ground height value itself, not the body's distance above ground.

### Player_BeginLateralLeap

```c
void Player_BeginLateralLeap(void *movementState, void *actorMotion);
```

Start a sideways leap toward the strafe input with a small hop.

Behavior:

- Sets lateralSpeed to -30.72 when strafe is negative and to 30.72 otherwise, including zero strafe. Sets the actor's vertical velocity to 307.2. It is the entry handler of state 7.

Parameters:

- `movementState`: Player record; MUST NOT be null.
- `actorMotion`: Player's actor; MUST NOT be null.

### Player_UpdateLateralLeap

```c
void Player_UpdateLateralLeap(void *player, LevelActor *actor);
```

Sustain a sideways leap until its time ends or the strafe input lets go or reverses.

Behavior:

- Requests state 8 when strafe no longer has the sign of lateralSpeed or poseTimer reaches 1.5; otherwise holds the vertical velocity at 307.2. Then runs Player_UpdateLeapMotion.

Parameters:

- `player`: Player record; MUST NOT be null.
- `actor`: Player's actor; MUST NOT be null.

### Player_UpdateLeapMotion

```c
void Player_UpdateLeapMotion(s32 player, s32 body);
```

Steer a leaping player and finish the leap on landing.

Behavior:

- Eases lean to 0, updates view angles and leap thrust, and requests state 2 when the vertical velocity is at or below 0 and the actor has a ground motion state.

Parameters:

- `player`: Address of the player record.
- `body`: Address of the player's actor.

### Player_ClearGlobalFlagBit

```c
void Player_ClearGlobalFlagBit(void);
```

Reset a gameplay collision flag on entering the wading states.

Behavior:

- Clears bit 0x100000 of the first word of g_globalGameplayFlags. It is the entry handler of states 9 and 10.

### Player_AbsorbImpact

```c
void Player_AbsorbImpact(void *player, LevelActor *actor);
```

Soften the player's motion on entering a floating water state and play the entry effects.

Behavior:

- Halves stick and lateralSpeed, scales the vertical velocity by 0.75 and limits its downward value to -51.2. Clears collisionState, resets the camera head bob, calls an empty weapon wheel hook and plays sound 730 when motionState bit 0x8000 is set, else 732. It is the entry handler of states 11 and 12.

Parameters:

- `player`: Player record; MUST NOT be null.
- `actor`: Player's actor; MUST NOT be null.

### Player_DampMotion

```c
void Player_DampMotion(void *actorState, void *levelActor);
```

Halve the player's movement speeds on entering the float states.

Behavior:

- Multiplies stick, lateralSpeed and the actor's vertical velocity by g_playerMotionDamping (0.5). It is the entry handler of states 13 and 14.

Parameters:

- `actorState`: Player record; MUST NOT be null.
- `levelActor`: Player's actor; MUST NOT be null.

### Player_UpdateFloatPose

```c
void Player_UpdateFloatPose(void *playerState, LevelActor *actor);
```

Run one update of the float states, separating idle from moving and picking the animation.

Behavior:

- Sets pose to 13 when landing (the horizontal speed) is 0 and to 14 otherwise, updates view angles and flying thrust, and picks animation 2210 for g_fragTagModelId; else, unless animation 4420 is unfinished, 2210, 2215 or 20 by stick against +1.024 and -1.024. Requests state 3 when motionState bit 0x20000 is clear and poseTimer exceeds 2.

Parameters:

- `playerState`: Player record; MUST NOT be null.
- `actor`: Player's actor; MUST NOT be null.

### Player_ResetMovementInput

```c
void Player_ResetMovementInput(void *motionPlayerState, LevelActor *actor);
```

Bring the player to a standstill on entering the swimming state.

Behavior:

- Zeroes stick, lateralSpeed and the actor velocity and sets movementScale to g_playerRoundEndWaitConstants[0] (about 0.017). It is the entry handler of state 15.

Parameters:

- `motionPlayerState`: Player record; MUST NOT be null.
- `actor`: Player's actor; MUST NOT be null.

### Player_ResetObjectVelocity

```c
void Player_ResetObjectVelocity(void *ownerActor, void *object);
```

Stop the actor's motion on entering state 16.

Behavior:

- Zeroes the three components of the actor velocity.

Parameters:

- `ownerActor`: Unused.
- `object`: Actor whose velocity is cleared; MUST NOT be null.

### Player_EmptyHandlerAfterResetObjectVelocity_de

```c
void Player_EmptyHandlerAfterResetObjectVelocity_de(void);
```

Empty update handler of state 16.

Behavior:

- Does nothing.

### Player_EmptyHandlerBeforeAimPreviousPositionAtReset_de

```c
void Player_EmptyHandlerBeforeAimPreviousPositionAtReset_de(void);
```

Empty entry handler of state 17.

Behavior:

- Does nothing.

### Player_AimPreviousPositionAtReset

```c
void Player_AimPreviousPositionAtReset(void *aimPlayerState);
```

Keep the movement destination 30 units from the aim point toward the reset position.

Behavior:

- Normalizes resetPosition minus actorParts[1].aimPosition, scales it by 30 and writes aimPosition plus that offset to previousPosition, which the camera update uses as the collision movement destination. It is the update handler of state 17.

Parameters:

- `aimPlayerState`: Player record; MUST NOT be null.

### Player_EmptyHandlerAfterAimPreviousPositionAtReset_de

```c
void Player_EmptyHandlerAfterAimPreviousPositionAtReset_de(void);
```

Empty update handler of state 18.

Behavior:

- Does nothing.

### Player_ResetStunAndReleaseHandles

```c
void Player_ResetStunAndReleaseHandles(void *widget);
```

Clear the player's cooldown and zoom and silence its held sounds.

Behavior:

- Clears actor flag 0x800000, sets flag 0x01000000, zeroes cooldown and zoom, and stops and clears the two sound handles through Player_ReleaseObjectHandles. It is the entry handler of state 19.

Parameters:

- `widget`: Player record; MUST NOT be null.

### Player_EmptyHandlerAfterResetStunAndReleaseHandles_de

```c
void Player_EmptyHandlerAfterResetStunAndReleaseHandles_de(void);
```

Empty state handler stub.

Behavior:

- Does nothing.

### Player_ResetStunFlags

```c
void Player_ResetStunFlags(void *actorState);
```

Clear the player's cooldown and zoom.

Behavior:

- Clears weaponFlags (actor flags) bit 0x800000, sets bit 0x01000000 and zeroes cooldown and the zoom word. It is the entry handler of state 20 and leaves the animation and sounds alone.

Parameters:

- `actorState`: Player record; MUST NOT be null.

### Player_EmptyHandlerAfterResetStunFlags_de

```c
void Player_EmptyHandlerAfterResetStunFlags_de(void);
```

Empty update handler of state 20.

Behavior:

- Does nothing.

### Playerai_BeginRoundEndWait

```c
void Playerai_BeginRoundEndWait(Player *widget);
```

Freeze the player as it enters the round end wait.

Behavior:

- Zeroes roundEndWait, stops the two sound handles, clears actor flag 0x800000, sets 0x01000000, zeroes the velocity words, cooldown and zoom, and selects animation 24100 (g_playerSpecialAnimationTable) or 1. It is the entry handler of state 21.

Parameters:

- `widget`: Player record; MUST NOT be null.

### Playerai_UpdateRoundEndWait

```c
void Playerai_UpdateRoundEndWait(Player *player);
```

Hold the player idle until the round end wait finishes, then move it to its final state.

Behavior:

- Reapplies the freeze of the entry handler and adds g_frameElapsedTime to roundEndWait. Leaves once that exceeds 75, or earlier when counters round and elapsed are both nonzero. Requests state 20 when round is nonzero and elapsed is 0, else state 19.

Parameters:

- `player`: Player record; MUST NOT be null.

### Playerai_NoopRoundEndWaitFirst_de

```c
void Playerai_NoopRoundEndWaitFirst_de(void);
```

Empty entry handler of state 39.

Behavior:

- Does nothing.

### Playerai_NoopRoundEndWaitSecond_de

```c
void Playerai_NoopRoundEndWaitSecond_de(void);
```

Empty entry handler of state 40.

Behavior:

- Does nothing.

### Playerai_UpdateRoundEndViewAngles

```c
void Playerai_UpdateRoundEndViewAngles(s32 player, s32 body);
```

Keep view control working in state 40.

Behavior:

- Calls Player_UpdateViewAngles with the airborne view parameters. It is the update handler of state 40.

Parameters:

- `player`: Address of the player record.
- `body`: Address of the player's actor.

### Playerai_NoopRoundEndViewAngles_de

```c
void Playerai_NoopRoundEndViewAngles_de(void);
```

Empty entry handler of state 41.

Behavior:

- Does nothing.

### Playerai_UpdateShortSequenceWait

```c
void Playerai_UpdateShortSequenceWait(void *player);
```

Roll the view over during a timed wait with no cinema sequence, then end the run.

Behavior:

- Does nothing when shortSequenceState is nonzero. Otherwise eases lean toward 1.309 radians unless sequenceFlags bit 0x8000 is set, and calls Player_UpdateRunEndPlayer once poseTimer exceeds 7.5.

Parameters:

- `player`: Player record; MUST NOT be null.

### Playerai_NoopBastilleSquatStart

```c
void Playerai_NoopBastilleSquatStart(void);
```

Empty entry handler of the squat state (state 45).

Behavior:

- Does nothing.

### Playerai_NoopBastilleSquatUpdate

```c
void Playerai_NoopBastilleSquatUpdate(void);
```

Empty update handler of the squat state (state 45).

Behavior:

- Does nothing.

### Playerai_SetRunEndFlag

```c
void Playerai_SetRunEndFlag(struct Player *player);
```

Raise the reaction flag that the run end transition later clears.

Behavior:

- Sets bit 0x20 of the player's flags (the reactionFlags word).

Parameters:

- `player`: Player record; MUST NOT be null.

### Playerai_UpdateRunEndTransition

```c
void Playerai_UpdateRunEndTransition(void *runEndPlayer);
```

Pointer hazard: The controller pointer is written through without a null check.

Suppress control for a delay, then shrink the player and end its run.

Behavior:

- Until poseTimer exceeds 60, clears the controller input record and the AI controller's fireRequested and actionFlagFrames. After that sets overkill to 1, the word at 0x1238 to -1 and the word at 0x1230 to 0, clears reaction flag 0x20, calls Player_UpdateRunEndPlayer and sets all three scale components to 0.02.

Parameters:

- `runEndPlayer`: Player record; MUST NOT be null.

### Playerai_RequestLifeRegenerationTrack

```c
void Playerai_RequestLifeRegenerationTrack(s32 requestValue);
```

Remember a player and request cinema track 80, finishing that player's run when the track calls back.

Behavior:

- Stores the value in g_lifeRegenerationTrackRequest and calls CCinema_RequestTrackWithCallbacks with Playerai_UpdateStoredRunEndPlayer as completion callback; the callback runs at once if the sequence state does not take the request. It is the entry handler of state 34.

Parameters:

- `requestValue`: Address of the player record.

Note: Only one request is stored; a later call replaces it.

### Playerai_UpdateSequenceWait

```c
void Playerai_UpdateSequenceWait(void *player);
```

Roll the view over during a death wait with no cinema sequence, then end the run.

Behavior:

- Does nothing when shortSequenceState is nonzero. Otherwise eases lean toward 1.309 radians unless sequenceFlags bit 0x8000 is set, and calls Player_UpdateRunEndPlayer once poseTimer exceeds 7.5. The death sequence wait handlers call it.

Parameters:

- `player`: Player record; MUST NOT be null.

### Playerai_StartGroundDeathSequence

```c
void Playerai_StartGroundDeathSequence(void *player, void *body);
```

Start the death sequence used for a death on the ground.

Behavior:

- Calls Playerai_TryStartPlayerSequence with sequence type 10. It is the entry handler of state 22.

Parameters:

- `player`: Player record.
- `body`: Player's actor.

### Playerai_ApplyLinkedProjectileStatus

```c
void Playerai_ApplyLinkedProjectileStatus(void *linkedActor, s32 statusArg, s32 projectileEvent);
```

Pointer hazard: The controller pointer is not checked for null.

Forward a projectile hit on an actor to the player that controls it.

Behavior:

- Calls Playerai_ApplyProjectileStatus with the actor's controller pointer as the player.

Parameters:

- `linkedActor`: Actor that was hit; MUST have a player in its controller field.
- `statusArg`: Passed through unchanged.
- `projectileEvent`: Address of the projectile record, passed through.

### Playerai_ResetControllerMotion

```c
void Playerai_ResetControllerMotion(void *player);
```

Pointer hazard: slot is not range checked.

Rebind the player's input to its controller profile and clear all accumulated motion and view offsets.

Behavior:

- Initializes the input record with g_botControllerProfile or g_controllerProfiles[slot]. Zeroes speeds, boost, jump delay, pitch, kick, lean, sway, weapon offsets, velocity and cameraOffset; sets active to 1, both velocityScale and cameraScale to 1.0, baseHeight from the owner height, and both previous positions to pos.

Parameters:

- `player`: Player record; MUST NOT be null.

### Playerai_HasWeaponClassType

```c
s32 Playerai_HasWeaponClassType(Player *player, s32 weaponId, s32 classType);
```

Tell whether a weapon lists a given class type in the entry list that applies to the player.

Behavior:

- Uses the weaponClass list for a human when g_playerWeaponClassMode is 1, else the computerClasses list. Checks up to three entries and stops at the first null. Writes nothing.

Parameters:

- `player`: Player record that selects the list.
- `weaponId`: Index into g_weaponInfoByType; MUST be valid.
- `classType`: Value compared with the third 16-bit field of each entry.

Returns: 1 when an entry matches, otherwise 0.

### Playerai_ProbeCollisionAdjustedPosition

```c
s32 Playerai_ProbeCollisionAdjustedPosition(LevelActor *actor, CVector3 *position);
```

Pointer hazard: Actor fields beyond offset 0x50 that the collision move changes are not restored.

Test how far an actor could move toward a point without actually moving it.

Behavior:

- Saves the first 0x50 bytes of the actor, raises its position by half its height plus eyeHeight, runs Unicol_MoveActorWithCollision toward the target, writes the reached point to position and restores those bytes.

Parameters:

- `actor`: Actor used for the probe; MUST NOT be null.
- `position`: In: target point. Out: reached point.

Returns: 1 when the reached point differs from the target in any component, otherwise 0.

### Playerai_SumActivePlayerDistances

```c
f32 Playerai_SumActivePlayerDistances(void *roundContext, f32 *position);
```

Measure how far a point is from all players that have a camera, as a total.

Behavior:

- Walks the player list and adds the distance from position to each player with a nonzero camera. Writes nothing.

Parameters:

- `roundContext`: Round record that holds the player list.
- `position`: Three floats giving the point to measure from.

Returns: The sum of the distances, 0 when no player qualifies.

### Playerai_IsStateThreeUpperAnimationGroup

```c
s32 Playerai_IsStateThreeUpperAnimationGroup(struct Player *player);
```

Tell whether a walking player is playing an animation of the higher numbered walk group.

Behavior:

- Requires pose 3 and animation 24106, 24154 or 2015 through 2019. Writes nothing.

Parameters:

- `player`: Player record; MUST NOT be null.

Returns: 1 when both conditions hold, otherwise 0.

### Playerai_IsStateThreeLowerAnimationGroup

```c
s32 Playerai_IsStateThreeLowerAnimationGroup(struct Player *player);
```

Tell whether a walking player is playing an animation of the lower numbered walk group.

Behavior:

- Requires pose 3 and animation 24105, 24153 or 2010 through 2014. Writes nothing.

Parameters:

- `player`: Player record; MUST NOT be null.

Returns: 1 when both conditions hold, otherwise 0.

### Playerai_IsStateFifteen

```c
int Playerai_IsStateFifteen(struct Player *player);
```

Tell whether the player is swimming.

Behavior:

- Compares pose with 15, the swimming state. Writes nothing.

Parameters:

- `player`: Player record; MUST NOT be null.

Returns: 1 when pose is 15, otherwise 0.

### Playerai_RecoverOutOfBoundsActor

```c
void Playerai_RecoverOutOfBoundsActor(Player *player, LevelActor *actor);
```

Keep the player inside the level and track its last grounded position.

Behavior:

- When the actor's model record has flag 0x4000, zeroes the vertical velocity. Otherwise, when the actor is more than 5120 below g_sceneMinimumActorHeight, calls Player_PlacePlayerAtSpawnPoint. When the actor has a ground motion state, copies its position to previousTarget.

Parameters:

- `player`: Player record; MUST NOT be null.
- `actor`: Player's actor; MUST NOT be null.

### Playerai_GetImpactSoundEnabled

```c
u8 Playerai_GetImpactSoundEnabled(s32 soundContext, s32 soundId);
```

Decide whether an impact sound may play under the current settings.

Behavior:

- Returns g_gameSettings.bonusIcon for sound 730 when g_gameSettings.local is nonzero. Writes nothing.

Parameters:

- `soundContext`: Unused.
- `soundId`: Sound id being checked.

Returns: The bonusIcon byte for that case (0 disables), otherwise 1.

### Playerai_UpdateOffsetMarker

```c
void Playerai_UpdateOffsetMarker(Player *actor, CDLight **slot, s32 kind, f32 distance);
```

Keep a dynamic light at a set distance along the player's aim.

Behavior:

- Reuses the light in the slot or allocates one from g_dynamicLightPool and stores it there. Enables it at the player position plus the aim rotated (0, 0, distance), raised by half the actor height, and sets its color fade to g_playerOffsetMarkerScale. Does nothing when allocation fails.

Parameters:

- `actor`: Player the light follows; MUST NOT be null.
- `slot`: Holds the light between calls; MUST NOT be null.
- `kind`: Light record descriptor given to Gdynlight_AllocateLightNode on allocation.
- `distance`: Distance along the aim direction in world units.

### Playerai_ReleaseMarkerSlot

```c
void Playerai_ReleaseMarkerSlot(void *ownerActor, s32 *markerSlot);
```

Return the light held in a slot to the pool.

Behavior:

- When the slot is nonzero, releases it to g_dynamicLightPool and writes 0. Otherwise does nothing.

Parameters:

- `ownerActor`: Unused.
- `markerSlot`: Slot holding the light address; MUST NOT be null.

### Playerai_HasWeaponModeFlag

```c
int Playerai_HasWeaponModeFlag(short id, int mode);
```

Tell whether a weapon has the flag for a given mode.

Behavior:

- Tests flags bit 1 for mode 0 and bit 2 for mode 1 of g_weaponInfoByType[id]. Writes nothing.

Parameters:

- `id`: Weapon index; MUST be valid for mode 0 or 1.
- `mode`: 0 or 1.

Returns: 1 when the selected bit is set; 0 when it is clear or mode is any other value.

### Playerai_EmptyImpactSoundHook

```c
void Playerai_EmptyImpactSoundHook(void);
```

Empty hook in the impact sound code.

Behavior:

- Does nothing.

### Playerai_ToggleActionFlagMode

```c
void Playerai_ToggleActionFlagMode(Player *player);
```

Flip the player's toggle mode when its action input is present.

Behavior:

- Only when settings.local is 0. Skips when suppressFlaggedActions is set and inputFlags bit 0x20 is set, or when actionFlags bit 0x800 is clear. Otherwise sets toggle to 1 if it was 0, else to 0.

Parameters:

- `player`: Player record; MUST NOT be null.

### Playerai_SelectAlternateWeapon

```c
void Playerai_SelectAlternateWeapon(Player *player);
```

Pointer hazard: weapon indexes g_weaponInfoByType without a range check.

Switch to the alternate of the current weapon when the player asks and owns it.

Behavior:

- Only when settings.local is 0. Skips when the weapon is locked and busy, when suppressFlaggedActions and inputFlags bit 0x20 are set, or when actionFlags bit 0x200 is clear. Writes the weapon's alternate to weapon if it is not -1 and the first byte of actions[alternate] is nonzero.

Parameters:

- `player`: Player record; MUST NOT be null.

### Playerai_UpdateSurfaceHeightEffect

```c
void Playerai_UpdateSurfaceHeightEffect(void *surface, CVector3 *position);
```

Set the sound system's clamped level from the height difference of a flagged surface at a point.

Behavior:

- For a surface with flag 0x40, takes the whole part of triangle plane height minus polygon height and, when below 1024, sets the level to 1.0 minus that value / 1024. Every other case sets the level to 0.

Parameters:

- `surface`: Collision surface, may be null.
- `position`: Point to sample, may be null.

### Playerai_EmptySurfaceHeightEffectHook

```c
void Playerai_EmptySurfaceHeightEffectHook(void);
```

Empty hook placed after the surface height effect.

Behavior:

- Does nothing.

### Playerai_PlayerHasAmmoForWeapon

```c
s32 Playerai_PlayerHasAmmoForWeapon(void *player, s32 requestedWeaponType);
```

Pointer hazard: g_weaponInfoByType is indexed before the type is range checked.

Tell whether the player has enough ammo to use a weapon.

Behavior:

- Types 0 and 18 to 21 always pass. Types 1, 2, 5 to 11 and 13 to 15 need the pool named by the weapon class to hold at least its cost. Types 3 and 4 need 3 and 5 of ammo[0]. Type 12 passes with ammo[2] nonzero, else returns the player's count of list 1 effects of types 1007 and 1054. Writes nothing.

Parameters:

- `player`: Player record; MUST NOT be null.
- `requestedWeaponType`: Weapon type 0 to 21.

Returns: Nonzero when usable (for type 12 possibly the effect count), 0 otherwise and for types 16, 17 and above 21.

### Playerai_ReturnZero

```c
int Playerai_ReturnZero(void);
```

Stub that reports zero.

Behavior:

- Changes nothing.

Returns: Always 0.

### Playerai_TryEnterLandedState

```c
s32 Playerai_TryEnterLandedState(void *player, LevelActor *actor);
```

Return the player to standing once its actor has landed.

Behavior:

- When the vertical velocity is at or below 0 and the actor has a ground motion state, requests state 2 through Player_SetPlayerState.

Parameters:

- `player`: Player record; MUST NOT be null.
- `actor`: Player's actor; MUST NOT be null.

Returns: 1 when the state change was requested, otherwise 0.

### Playerai_SelectMovementAnimation

```c
void Playerai_SelectMovementAnimation(Player *object);
```

Pick the movement animation from the forward speed without cutting off animation 4420.

Behavior:

- Sets animation 2210 for g_fragTagModelId in all cases. Otherwise, unless animation 4420 is unfinished, sets 2210 when stick is at least 1.024, 2215 when at most -1.024, else 20.

Parameters:

- `object`: Player record; MUST NOT be null.

### Playerai_EmptyMovementAnimationHook

```c
void Playerai_EmptyMovementAnimationHook(void);
```

Empty hook placed after the movement animation choice.

Behavior:

- Does nothing.

### Playerai_AdvanceCurrentRunEndState

```c
void Playerai_AdvanceCurrentRunEndState(void);
```

Pointer hazard: g_playerSequenceActor is not checked for null.

Move the player of the current cinema sequence on to its next run end step.

Behavior:

- Calls Player_UpdateRunEndPlayer on g_playerSequenceActor when its respawnHealth is 1, else requests state 34. Then sets g_playerSequenceWindowEnabled to 1 and g_playerSequenceCompletionPending to 0.

### Playerai_UpdateStoredRunEndPlayer

```c
void Playerai_UpdateStoredRunEndPlayer(void);
```

Pointer hazard: The stored player address MUST still be valid; it is not checked.

Finish the run of the player remembered for the life regeneration track.

Behavior:

- Calls Player_UpdateRunEndPlayer on g_lifeRegenerationTrackRequest.

### Playerai_ResetMotionAndSelectIdleAnimation

```c
void Playerai_ResetMotionAndSelectIdleAnimation(Player *player);
```

Stop the player and put it in its idle animation.

Behavior:

- Clears actor flag 0x800000, sets 0x01000000, zeroes the velocity words, cooldown and zoom, and selects animation 24100 for g_playerSpecialAnimationTable, else 1.

Parameters:

- `player`: Player record; MUST NOT be null.

### Playerai_ReleasePlayerResource

```c
void Playerai_ReleasePlayerResource(ResourceLoadState *resourceLoadState);
```

Stop controller activity, compact the resource cache and drop the resource held by a load state.

Behavior:

- Sets all controller profiles to mode 0, which resets the paks and frees rumble nodes, then drains and compacts the cache. When handle is nonzero, releases it and zeroes handle, state4 and state8.

Parameters:

- `resourceLoadState`: Load state to empty; MUST NOT be null.

### Playerai_EmptyPlayerResourceHook

```c
void Playerai_EmptyPlayerResourceHook(void);
```

Empty hook placed after the player resource release.

Behavior:

- Does nothing.

### Playerai_RespawnFragTagPlayer

```c
void Playerai_RespawnFragTagPlayer(void *player);
```

Turn a player into the frag tag target and respawn it.

Behavior:

- Sets profile->bonus to 1, plays sound 6305, 6505 or 6405 for frag tag skin 0, 1 or 2, clears locked, puts actorParts[1] in actor state 1, places the player at a spawn point and reinitializes its health and definition.

Parameters:

- `player`: Player record; MUST NOT be null and MUST have a profile.

### Playerai_CountTrailingSpaces

```c
s32 Playerai_CountTrailingSpaces(s32 textAddress, s32 length);
```

Pointer hazard: A length of 0 reads the byte before the text.

Count the spaces that end a text.

Behavior:

- Scans backward from the last character while it is a space and the start has not been reached. Writes nothing.

Parameters:

- `textAddress`: Address of the first character.
- `length`: Number of characters; MUST be at least 1.

Returns: Number of trailing spaces, equal to length for an all space text.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [Include/Ai/player_layouts](../../Include/Ai/player_layouts.md), [playerai_updatedelayeddamage__player](../../Include/Ai/playerai_updatedelayeddamage__player.md), [ai_behaviour_types](../../Include/Common/ai_behaviour_types.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [output](../../Include/Common/output.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [player_action_and_pose_views](../../Include/Common/player_action_and_pose_views.md), [track_spline](../../Include/Common/track_spline.md), [audio](../../Include/Engine/Audio/audio.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [player_updatefragtagselection_data](../../Include/Gfx/player_updatefragtagselection_data.md), [pak_load](../../Include/Menu/pak_load.md), [shared_reactioninteraction](../../Include/Render/shared_reactioninteraction.md), [weapon_initializechargeandstartupcues_data](../../Include/Render/weapon_initializechargeandstartupcues_data.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [cbarrel](cbarrel.md), [cteamselect](cteamselect.md), [player_updateplayercamera](player_updateplayercamera.md), [instcol](../Engine/Unicol/instcol.md), [contpad](../Engine/contpad.md), [gregion](../Engine/gregion.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
