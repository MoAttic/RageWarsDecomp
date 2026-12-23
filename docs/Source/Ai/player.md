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

Handles a player's death: records the kill, drops ammo pickups, starts the death state and effects and updates the round counters.

Behavior:

- A killed player drops its ammo, enters the death state and credits the attacker, and the round counters change.

Parameters:

- `player`: Player that died.
- `attacker`: Attacker that caused the death.
- `damageFlags`: Damage flags of the killing hit.
- `state`: State the player enters.

### Player_ApplyPlayerDamage

```c
void Player_ApplyPlayerDamage(void *player, void *attacker, s32 amount, s32 damageFlags, s32 kind);
```

Applies damage to a player unless a sequence, round end, freeze or shield blocks it, scaling by mount and kind and starting the death on zero health.

Behavior:

- Damage lowers a player's health unless a sequence, shield, freeze or round end shields it, and zero health starts the death.

Parameters:

- `player`: Player that takes the damage.
- `attacker`: Attacker that dealt the damage.
- `amount`: Damage amount.
- `damageFlags`: Damage flags.
- `kind`: Damage kind.

### Playerai_ApplyProjectileStatus

```c
void Playerai_ApplyProjectileStatus(void *playerObject, void *linkedActor, s32 statusArg, void *projectileEvent);
```

Applies a projectile's status effect to a player that is alive and not in cooldown, raising its stun, flags or effect timers.

Behavior:

- A projectile that hits a living player outside its cooldown stuns it or sets status effect timers.

Parameters:

- `playerObject`: Player that is hit.
- `linkedActor`: Actor linked to the projectile.
- `statusArg`: Status argument.
- `projectileEvent`: Projectile particle event.

### Player_DrawRedMarkerPrism

```c
void Player_DrawRedMarkerPrism(PlayerMarkerPrismView *player, void *camera);
```

Draws the red marker prism of a player with its buffered view matrix.

Behavior:

- A red prism shows above the player on screen.

Parameters:

- `player`: Player view with the marker and matrices.
- `camera`: Camera, unused.

### Player_DrawPlayerModel

```c
void Player_DrawPlayerModel(void *player, void *camera);
```

Samples the lighting at the player's position, picks its model and queues it for drawing.

Behavior:

- The player's body is drawn lit by the light at its position.

Parameters:

- `player`: Player to draw.
- `camera`: Camera, unused.

### Player_DrawHeldWeapon

```c
void Player_DrawHeldWeapon(void *player, GameplayCamera *camera);
```

Draws the held weapon's scope overlay and model inside the camera view rectangle.

Behavior:

- The first person weapon and its scope overlay appear inside the viewing rectangle of the player's screen.

Parameters:

- `player`: Player whose selected weapon is drawn.
- `camera`: Camera whose view rectangle is used.

### Weapons_TargetShielded

```c
static inline s32 Weapons_TargetShielded(TargetLockTargetView *target);
```

Reports whether the target's view has an active shield.

Parameters:

- `target`: Target view to test.

Returns: 1 when shielded, otherwise 0.

### Playerai_CanLockTarget

```c
s32 Playerai_CanLockTarget(TargetLockAttackerView *attacker, TargetLockTargetView *target);
```

Checks whether the attacker's current weapon can lock onto the target, by weapon, target kind, state and obstruction.

Behavior:

- A target can be locked only when the weapon supports locking, the target kind and state allow it, and nothing blocks the line.

Parameters:

- `attacker`: Attacker with the weapon id.
- `target`: Target to test.

Returns: 1 when the target can be locked, otherwise 0.

### Playerai_ComputeAimRotation

```c
CQuatern Playerai_ComputeAimRotation(DraftAimPlayer *player, DraftAimPlayer **target, CVector3 *targetPosition);
```

Searches the other players for the best aim target and returns the rotation that aims at it, recording the target and its position.

Behavior:

- Auto aim picks the best opponent in range and the caller gets the rotation that points at that opponent.

Parameters:

- `player`: Aiming player.
- `target`: Receives the chosen target.
- `targetPosition`: Receives the target position.

Returns: The aim rotation quaternion.

### aimAbs

```c
static inline f32 aimAbs(f32 value);
```

Returns the absolute value of a float.

Parameters:

- `value`: Value to take the absolute of.

Returns: The absolute value.

### Player_BuildAimMarkerMatrices

```c
void Player_BuildAimMarkerMatrices(SharedPlayer *player, CVector3 *target, CVector3 *normal);
```

Builds a player's aim marker matrices for the current buffer, a beam from the eye to the target oriented by the surface normal.

Behavior:

- The aim marker beam stretches from the player's eye to where the aim lands and lies flat on the hit surface.

Parameters:

- `player`: Player whose marker matrices are built.
- `target`: Target point of the beam.
- `normal`: Surface normal at the target.

### Playerai_UpdateAimAndLockMarker

```c
void Playerai_UpdateAimAndLockMarker(AimPlayer *player);
```

Updates a player's aim and lock marker: traces the aim ray, finds a lockable target, springs the aim toward it and builds the marker.

Behavior:

- Each frame the aim follows the stick, eases toward a lockable target and shows the marker where the shot would land.

Parameters:

- `player`: Aiming player.

### Playerai_DrawProjectedAimIcon

```c
void Playerai_DrawProjectedAimIcon(View *view, CVector3 *point, s32 icon, f32 frame, f32 scale, f32 size);
```

Projects a world point to the screen and draws an aim icon there, or at the view center for the fixed icons.

Behavior:

- An aim icon appears over a world point on screen, or in the middle of the view for icons that never move.

Parameters:

- `view`: View with the viewport and projection.
- `point`: World point to project.
- `icon`: Icon id.
- `frame`: Icon frame.
- `scale`: Icon scale.
- `size`: Icon size.

### Playerai_DrawAimHud

```c
void Playerai_DrawAimHud(SharedPlayer *player, void *view);
```

Draws the aim HUD icons of a player: lock markers, crosshair and zoom, unless a mode or state hides them.

Behavior:

- The player sees the lock markers, crosshair and zoom icons unless the current mode or state hides them.

Parameters:

- `player`: Player whose aim state is drawn.
- `view`: View the HUD is drawn in.

### placePlayerLight

```c
static inline void placePlayerLight(struct Player *player, CDLight *light, f32 offsetZ, const f32 *heightScale, const f32 *radius);
```

Places an effect light in front of the player along its aim and sets its height and radius.

Parameters:

- `player`: Player the light follows.
- `light`: Light to place and enable.
- `offsetZ`: Forward offset of the light.
- `heightScale`: Scale of the actor height used for the light height.
- `radius`: Radius stored as the light color fade.

### Player_UpdatePlayerEffectLights

```c
void Player_UpdatePlayerEffectLights(struct Player *player, void *actor);
```

Keeps the timer and special mode lights in step with the player's state.

Behavior:

- Lights around the player appear and fade with the active timers and special modes.

Parameters:

- `player`: Player whose lights are updated.
- `actor`: Actor, unused.

### Playerai_DrawAmmoCounters

```c
void Playerai_DrawAmmoCounters(PowerHudPlayer *player, Shared_HudView *view);
```

Draws the ammo counters of a power HUD player with animated movers and numbers.

Behavior:

- The ammo counters of the power HUD slide in and show the current counts as numbers.

Parameters:

- `player`: Power HUD player with the counters.
- `view`: HUD view with the viewport size.

### try_jump_Player_UpdateFlyMode

```c
static inline s32 try_jump_Player_UpdateFlyMode(SharedPlayer *player, BodyPlayerUpdateStandingState *body);
```

Enters state 5 when the jump input is pressed on solid ground and the player is not stunned.

Parameters:

- `player`: Player to test.
- `body`: Body with the flags and surface.

Returns: 1 when the jump started, otherwise 0.

### Player_UpdateFlyMode

```c
void Player_UpdateFlyMode(void *player, void *bodyActor);
```

Updates the fly mode: eases the yaw, pitch and lean from the controller, handles thrust and applies the motion.

Behavior:

- A flying player turns, pitches and leans smoothly with the stick and thrusts through the air.

Parameters:

- `player`: Player in fly mode.
- `bodyActor`: Body whose orientation is eased.

### Player_UpdateStandingState

```c
void Player_UpdateStandingState(SharedPlayer *player, BodyPlayerUpdateStandingState *body);
```

Updates the standing state: sway, view angles, jump, thrust and the transitions to other movement states.

Behavior:

- A standing player sways, turns, jumps and thrusts on the ground, and leaves the state for walking, wading or swimming when conditions change.

Parameters:

- `player`: Standing player.
- `body`: Body with the heading and flags.

### Playerai_UpdateWalkingMovement

```c
void Playerai_UpdateWalkingMovement(void *playerContext, void *bodyContext);
```

Updates walking: eases the roll, view angles and thrust, handles crouch, jumping and the transitions to other movement states.

Behavior:

- A walking player eases its turn and roll, crouches, jumps and thrusts forward, and switches state when the ground or input changes.

Parameters:

- `playerContext`: Player that walks.
- `bodyContext`: Body with the position and yaw.

### try_jump_Player_UpdateWadingState

```c
static inline s32 try_jump_Player_UpdateWadingState(SharedPlayer *player, BodyPlayerUpdateWadingState *body);
```

Enters state 5 when the jump input is pressed on solid ground and the player is not stunned.

Parameters:

- `player`: Player to test.
- `body`: Body with the flags and surface.

Returns: 1 when the jump started, otherwise 0.

### Player_UpdateWadingState

```c
void Player_UpdateWadingState(SharedPlayer *player, BodyPlayerUpdateWadingState *body);
```

Updates the wading state: picks the idle or moving mode, updates view angles and thrust and leaves the state on a flag change.

Behavior:

- A wading player moves through shallow water with its own idle and moving poses and leaves the state when the water flag changes.

Parameters:

- `player`: Wading player.
- `body`: Body with the flags.

### Player_UpdateFloatingState

```c
void Player_UpdateFloatingState(SharedPlayer *player, BodyPlayerUpdateFloatingState *body);
```

Updates the floating state: picks the idle or moving mode, sways the view and updates flying thrust.

Behavior:

- A floating player bobs in place or drifts with flying thrust, and the view sways with it.

Parameters:

- `player`: Floating player.
- `body`: Body with the flags.

### Player_UpdateSwimmingState

```c
void Player_UpdateSwimmingState(SharedPlayer *player, SharedPlayer *body);
```

Updates swimming turn, pitch, stride motion, sounds and animation.

Behavior:

- A swimming player turns and pitches with the stick, strokes forward and makes swimming sounds and animation.

Parameters:

- `player`: Swimming player.
- `body`: Body of the player.

### Playerai_ResetPlayerAfterDeath

```c
void Playerai_ResetPlayerAfterDeath(SharedPlayer *player, PlayerRespawnBodyView *body);
```

Resets a player after death: clears its motion, releases handles and opens the death dialog or starts the respawn by slot and mode.

Behavior:

- A dead player is cleared of motion and handles, then either sees the death dialog or respawns, depending on slot and mode.

Parameters:

- `player`: Player to reset.
- `body`: Body view with the motion.

### Playerai_TryStartPlayerSequence

```c
void Playerai_TryStartPlayerSequence(PlayerSequenceActorView *playerActor, void *bodyActor, s32 sequenceType);
```

Starts a player sequence of the given type when the model record and state allow it, and enters the matching player state.

Behavior:

- A scripted sequence takes over the player only when its model and current state allow it, and otherwise nothing changes.

Parameters:

- `playerActor`: Player with the model record pointer.
- `bodyActor`: Body passed to the state change.
- `sequenceType`: Sequence type to start.

### Playerai_UpdateTravelSequence

```c
void Playerai_UpdateTravelSequence(Player *player, void *body);
```

Updates a travel sequence: adjusts the view angles, turns the player toward the travel target yaw and advances the travel time.

Behavior:

- During a travel sequence the player turns toward the travel heading while the sequence timer runs.

Parameters:

- `player`: Player on the travel sequence.
- `body`: Body passed to the view update.

### Playerai_UpdateMountedMovement

```c
void Playerai_UpdateMountedMovement(SharedPlayer *player, PlayerBodyPositionYawView *body);
```

Updates a mounted player's yaw and sway from the stick and a ride wave and moves the player with its mount.

Behavior:

- A mounted player turns with the stick and sways with the ride, and travels wherever its mount goes.

Parameters:

- `player`: Mounted player.
- `body`: Body with the position and yaw.

### Playerai_UpdateHazardDamage

```c
void Playerai_UpdateHazardDamage(SharedPlayer *player);
```

Applies periodic hazard damage to a player standing in a hazard surface.

Behavior:

- A player who stands on a hazard surface loses health at regular intervals.

Parameters:

- `player`: Player to damage.

### Playerai_UpdateTargetFacing

```c
void Playerai_UpdateTargetFacing(void *player, void *body);
```

Updates the view angles and turns the player toward the nearest aim target within the distance limit when line of sight allows.

Behavior:

- A player with a clear line to a nearby target turns to face it.

Parameters:

- `player`: Player that faces its target.
- `body`: Body of the player.

### findModel

```c
static inline PlayerModelDefinition *findModel(s32 kind, s32 id);
```

Looks up an actor definition by kind and id in the world.

Parameters:

- `kind`: Definition kind.
- `id`: Definition id.

Returns: The player model definition, or null.

### startHealth

```c
static inline s32 startHealth(Player *player);
```

Returns the player's starting health by character and game mode, plus the profile bonus for human players in mode 1.

Parameters:

- `player`: Player whose definition and profile are read.

Returns: The starting health in 24.8 fixed point.

### Playerai_InitializePlayerHealth

```c
void Playerai_InitializePlayerHealth(Player *player);
```

Looks up the player's model definition by state, copies its spawn scale and sets the starting health.

Behavior:

- A new player gets the body scale and the starting health of its model definition.

Parameters:

- `player`: Player to initialize.

### Player_AllocPlayerList

```c
void Player_AllocPlayerList(PlayerList *list, int count);
```

Allocates the player list with its AI states, clears them and links the players.

Behavior:

- The match gets one zeroed player and AI record per slot, chained into a list.

Parameters:

- `list`: Player list that receives the allocation.
- `count`: Number of players.

### Player_UpdateWorldPlayers

```c
void Player_UpdateWorldPlayers(struct WorldWeaponsUpdateWorldPlayers *world);
```

Advances the world's player spin, builds each player's controller state and updates its team and model.

Behavior:

- Each frame every player in the world gets its controller input, team and model brought up to date.

Parameters:

- `world`: World with the player list and spin.

### Player_BuildPlayerOrientation

```c
void Player_BuildPlayerOrientation(Player *player, CQuatern *output);
```

Builds the player's orientation quaternion from its pitch, yaw and roll with kick and sway.

Behavior:

- The caller gets the rotation the player's body faces, including weapon kick and sway.

Parameters:

- `player`: Player whose angles are read.
- `output`: Quaternion that receives the orientation.

### Player_BuildPlayerViewTransform

```c
void Player_BuildPlayerViewTransform(Player *player, f32 out[4][4]);
```

Builds a player view matrix from the eye height, the view angles with kick and sway and the player's position.

Behavior:

- The caller gets the matrix that places the camera at the player's eye looking along the view angles.

Parameters:

- `player`: Player whose view is built.
- `out`: Matrix that receives the transform.

### Playerai_ApplyStun

```c
void Playerai_ApplyStun(SharedPlayer *player, f32 amount);
```

Adds stun to a player up to 75 unless it is shielded, protected by a mode or flagged against stun.

Behavior:

- Stun builds up on a player to a cap, and a shield, a protective mode or an anti stun flag blocks it.

Parameters:

- `player`: Player to stun.
- `amount`: Stun amount, scaled by 15.

### Playerai_FindHighestScoringPlayerIndex

```c
s32 Playerai_FindHighestScoringPlayerIndex(struct CPlayerPool_t *game);
```

Returns the leading team by adding each player's kills of the other players to its team total and picking the highest.

Behavior:

- The caller learns which team leads, judged by the kills its players scored against the other teams.

Parameters:

- `game`: Player pool with the active list.

Returns: The leading team index.

### Playerai_SelectCharacterSound

```c
s32 Playerai_SelectCharacterSound(struct Player *player, s32 baseSoundId);
```

Returns the sound id for the player's character by adding an offset chosen by its model and skin to the base sound id.

Behavior:

- Each character voices a sound with its own variant, so the same event sounds different per model and skin.

Parameters:

- `player`: Player whose model is read.
- `baseSoundId`: Base sound id.

Returns: The character specific sound id.

### Playerai_DrawAimMarker

```c
void Playerai_DrawAimMarker(Player16C0 *player);
```

Draws a player's aim marker triangle in its marker matrix while the player is alive.

Behavior:

- A living player shows a triangle marker where its aim lands.

Parameters:

- `player`: Player with the marker matrices.

### Playerai_CreditDamageSource

```c
void Playerai_CreditDamageSource(TransientDamagePlayerView *damagedPlayer, TransientPlayerDamagePacket *damagePacket);
```

Finds the player credited with a damage packet through its source or projectile owner and updates the damaged player's records.

Behavior:

- The player who caused a hit is found even through a projectile, and the damaged player remembers who hurt it.

Parameters:

- `damagedPlayer`: Player that took the damage.
- `damagePacket`: Damage packet with the source.

### Playerai_RotatePlayerPoseBuffers

```c
void Playerai_RotatePlayerPoseBuffers(struct CPlayerPool_t *playerPool);
```

Marks the pool in use and rotates the pose matrix buffers of each active player and its second part.

Behavior:

- Each frame every active player gets a fresh pose buffer, so drawing never reads a pose that is being rewritten.

Parameters:

- `playerPool`: Player pool with the active list.

### Playerai_UpdatePlayerRenderResources

```c
void Playerai_UpdatePlayerRenderResources(struct CPlayerPool_t *playerPool, void *world);
```

Clears each active player's floor clearance and scan word and refreshes its render resources from the world counts.

Behavior:

- Active players start each frame with no floor clearance and with render resources sized to the world.

Parameters:

- `playerPool`: Player pool with the active list.
- `world`: World with the item counts.

### Playerai_DrawPlayersForView

```c
void Playerai_DrawPlayersForView(void *world, void *view);
```

Draws the models of the transient players for a view, skipping the view's own player in first person.

Behavior:

- A view shows every other player's model but not its own player in first person.

Parameters:

- `world`: World with the transient player list.
- `view`: View being drawn.

### Playerai_DrawViewPlayer

```c
void Playerai_DrawViewPlayer(void *world, void *view);
```

Draws the view's own player model in third person modes.

Behavior:

- In third person modes the view's own player model is drawn on screen.

Parameters:

- `world`: World with the transient player list.
- `view`: View being drawn.

### Playerai_UpdateViewPlayerProjection

```c
void Playerai_UpdateViewPlayerProjection(void *roundContext, void *entity);
```

Loads the entity's projection matrix and draws the HUD of each player whose camera is the entity.

Behavior:

- The view's projection is set and the HUD is drawn for each player whose camera this view shows.

Parameters:

- `roundContext`: Round with the player list.
- `entity`: Camera entity being drawn.

### Playerai_DrawViewMatchCountdown

```c
void Playerai_DrawViewMatchCountdown(void *roundContext, void *viewState);
```

Draws the match countdown for a view.

Behavior:

- The match countdown appears on the view.

Parameters:

- `roundContext`: Round context passed on.
- `viewState`: View state passed on.

### Playerai_GetFirstPlayer

```c
int Playerai_GetFirstPlayer(void *world);
```

Returns the head of the player list.

Behavior:

- Callers walk the world's players starting from the one returned here.

Parameters:

- `world`: Context holding the list.

Returns: The first player address.

### Playerai_FindTransientPlayer

```c
void *Playerai_FindTransientPlayer(struct Context *context);
```

Returns the first player carrying the bonus marker, or null while a frag tag flip timer runs.

Behavior:

- The caller gets the player holding the bonus marker, or nothing while a frag tag flip is counting down.

Parameters:

- `context`: Context with the player list head.

Returns: The marker carrier, or null.

### Playerai_FindNearestPlayer

```c
void *Playerai_FindNearestPlayer(void *world, CVector3 point);
```

Returns the transient player nearest to a point within the distance limit.

Behavior:

- The caller gets the closest player to a point, or nothing when every player is beyond the distance limit.

Parameters:

- `world`: World with the transient player list.
- `point`: Point to measure from.

Returns: The nearest player, or null.

### Playerai_FindNearestLivePlayer

```c
void *Playerai_FindNearestLivePlayer(struct Context *context, CVector3 position, void *excludedPlayer);
```

Returns the nearest player with health, skipping the excluded one.

Behavior:

- The caller gets the closest player that is still alive, never the excluded one.

Parameters:

- `context`: Context with the player list head.
- `position`: Position to measure from.
- `excludedPlayer`: Player to skip.

Returns: The nearest live player, or null.

### Player_GetPlayerIndex

```c
s32 Player_GetPlayerIndex(void *world, unsigned int playerAddress);
```

Returns the index of a player by its address offset in the player array of 5864 byte records.

Behavior:

- The caller turns a player record address into its slot number.

Parameters:

- `world`: Record with the array base address.
- `playerAddress`: Address of the player.

Returns: The player index.

### Playerai_FindPlayerByController

```c
void *Playerai_FindPlayerByController(char *object, s32 controllerAddress);
```

Returns the player whose weapon animation controller is the given address.

Behavior:

- The caller gets the player that owns a given weapon animation controller, or nothing.

Parameters:

- `object`: Round with the player list.
- `controllerAddress`: Controller address to find.

Returns: The player, or null.

### Playerai_GetPlayerByIndex

```c
void *Playerai_GetPlayerByIndex(void *world, u32 playerIndex);
```

Returns the player at an index below 8 in the list.

Behavior:

- The caller gets the player in a slot below eight, or nothing for a larger index.

Parameters:

- `world`: Context with the player list head.
- `playerIndex`: Index below 8.

Returns: The player, or null.

### Playerai_GetPlayerByViewIndex

```c
void *Playerai_GetPlayerByViewIndex(struct Context *context, u32 viewPlayerIndex);
```

Returns the player at an index among the players with an active view.

Behavior:

- The caller gets the nth player that has a screen view, which keeps split screen order.

Parameters:

- `context`: Context with the player list head.
- `viewPlayerIndex`: Index below 8 among the players with views.

Returns: The player, or null.

### Playerai_BeginRoundEnd

```c
int Playerai_BeginRoundEnd(char *forcePlayerList);
```

Tests whether the round may end and counts the players flagged to end it.

Behavior:

- The caller learns whether the round can end now and how many players asked to end it.

Parameters:

- `forcePlayerList`: Player list with the round flags.

Returns: Nonzero when the round end begins, otherwise 0.

### Playerai_EndRound

```c
void Playerai_EndRound(void *roundContext);
```

Ends a round when no round is active: resets the controller mode and records scores and winners by team or player.

Behavior:

- A running round ends and its scores and winners are recorded by team or by player.

Parameters:

- `roundContext`: Round with the player list.

### Playerai_FindPlayerWithMarker

```c
void *Playerai_FindPlayerWithMarker(char *object);
```

Returns the first player carrying a marker.

Behavior:

- The caller gets the first player carrying a marker, or nothing.

Parameters:

- `object`: Context with the player list head.

Returns: The carrier, or null.

### Playerai_ResetPlayerControllers

```c
void Playerai_ResetPlayerControllers(struct Context *object);
```

Frees the rumble pool nodes of each player's controller and clears its state word.

Behavior:

- Controller rumble stops and every player's controller state is cleared.

Parameters:

- `object`: Context with the player list head.

### Playerai_SetAllPlayerTimeScales

```c
void Playerai_SetAllPlayerTimeScales(char *object, f32 timeScale);
```

Sets the time scale of every transient player.

Behavior:

- Every player's animation and motion run at the given speed, which slows or speeds the whole match.

Parameters:

- `object`: Menu data block with the transient player list.
- `timeScale`: Time scale to store.

### Playerai_CountLocalActivePlayers

```c
s32 Playerai_CountLocalActivePlayers(struct Context *context);
```

Counts the human players that have ammo in slot 5.

Behavior:

- The caller learns how many human players still hold ammo in the fifth slot.

Parameters:

- `context`: Context with the player list head.

Returns: The number of players counted.

### Playerai_SetTrackedRecordValue

```c
void Playerai_SetTrackedRecordValue(TrackedRecordValueView *record, int newValue);
```

Stores a new value in a record and marks it as repeated when it equals the old value.

Behavior:

- A record keeps its value and notes when the same value arrives twice in a row.

Parameters:

- `record`: Record to change.
- `newValue`: Value to store.

### Playerai_StopActiveEffect

```c
void Playerai_StopActiveEffect(Shared_Effect *effect);
```

Sets an effect that is active to state 3 to stop it.

Behavior:

- An effect that is running moves to its ending state, and an idle effect stays untouched.

Parameters:

- `effect`: Effect to stop.

### Playerai_UpdateHeldWeaponPose

```c
void Playerai_UpdateHeldWeaponPose(void *player);
```

Updates the held weapon part's controller and root displacement each frame with the frame time saved and restored.

Behavior:

- The weapon in the player's hands plays its animation each frame, and the frame clock is left unchanged afterward.

Parameters:

- `player`: Player whose weapon part is updated.

### Playerai_GetSequenceFade

```c
f32 Playerai_GetSequenceFade(PlayerSequenceFadeView *rampState);
```

Returns the sequence fade value ramped from the state value, 1 when overridden.

Behavior:

- The caller gets how far the sequence screen fade has ramped, which is full when something overrides it.

Parameters:

- `rampState`: Ramp state with the value and override.

Returns: The fade value up to 1.

### Playerai_GetWeaponFireMode

```c
s32 Playerai_GetWeaponFireMode(AimPlayer *aimPlayer, s32 weaponId);
```

Returns the primary or alternate fire mode record of a weapon by the player's action mode.

Behavior:

- The caller gets the fire mode record that matches whether the player is on primary or alternate fire.

Parameters:

- `aimPlayer`: Player with the action mode.
- `weaponId`: Weapon index.

Returns: The fire mode record.

### Playerai_GetWeaponClassId

```c
s32 Playerai_GetWeaponClassId(Player *player, s32 weaponId);
```

Returns the ammo class id of a weapon for the player's current gear, or -1 when none.

Behavior:

- The caller learns which ammo class a weapon draws on, which depends on the gear the player holds.

Parameters:

- `player`: Player with the gear.
- `weaponId`: Weapon index.

Returns: The ammo class id.

### Playerai_GetWeaponAmmo

```c
s32 Playerai_GetWeaponAmmo(void *actor, s32 weaponId);
```

Returns the player's ammo count for a weapon's ammo class, or -1 for the unlimited weapon.

Behavior:

- The caller reads how much ammo a weapon has left, and the unlimited weapon reports no count.

Parameters:

- `actor`: Player whose ammo is read.
- `weaponId`: Weapon index.

Returns: The ammo count.

### Playerai_GetSelectedAmmoIcon

```c
s32 Playerai_GetSelectedAmmoIcon(void *player);
```

Returns the ammo icon of the player's selected weapon for its current gear.

Behavior:

- The HUD icon follows the weapon the player has selected and the gear it is in.

Parameters:

- `player`: Player with the selected weapon.

Returns: The ammo icon id.

### Player_GetMaxHealth

```c
s32 Player_GetMaxHealth(void *player);
```

Returns the player's maximum health by character and mode.

Behavior:

- Health caps differ by character and match mode, and the caller gets the cap that applies.

Parameters:

- `player`: Player whose definition and profile are read.

Returns: The maximum health in 24.8 fixed point.

### Player_GetAmmoCapacity

```c
int Player_GetAmmoCapacity(PlayerWeaponsGetAmmoCapacity *player, int slot);
```

Returns the capacity of an ammo slot from the loadout or the base table plus profile bonuses, 0 for slot -1.

Behavior:

- How much ammo of one kind a player may carry depends on the loadout and on profile bonuses.

Parameters:

- `player`: Player whose loadout and profile are read.
- `slot`: Ammo slot.

Returns: The ammo capacity.

### Playerai_IsHealthBelowThreshold

```c
int Playerai_IsHealthBelowThreshold(struct SharedPlayer *object, s32 choiceId);
```

Reports whether the player's health is below 25600.

Behavior:

- A fixed health level separates healthy from weak players for menus and AI choices.

Parameters:

- `object`: Player to test.
- `choiceId`: Choice id, unused.

Returns: 1 when below the threshold, otherwise 0.

### Playerai_GetObjectOwnerHeight

```c
f32 Playerai_GetObjectOwnerHeight(void *actorObject);
```

Returns the owner's model height scaled, or a default without an owner.

Behavior:

- Callers learn how tall an object's owner is, with a stock height when it has no owner.

Parameters:

- `actorObject`: Effect owner object.

Returns: The height value.

### Playerai_GetDefinedActorHeight

```c
f32 Playerai_GetDefinedActorHeight(LevelActor *actor);
```

Returns the actor's height when it has a definition, otherwise a default.

Behavior:

- Callers learn how tall an actor is, with a stock height when it has no definition.

Parameters:

- `actor`: Actor to measure.

Returns: The height.

### Playerai_SetPositionAndFloor

```c
int Playerai_SetPositionAndFloor(void *player, void *newPosition);
```

Moves the player and its second part to a position and its floor polygon.

Behavior:

- The player jumps to a new spot with both body parts and lands on the floor polygon given there.

Parameters:

- `player`: Player to move.
- `newPosition`: New position.

Returns: 1 when a floor polygon was found, otherwise 0.

### Playerai_StartPrimaryAttachedSound

```c
void Playerai_StartPrimaryAttachedSound(Player *actor, s32 soundId);
```

Starts a spatial sound at the player's camera or position, replacing its primary sound handle, unless the world is frozen or paused.

Behavior:

- A sound plays from the player and follows it, and it replaces the previous primary sound of that player. A frozen or paused world stays silent.

Parameters:

- `actor`: Player that plays the sound.
- `soundId`: Sound id.

### Playerai_StopPrimaryAttachedSound

```c
void Playerai_StopPrimaryAttachedSound(void *player);
```

Stops the player's primary sound and clears its handle.

Behavior:

- The player's primary sound stops and no longer follows it.

Parameters:

- `player`: Player whose sound is stopped.

### Playerai_StartSecondaryAttachedSound

```c
void Playerai_StartSecondaryAttachedSound(Player *actor, s32 soundId);
```

Starts a spatial sound at the player's camera or position, replacing its secondary sound handle, unless the world is frozen or paused.

Behavior:

- A sound plays from the player and follows it, and it replaces the previous secondary sound of that player. A frozen or paused world stays silent.

Parameters:

- `actor`: Player that plays the sound.
- `soundId`: Sound id.

### Playerai_StopSecondaryAttachedSound

```c
void Playerai_StopSecondaryAttachedSound(void *player);
```

Stops the player's secondary sound and clears its handle.

Behavior:

- The player's secondary sound stops and no longer follows it.

Parameters:

- `player`: Player whose sound is stopped.

### Playerai_StartTransitionState

```c
void Playerai_StartTransitionState(void *player, s32 transitionParameter);
```

Stores the transition parameter and switches the player to state 16.

Behavior:

- The player enters the transition state and carries the given parameter into it.

Parameters:

- `player`: Player to change.
- `transitionParameter`: Transition parameter.

### Player_SetPlayerResetPosition

```c
void Player_SetPlayerResetPosition(void *actorObject, CVector3 *newResetPosition);
```

Stores the reset position and switches the player to state 17.

Behavior:

- The player enters the reset state and will be moved to the given position.

Parameters:

- `actorObject`: Player to change.
- `newResetPosition`: Reset position to store.

### Player_TransformPointByViewOrOwnerMatrix

```c
void Player_TransformPointByViewOrOwnerMatrix(void *player, CVector3 *point);
```

Transforms a point by the player's owner matrix or its view transform.

Behavior:

- A point in the player's local space becomes a world point through the owner's matrix when one exists, else through the view.

Parameters:

- `player`: Player with the transform owner.
- `point`: Point transformed in place.

### Playerai_AddCappedEventCounter

```c
void Playerai_AddCappedEventCounter(void *player, s32 increment);
```

Adds to the player's event counter and caps it at 100.

Behavior:

- The player's event counter rises by the amount and never passes one hundred.

Parameters:

- `player`: Player whose counter is changed.
- `increment`: Amount to add.

### Player_GetPlayerViewTranslation

```c
void Player_GetPlayerViewTranslation(void *player, f32 *origin);
```

Builds the player's view transform and returns its translation.

Behavior:

- The caller gets the world position of the player's eye.

Parameters:

- `player`: Player whose view is built.
- `origin`: Receives the view position.

### Playerai_IsPlayerInactive

```c
int Playerai_IsPlayerInactive(struct SharedPlayer *player);
```

Reports whether the player's health is zero.

Behavior:

- A player with no health left counts as inactive.

Parameters:

- `player`: Player to test.

Returns: 1 when the health is zero, otherwise 0.

### Playerai_IsAlternateFireHeld

```c
int Playerai_IsAlternateFireHeld(struct SharedPlayer *object);
```

Returns the marker word that shows alternate fire is held.

Behavior:

- A nonzero result means the player is holding alternate fire.

Parameters:

- `object`: Player to read.

Returns: The marker word.

### Player_ReleasePlayerParticleEmitters

```c
void Player_ReleasePlayerParticleEmitters(s32 actor);
```

Releases the particle emitters owned by an actor.

Behavior:

- Particle effects tied to the actor end, so none outlive the actor.

Parameters:

- `actor`: Actor whose emitters are released.

### buildForceMarkerTransform

```c
static inline void buildForceMarkerTransform(Player *player, s32 attract, CVector3 *normal);
```

Builds the force marker transform from a surface normal and stores it in the player.

Parameters:

- `player`: Player that receives the transform.
- `attract`: Attract flag, unused.
- `normal`: Surface normal of the marker.

### Playerai_ToggleForceMarker

```c
void Playerai_ToggleForceMarker(Player *player, s32 attract);
```

Removes the player's force marker or places it at the aim point as attract or repulse, posting the matching notice.

Behavior:

- Using the force weapon again removes a placed marker, and otherwise the marker lands at the aim point as an attractor or repeller.

Parameters:

- `player`: Player whose marker is toggled.
- `attract`: Nonzero for attract, zero for repulse.

### Playerai_FindNearestForceMarker

```c
void *Playerai_FindNearestForceMarker(ForcePlayerList *forcePlayerList, void *position);
```

Returns the active player whose force marker is nearest to a position.

Behavior:

- The caller gets the player whose force marker sits closest to a point, or nothing when no marker is active.

Parameters:

- `forcePlayerList`: Player list to scan.
- `position`: Position to measure from.

Returns: The nearest player with a marker, or null.

### Playerai_BuildForceMarkerTransform

```c
void Playerai_BuildForceMarkerTransform(char *actorView, s32 markerContext, CVector3 *direction);
```

Builds the force marker transform from a direction and stores it in the actor.

Behavior:

- The force marker is oriented along the given direction.

Parameters:

- `actorView`: Player that receives the transform.
- `markerContext`: Marker context, unused.
- `direction`: Surface direction of the marker.

### Playerai_HasForceMarker

```c
int Playerai_HasForceMarker(char *object);
```

Reports whether the player has a force marker, a positive zoom.

Behavior:

- A nonzero result means the player currently has a force marker placed.

Parameters:

- `object`: Player to test.

Returns: 1 when a marker exists, otherwise 0.

### Playerai_DrawForceMarker

```c
void Playerai_DrawForceMarker(char *player);
```

Queues the force marker model, chosen by the player's selector, with its transform.

Behavior:

- The player's force marker shows in the world in the style its selector picked.

Parameters:

- `player`: Player with the marker transform.

### Playerai_ClearDamageTimers

```c
void Playerai_ClearDamageTimers(s32 player);
```

Clears the remaining time of the five damage timers.

Behavior:

- Every damage over time effect on the player ends at once.

Parameters:

- `player`: Address of the player.

### Playerai_ResetDamageTimers

```c
void Playerai_ResetDamageTimers(s32 playerAddress);
```

Clears the remaining time of the five damage timers.

Behavior:

- Every damage over time effect on the player ends at once, as on respawn.

Parameters:

- `playerAddress`: Address of the timer set.

### Playerai_StartDamageTimer

```c
void Playerai_StartDamageTimer(PlayerEffectTimerSet *obj, float target, float rate, int kind, int tag);
```

Starts a damage timer in the first free of the five slots with its total damage, duration and kind.

Behavior:

- A damage over time effect begins on the player, which holds up to five at once.

Parameters:

- `obj`: Timer set.
- `target`: Total damage to deal.
- `rate`: Duration rate scaled by the timer scale.
- `kind`: Timer kind.
- `tag`: Inflator flag.

### Playerai_UpdateReactionReserve

```c
void Playerai_UpdateReactionReserve(void *player);
```

Approaches the reaction reserve toward its target while the player has health.

Behavior:

- A living player's reaction reserve drifts toward its target value over time.

Parameters:

- `player`: Player to update.

### Playerai_AddReactionReserve

```c
void Playerai_AddReactionReserve(void *actorObject, f32 amount, void *source);
```

Adds to the reaction reserve up to its maximum and, once full, applies a damage packet from the source.

Behavior:

- The reserve fills up to a cap, and a full reserve turns the extra into damage from the source.

Parameters:

- `actorObject`: Player whose reserve is raised.
- `amount`: Amount to add.
- `source`: Source recorded in the damage packet.

### Player_StartSourceEffect

```c
void Player_StartSourceEffect(void *actor, void *effectSource);
```

Starts the effect of a source on a player unless one is pending, playing a sound and setting its duration.

Behavior:

- A source's lasting effect starts on the player with a sound and a timer, unless an earlier effect is still pending.

Parameters:

- `actor`: Player that receives the effect.
- `effectSource`: Source of the effect.

### Playerai_UpdateDelayedDamage

```c
void Playerai_UpdateDelayedDamage(void *player);
```

Counts down the delayed damage timer and applies the stored damage packet when it expires.

Behavior:

- Damage queued on a player lands once its timer runs out.

Parameters:

- `player`: Player with the delayed damage state.

### Playerai_HasActiveView

```c
int Playerai_HasActiveView(void *object);
```

Reports whether the player's camera has an active shield.

Behavior:

- A nonzero result means the player's camera has an active shield.

Parameters:

- `object`: Player whose camera is read.

Returns: 1 when the shield is active, otherwise 0.

### Player_IsClockPaused

```c
int Player_IsClockPaused(void);
```

Reports whether the game clock is paused.

Behavior:

- A nonzero result means the game clock is paused, so players should not advance.

Returns: 1 when paused, otherwise 0.

### Playerai_LoadActorModel

```c
void Playerai_LoadActorModel(void *actor);
```

Looks up the player's model definition by state, falling back to the generic ones, and stores it.

Behavior:

- The actor gets the model that matches its state, or a generic model when none matches.

Parameters:

- `actor`: Player whose definition is set.

### Playerai_UpdateCharacterModel

```c
void Playerai_UpdateCharacterModel(void *actor);
```

Switches the player's instance model to the character, frag tag or default model.

Behavior:

- The player's body shows the character, frag tag or default model that fits the match.

Parameters:

- `actor`: Player whose model is changed.

### Playerai_UpdateHeldWeaponModel

```c
void Playerai_UpdateHeldWeaponModel(Player *actor);
```

Switches the held weapon instance model to the selected weapon's model with an offset by the weapon class mode.

Behavior:

- The weapon in the player's hands looks like the selected weapon and its class.

Parameters:

- `actor`: Player whose weapon model is changed.

### Playerai_DrawCachedModelAndShadow

```c
void Playerai_DrawCachedModelAndShadow(void *actorIn, s32 shadowMode);
```

Requests the cached animation resource, updates the model bounds and draws a blob shadow toward the owner's camera.

Behavior:

- The player model is drawn from cached animation data with a blob shadow cast toward the camera's owner.

Parameters:

- `actorIn`: Actor with the resource and owner.
- `shadowMode`: Nonzero to draw the shadow.

### Playerai_SetInheritedMotionFlags

```c
void Playerai_SetInheritedMotionFlags(void *player, void *source, s32 enabled);
```

Copies the source's motion flags to the player's effect timers, enabling them from the source state when requested.

Behavior:

- A player takes on the motion effects of the object it rides or stands on.

Parameters:

- `player`: Player whose timers are set.
- `source`: Source actor with the motion state.
- `enabled`: Nonzero to apply the flags.

### Playerai_ApplyDamageOverTime

```c
void Playerai_ApplyDamageOverTime(Player *player, void *source);
```

Adds the frame time to the recovery timer and applies a small damage amount once it passes the limit.

Behavior:

- A player sitting in a damaging area takes a small hit each time the recovery timer passes its limit.

Parameters:

- `player`: Player that takes the damage.
- `source`: Source of the damage.

### Playerai_SelectedWeaponUsesAmmo

```c
int Playerai_SelectedWeaponUsesAmmo(Player *actor);
```

Reports whether the selected weapon has an ammo capacity.

Behavior:

- A nonzero result means the selected weapon spends ammo.

Parameters:

- `actor`: Player with the selected weapon.

Returns: 1 when the capacity is positive, otherwise 0.

### Playerai_NoopDamageSourceCallback_de

```c
void Playerai_NoopDamageSourceCallback_de(void *player, void *damageSource);
```

Empty damage source callback.

Behavior:

- Does nothing, so a damage source that uses it has no side effect.

Parameters:

- `player`: Player, unused.
- `damageSource`: Damage source, unused.

### Playerai_ApplyPeriodicDamage

```c
void Playerai_ApplyPeriodicDamage(void *player, s32 damageSource, s32 period, s32 kind);
```

Applies a damage packet of the given kind to a player unless a sequence, round end or freeze blocks it.

Behavior:

- A damaging area hurts a player every period unless a sequence, round end or freeze protects it.

Parameters:

- `player`: Player to damage.
- `damageSource`: Source of the damage.
- `period`: Damage period.
- `kind`: Damage kind.

### getEye

```c
static inline void getEye(Player1680 *player, CVector3 *pos);
```

Returns the player's eye position from its mount or its view transform.

Parameters:

- `player`: Player to read.
- `pos`: Receives the eye position.

### getYaw

```c
static inline float getYaw(void);
```

Returns the eye marker yaw angle.

Returns: The yaw angle.

### Playerai_ApplyPeriodicHazardDamage

```c
void Playerai_ApplyPeriodicHazardDamage(s32 player, s32 damageSource);
```

Applies periodic hazard damage of kind 27 with a period of 5.

Behavior:

- A hazard hurts a player every five frames with its fixed damage kind.

Parameters:

- `player`: Player to damage.
- `damageSource`: Source of the damage.

### Playerai_UpdateModelBlend

```c
void Playerai_UpdateModelBlend(void *actorView, void *bodyActor);
```

Eases the player's camera offset toward the body's model blend value.

Behavior:

- The camera offset slides smoothly toward the body's model blend, so view changes do not jump.

Parameters:

- `actorView`: Player whose offset is eased.
- `bodyActor`: Body whose model entry is read.

### Playerai_UpdateCountdown

```c
void Playerai_UpdateCountdown(void *player);
```

Counts the player's power up countdown down by the frame time to a minimum of zero.

Behavior:

- A power up timer runs down with the frame time and stops at zero.

Parameters:

- `player`: Player with the countdown.

### Playerai_InitializeLivesAndRespawn

```c
void Playerai_InitializeLivesAndRespawn(PlayerFragTagSelectionView *player);
```

Sets the player's lives from the profile progress or the stage preset and requests the starting respawn state.

Behavior:

- The player starts a match with the lives its profile or stage preset gives and asks for the first respawn.

Parameters:

- `player`: Player whose lives are set.

### Playerai_DrawHudSprite1FC

```c
void Playerai_DrawHudSprite1FC(char *player, char *view);
```

Draws the HUD sprite 0x1FC in the view's corner scaled by the viewport.

Behavior:

- A HUD sprite appears in the corner of the view and grows with the viewport.

Parameters:

- `player`: Player, unused.
- `view`: HUD view with the size.

### Playerai_DrawHudSprite1FB

```c
void Playerai_DrawHudSprite1FB(void *unusedPlayer, struct ScreenRectangle *viewport);
```

Draws the HUD sprite 0x1FB in the viewport's corner scaled by the viewport.

Behavior:

- A HUD sprite appears in the corner of the viewport and grows with it.

Parameters:

- `unusedPlayer`: Player, unused.
- `viewport`: Screen rectangle with the position and size.

### Playerai_DrawHudSprite201

```c
void Playerai_DrawHudSprite201(char *player, char *view);
```

Draws the HUD sprite 0x201 in the view's corner scaled by the viewport.

Behavior:

- A HUD sprite appears in the corner of the view and grows with the viewport.

Parameters:

- `player`: Player, unused.
- `view`: HUD view with the size.

### Playerai_ResetProfileState

```c
void *Playerai_ResetProfileState(void *actorObject);
```

Clears the profile's state byte and returns the profile.

Behavior:

- The profile's state byte returns to zero and the caller keeps using the same profile.

Parameters:

- `actorObject`: Player whose profile is changed.

Returns: The profile.

### Playerai_IsRoundEndState

```c
s32 Playerai_IsRoundEndState(void *actorObject);
```

Reports whether the player is in the round end states 19 to 21.

Behavior:

- A nonzero result means the player is already in one of the three round end states.

Parameters:

- `actorObject`: Player to test.

Returns: 1 when in a round end state, otherwise 0.

### Playerai_BuildEyeMarkerTransform

```c
void Playerai_BuildEyeMarkerTransform(Player1680 *player);
```

Builds the eye marker matrix at the player's eye position and stores it in the current buffer.

Behavior:

- The eye marker sits at the player's eye for the frame being built.

Parameters:

- `player`: Player whose marker matrix is built.

### Playerai_GetEligiblePlayerByIndex

```c
void *Playerai_GetEligiblePlayerByIndex(void *playerWorld, u32 eligiblePlayerIndex);
```

Returns the player at an index below 8 among those whose state byte is 0.

Behavior:

- The caller counts only eligible players, so an index skips those that sit out the round.

Parameters:

- `playerWorld`: World with the player list.
- `eligiblePlayerIndex`: Index below 8.

Returns: The player, or null.

### Playerai_ClearPlayerResetFlags

```c
void Playerai_ClearPlayerResetFlags(char *object);
```

Clears the state byte of every player whose profile state is 1.

Behavior:

- Players waiting for a reset are released back to normal play.

Parameters:

- `object`: World with the player list.

### Playerai_ResetAllPlayerHealth

```c
void Playerai_ResetAllPlayerHealth(void *object);
```

Clears each player's bonus and re-initializes its health.

Behavior:

- Every player loses its bonus and starts again with full starting health.

Parameters:

- `object`: World with the player list.

### Playerai_CountEligiblePlayers

```c
s32 Playerai_CountEligiblePlayers(char *object);
```

Counts the players whose profile state byte is 0.

Behavior:

- The caller learns how many players take part in the round.

Parameters:

- `object`: World with the player list.

Returns: The number of eligible players.

### Playerai_CountActivePlayers

```c
s32 Playerai_CountActivePlayers(char *object);
```

Counts the players whose actor state is nonzero.

Behavior:

- The caller learns how many players are currently in play.

Parameters:

- `object`: World with the player list.

Returns: The number of active players.

### Player_InitRecordDefaults

```c
void Player_InitRecordDefaults(void *recordMemory);
```

Sets a player record's states, keys, vectors and scalars to their defaults.

Behavior:

- A new player record starts in a known state, with default states, keys, vectors and scalars.

Parameters:

- `recordMemory`: Record to initialize.

### Playerai_TryEnterMotionFlagState

```c
s32 Playerai_TryEnterMotionFlagState(void *player, void *bodyActor);
```

Enters a player state when the body's motion flag 0x20000 is set and the player is not in a round end state.

Behavior:

- A body with the motion flag set pushes the player into its follow up state, except during round end. The result says whether it did.

Parameters:

- `player`: Player to change.
- `bodyActor`: Body whose motion state is read.

Returns: 1 when a state was entered, otherwise 0.

### Playerai_TryEnterBodyFlagState

```c
s32 Playerai_TryEnterBodyFlagState(void *player, void *bodyActor);
```

Enters a player state when the body definition flag 1 is set and the player is not in a round end state.

Behavior:

- A body whose definition carries the flag pushes the player into its follow up state, except during round end. The result says whether it did.

Parameters:

- `player`: Player to change.
- `bodyActor`: Body whose definition is read.

Returns: 1 when a state was entered, otherwise 0.

### Player_TryStartJump

```c
s32 Player_TryStartJump(void *player, LevelActor *actor);
```

Starts a jump when the jump input is pressed, the jump delay and motion flags allow it and the player is not in cooldown.

Behavior:

- Pressing jump launches the player when the delay and motion flags allow it and no cooldown runs. The result says whether it jumped.

Parameters:

- `player`: Player that jumps.
- `actor`: Body whose motion state and definition are read.

Returns: 1 when the jump started, otherwise 0.

### Player_ReturnZeroStub

```c
int Player_ReturnZeroStub(void *player, void *actor, s32 *stateFlags);
```

Stub that does nothing.

Behavior:

- Always reports zero and changes nothing, so a state that uses it never reacts.

Parameters:

- `player`: Player, unused.
- `actor`: Actor, unused.
- `stateFlags`: State flags, unused.

Returns: Always 0.

### Player_ZeroBodyVelocity

```c
void Player_ZeroBodyVelocity(void *unusedPlayer, LevelActor *actor);
```

Clears the body's velocity vector.

Behavior:

- The body stops moving.

Parameters:

- `unusedPlayer`: Player, unused.
- `actor`: Body whose velocity is cleared.

### Player_StartMovingOnStickInput

```c
void Player_StartMovingOnStickInput(struct SharedPlayer *player, void *bodyActor);
```

Switches to state 3 when the player has forward or side stick speed.

Behavior:

- A player who pushes the stick forward or sideways starts to move.

Parameters:

- `player`: Player to test.
- `bodyActor`: Body passed to the state change.

### Player_EmptyHandlerAfterStartMovingOnStickInput_de

```c
void Player_EmptyHandlerAfterStartMovingOnStickInput_de(void);
```

Empty handler.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Player_EmptyHandlerBeforeUpdateGroundMoveState_de

```c
void Player_EmptyHandlerBeforeUpdateGroundMoveState_de(void);
```

Empty handler.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Player_UpdateGroundMoveState

```c
void Player_UpdateGroundMoveState(struct SharedPlayer *player, void *bodyActor);
```

Updates ground movement: eases the stride roll, updates view angles and thrust, and returns to state 2 when the move input is released.

Behavior:

- A moving player strides, turns and thrusts, and goes back to standing once the move input is released.

Parameters:

- `player`: Player that moves on the ground.
- `bodyActor`: Body passed to the updates.

### Player_BeginJump

```c
void Player_BeginJump(Player *player, void *bodyActor);
```

Starts a jump by setting the body's vertical speed from its definition and adding the platform's motion.

Behavior:

- The player leaves the ground with an upward speed from its definition plus the motion of the platform under it.

Parameters:

- `player`: Player that jumps.
- `bodyActor`: Body whose speed is set.

### Player_UpdateJumpAscent

```c
void Player_UpdateJumpAscent(void *player, LevelActor *actor);
```

Updates the rising part of a jump with the ascent speed scale and leaves the state when its limit is reached.

Behavior:

- The player rises for a limited time during a jump and then stops rising.

Parameters:

- `player`: Player that jumps.
- `actor`: Body whose speed is updated.

### Player_UpdateJumpAirMotion

```c
void Player_UpdateJumpAirMotion(void *player, void *body);
```

Updates air motion after a jump: view angles and thrust, returning to state 2 once the body lands.

Behavior:

- A jumping player can still turn and steer in the air, and returns to standing on landing.

Parameters:

- `player`: Player in the air.
- `body`: Body whose speed and motion state are read.

### Player_BeginLateralLeap

```c
void Player_BeginLateralLeap(void *movementState, void *actorMotion);
```

Starts a lateral leap by setting the lateral speed from the stick side and the initial vertical speed.

Behavior:

- The player dives sideways in the stick's direction with a small upward hop.

Parameters:

- `movementState`: Player whose lateral speed is set.
- `actorMotion`: Body whose vertical speed is set.

### Player_UpdateLateralLeap

```c
void Player_UpdateLateralLeap(void *player, LevelActor *actor);
```

Ends the lateral leap in state 8 when the stick reverses or the duration ends, otherwise sets the leap speed, then updates the leap motion.

Behavior:

- The sideways dive runs for its duration and ends early when the stick reverses.

Parameters:

- `player`: Player that leaps.
- `actor`: Body whose vertical speed is set.

### Player_UpdateLeapMotion

```c
void Player_UpdateLeapMotion(s32 player, s32 body);
```

Updates the view angles and thrust of a leap and returns to state 2 once the body lands.

Behavior:

- A leaping player keeps turning and thrusting in the air and stands again on landing.

Parameters:

- `player`: Address of the player.
- `body`: Address of the body.

### Player_ClearGlobalFlagBit

```c
void Player_ClearGlobalFlagBit(void);
```

Clears bit 0x100000 of the global gameplay flags.

Behavior:

- One shared gameplay flag is switched off.

### Player_AbsorbImpact

```c
void Player_AbsorbImpact(void *player, LevelActor *actor);
```

Damps the player's stick, lateral and vertical speeds on impact, with a minimum vertical speed.

Behavior:

- Landing takes the player's speed away, but it keeps a minimum downward speed.

Parameters:

- `player`: Player that absorbs the impact.
- `actor`: Body whose vertical speed is damped.

### Player_DampMotion

```c
void Player_DampMotion(void *actorState, void *levelActor);
```

Damps the player's stick and lateral speeds and the body's vertical speed.

Behavior:

- The player's walking, sideways and vertical speeds shrink, so the player slows down.

Parameters:

- `actorState`: Player whose speeds are damped.
- `levelActor`: Body whose vertical speed is damped.

### Player_UpdateFloatPose

```c
void Player_UpdateFloatPose(void *playerState, LevelActor *actor);
```

Updates the float pose: sets the pose by the landing state, updates view angles and flying thrust and handles the float animation.

Behavior:

- A floating player takes the pose that fits how it landed, then turns and thrusts while the float animation plays.

Parameters:

- `playerState`: Floating player.
- `actor`: Body of the player.

### Player_ResetMovementInput

```c
void Player_ResetMovementInput(void *motionPlayerState, LevelActor *actor);
```

Clears the player's stick and lateral speeds, sets the movement scale and clears the body velocity.

Behavior:

- The player stops walking and the body stops moving, so a reset starts from stillness.

Parameters:

- `motionPlayerState`: Player to reset.
- `actor`: Body whose velocity is cleared.

### Player_ResetObjectVelocity

```c
void Player_ResetObjectVelocity(void *ownerActor, void *object);
```

Clears the actor's velocity vector.

Behavior:

- The actor stops moving.

Parameters:

- `ownerActor`: Owner actor, unused.
- `object`: Actor whose velocity is cleared.

### Player_EmptyHandlerAfterResetObjectVelocity_de

```c
void Player_EmptyHandlerAfterResetObjectVelocity_de(void);
```

Empty handler that follows the object velocity reset.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Player_EmptyHandlerBeforeAimPreviousPositionAtReset_de

```c
void Player_EmptyHandlerBeforeAimPreviousPositionAtReset_de(void);
```

Empty handler that precedes the previous position reset.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Player_AimPreviousPositionAtReset

```c
void Player_AimPreviousPositionAtReset(void *aimPlayerState);
```

Sets the player's previous position to a point 30 units from the weapon aim position toward the reset position.

Behavior:

- After a reset the player's last position lies just behind the weapon aim, so the first frame shows no jump.

Parameters:

- `aimPlayerState`: Player with the reset and aim positions.

### Player_EmptyHandlerAfterAimPreviousPositionAtReset_de

```c
void Player_EmptyHandlerAfterAimPreviousPositionAtReset_de(void);
```

Empty handler.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Player_ResetStunAndReleaseHandles

```c
void Player_ResetStunAndReleaseHandles(void *widget);
```

Clears the stun flags, cooldown and zoom of the actor and releases its sound handles.

Behavior:

- The player recovers from stun, zoom and cooldown, and its sounds are cut.

Parameters:

- `widget`: Actor to reset.

### Player_EmptyHandlerAfterResetStunAndReleaseHandles_de

```c
void Player_EmptyHandlerAfterResetStunAndReleaseHandles_de(void);
```

Empty handler.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Player_ResetStunFlags

```c
void Player_ResetStunFlags(void *actorState);
```

Clears the stun flags, cooldown and idle animation state of the actor.

Behavior:

- The player recovers from stun and cooldown and returns to the idle animation.

Parameters:

- `actorState`: Actor to reset.

### Player_EmptyHandlerAfterResetStunFlags_de

```c
void Player_EmptyHandlerAfterResetStunFlags_de(void);
```

Empty handler that follows the stun flag reset.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Playerai_BeginRoundEndWait

```c
void Playerai_BeginRoundEndWait(Player *widget);
```

Starts the round end wait: clears the wait counter, motion words, stun and cooldown and releases the sound handles.

Behavior:

- When the round ends, the player freezes in place, loses stun and cooldown, and its sounds stop.

Parameters:

- `widget`: Player entering the wait.

### Playerai_UpdateRoundEndWait

```c
void Playerai_UpdateRoundEndWait(Player *player);
```

Holds the player still during the round end wait, clearing its motion and stun and selecting the idle animation.

Behavior:

- During the round end wait the player stands idle and cannot move or be stunned.

Parameters:

- `player`: Player in the wait.

### Playerai_NoopRoundEndWaitFirst_de

```c
void Playerai_NoopRoundEndWaitFirst_de(void);
```

Empty round end wait handler.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Playerai_NoopRoundEndWaitSecond_de

```c
void Playerai_NoopRoundEndWaitSecond_de(void);
```

Empty round end wait handler.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Playerai_UpdateRoundEndViewAngles

```c
void Playerai_UpdateRoundEndViewAngles(s32 player, s32 body);
```

Updates the view angles of the round end wait.

Behavior:

- The camera angles keep following the player while the round end wait runs.

Parameters:

- `player`: Address of the player.
- `body`: Address of the body.

### Playerai_NoopRoundEndViewAngles_de

```c
void Playerai_NoopRoundEndViewAngles_de(void);
```

Empty handler that follows the round end view angle update.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Playerai_UpdateShortSequenceWait

```c
void Playerai_UpdateShortSequenceWait(void *player);
```

Eases the lean during a short sequence wait and ends the run once the wait limit passes.

Behavior:

- The player leans gently while a short scripted wait runs, and the run ends when the wait is over.

Parameters:

- `player`: Player in the wait.

### Playerai_NoopBastilleSquatStart

```c
void Playerai_NoopBastilleSquatStart(void);
```

Empty squat start handler.

Behavior:

- Does nothing, which keeps the squat handler table complete.

### Playerai_NoopBastilleSquatUpdate

```c
void Playerai_NoopBastilleSquatUpdate(void);
```

Empty squat update handler.

Behavior:

- Does nothing, which keeps the squat handler table complete.

### Playerai_SetRunEndFlag

```c
void Playerai_SetRunEndFlag(struct SharedPlayer *player);
```

Sets the run end flag 0x20 in the player's flags.

Behavior:

- The player is marked as having finished the run.

Parameters:

- `player`: Player to change.

### Playerai_UpdateRunEndTransition

```c
void Playerai_UpdateRunEndTransition(void *runEndPlayer);
```

After a delay, sets the player's overkill and tint state, ends the run and sets the run end model scale.

Behavior:

- A moment after a run ends, the player is tinted and scaled for the closing scene.

Parameters:

- `runEndPlayer`: Player in the transition.

### Playerai_RequestLifeRegenerationTrack

```c
void Playerai_RequestLifeRegenerationTrack(s32 requestValue);
```

Stores the life regeneration request and starts track 80 with the stored run end callback.

Behavior:

- The regeneration music begins and the run end handler follows when it finishes.

Parameters:

- `requestValue`: Request value to store.

### Playerai_UpdateSequenceWait

```c
void Playerai_UpdateSequenceWait(void *player);
```

Eases the lean during a sequence wait and ends the run once the wait limit passes.

Behavior:

- The player leans gently while a scripted wait runs, and the run ends when the wait is over.

Parameters:

- `player`: Player in the wait.

### Playerai_StartGroundDeathSequence

```c
void Playerai_StartGroundDeathSequence(void *player, void *body);
```

Starts the ground death sequence, type 10.

Behavior:

- A player killed on the ground plays the ground death sequence.

Parameters:

- `player`: Player that dies.
- `body`: Body passed to the sequence start.

### Playerai_ApplyLinkedProjectileStatus

```c
void Playerai_ApplyLinkedProjectileStatus(void *linkedActor, s32 statusArg, s32 projectileEvent);
```

Applies the projectile status to the player that controls the linked actor.

Behavior:

- A projectile status reaches the player who is controlling the linked actor.

Parameters:

- `linkedActor`: Actor linked to the projectile.
- `statusArg`: Status argument.
- `projectileEvent`: Projectile event.

### Playerai_ResetControllerMotion

```c
void Playerai_ResetControllerMotion(void *player);
```

Reinitializes the player's controller input from its bot or controller profile and clears its motion state.

Behavior:

- The player's input source is rebuilt for a human or a bot and its motion starts from zero.

Parameters:

- `player`: Player to reset.

### Playerai_HasWeaponClassType

```c
s32 Playerai_HasWeaponClassType(Player *player, s32 weaponId, s32 classType);
```

Reports whether a weapon's class entry list contains the class type for the player's mode.

Behavior:

- A nonzero result means the weapon belongs to the given class in the player's current mode.

Parameters:

- `player`: Player whose class mode is read.
- `weaponId`: Weapon index.
- `classType`: Class type to find.

Returns: 1 when the class type is present, otherwise 0.

### Playerai_ProbeCollisionAdjustedPosition

```c
s32 Playerai_ProbeCollisionAdjustedPosition(LevelActor *actor, CVector3 *position);
```

Moves the actor toward a position by a collision probe, restores its header and reports whether the probe stopped short.

Behavior:

- The actor tries to move toward a position and stops at geometry. A nonzero result means it stopped short.

Parameters:

- `actor`: Actor probed, its 0x50 byte header is saved and restored.
- `position`: Target position.

Returns: 1 when the position differs from the reached one, otherwise 0.

### Playerai_SumActivePlayerDistances

```c
f32 Playerai_SumActivePlayerDistances(void *roundContext, f32 *position);
```

Sums the distances from a position to each player that has a camera.

Behavior:

- The caller gets the total distance from a point to all players that have a camera.

Parameters:

- `roundContext`: Round with the player list.
- `position`: Position to measure from.

Returns: The summed distance.

### Playerai_IsStateThreeUpperAnimationGroup

```c
s32 Playerai_IsStateThreeUpperAnimationGroup(struct SharedPlayer *player);
```

Reports whether the player is in state 3 with an upper group walking animation.

Behavior:

- A nonzero result means the player is walking with an upper body animation of the first group.

Parameters:

- `player`: Player to test.

Returns: 1 when in the group, otherwise 0.

### Playerai_IsStateThreeLowerAnimationGroup

```c
s32 Playerai_IsStateThreeLowerAnimationGroup(struct SharedPlayer *player);
```

Reports whether the player is in state 3 with a lower group walking animation.

Behavior:

- A nonzero result means the player is walking with a lower body animation of the second group.

Parameters:

- `player`: Player to test.

Returns: 1 when in the group, otherwise 0.

### Playerai_IsStateFifteen

```c
int Playerai_IsStateFifteen(struct SharedPlayer *player);
```

Reports whether the player's action state is 15.

Behavior:

- A nonzero result means the player is in action state fifteen.

Parameters:

- `player`: Player to test.

Returns: 1 when the state is 15, otherwise 0.

### Playerai_RecoverOutOfBoundsActor

```c
void Playerai_RecoverOutOfBoundsActor(Player *player, LevelActor *actor);
```

Stops the actor's fall on a flagged surface, or places the player at a spawn point when it falls below the scene, and tracks its last grounded position.

Behavior:

- A player who falls out of the level lands back at a spawn point, and one on a flagged surface stops falling.

Parameters:

- `player`: Player to recover.
- `actor`: Body whose position is checked.

### Playerai_GetImpactSoundEnabled

```c
u8 Playerai_GetImpactSoundEnabled(s32 soundContext, s32 soundId);
```

Returns the bonus icon setting for sound 730 in local play, otherwise 1.

Behavior:

- Impact sound 730 follows a profile setting in local play, and every other sound stays on.

Parameters:

- `soundContext`: Sound context, unused.
- `soundId`: Sound id.

Returns: Nonzero when the sound is enabled.

### Playerai_UpdateOffsetMarker

```c
void Playerai_UpdateOffsetMarker(Player *actor, CDLight **slot, s32 kind, f32 distance);
```

Allocates or updates an offset marker light in front of the actor at a distance.

Behavior:

- A light marker floats in front of the actor at a set distance and follows it each frame.

Parameters:

- `actor`: Actor the marker follows.
- `slot`: Light slot that holds the marker.
- `kind`: Light kind to allocate.
- `distance`: Forward offset of the marker.

### Playerai_ReleaseMarkerSlot

```c
void Playerai_ReleaseMarkerSlot(void *ownerActor, s32 *markerSlot);
```

Releases the marker light held in a slot and clears the slot.

Behavior:

- The marker light in a slot goes away and the slot is free again.

Parameters:

- `ownerActor`: Owner actor, unused.
- `markerSlot`: Slot holding the light.

### Playerai_HasWeaponModeFlag

```c
int Playerai_HasWeaponModeFlag(short id, int mode);
```

Reports whether a weapon has the flag for a mode, bit 1 for mode 0 and bit 2 for mode 1.

Behavior:

- A nonzero result means the weapon supports the given fire mode.

Parameters:

- `id`: Weapon index.
- `mode`: Mode to test.

Returns: 1 when the flag is set, otherwise 0.

### Playerai_EmptyImpactSoundHook

```c
void Playerai_EmptyImpactSoundHook(void);
```

Empty impact sound hook.

Behavior:

- Does nothing, so an impact makes no extra sound.

### Playerai_ToggleActionFlagMode

```c
void Playerai_ToggleActionFlagMode(Player *player);
```

Toggles the player's action flag mode in single player unless flagged actions are suppressed.

Behavior:

- In single player the action flag mode flips each time it is used, unless flagged actions are suppressed.

Parameters:

- `player`: Player to change.

### Playerai_SelectAlternateWeapon

```c
void Playerai_SelectAlternateWeapon(Player *player);
```

Selects the alternate weapon of the player's current one in single player unless locked or suppressed.

Behavior:

- In single player the current weapon swaps to its alternate form unless the weapon is locked or switching is suppressed.

Parameters:

- `player`: Player whose weapon is changed.

### Playerai_UpdateSurfaceHeightEffect

```c
void Playerai_UpdateSurfaceHeightEffect(void *surface, CVector3 *position);
```

Sets the clamped audio level from the height of a flagged surface above its polygon height at a position.

Behavior:

- A flagged surface changes the audio level with how high a position sits above it.

Parameters:

- `surface`: Surface with the flags and triangle.
- `position`: Position to measure at.

### Playerai_EmptySurfaceHeightEffectHook

```c
void Playerai_EmptySurfaceHeightEffectHook(void);
```

Empty hook that follows the surface height effect.

Behavior:

- Does nothing, so the surface effect has no extra step.

### Playerai_PlayerHasAmmoForWeapon

```c
s32 Playerai_PlayerHasAmmoForWeapon(void *player, s32 requestedWeaponType);
```

Reports whether a player has ammo for a weapon type by the weapon's ammo class.

Behavior:

- A nonzero result means the player can still fire the weapon, judged by the ammo class it draws on.

Parameters:

- `player`: Player whose ammo is read.
- `requestedWeaponType`: Weapon type, below 22.

Returns: Nonzero when ammo is available, otherwise 0.

### Playerai_ReturnZero

```c
int Playerai_ReturnZero(void);
```

Stub that returns zero.

Behavior:

- Always reports zero, so a state that uses it never reacts.

Returns: Always 0.

### Playerai_TryEnterLandedState

```c
s32 Playerai_TryEnterLandedState(void *player, LevelActor *actor);
```

Switches to state 2 when the body has landed.

Behavior:

- Once the body touches the ground the player returns to standing. The result says whether it did.

Parameters:

- `player`: Player to change.
- `actor`: Body whose speed and motion state are read.

Returns: 1 when the state was entered, otherwise 0.

### Playerai_SelectMovementAnimation

```c
void Playerai_SelectMovementAnimation(Player *object);
```

Selects the player's movement animation from its stick speed and model, unless a fire animation is running.

Behavior:

- The player's walking animation follows its stick speed and model, and a firing animation is never interrupted.

Parameters:

- `object`: Player whose animation is set.

### Playerai_EmptyMovementAnimationHook

```c
void Playerai_EmptyMovementAnimationHook(void);
```

Empty hook that follows the movement animation choice.

Behavior:

- Does nothing, so the animation choice has no extra step.

### Playerai_AdvanceCurrentRunEndState

```c
void Playerai_AdvanceCurrentRunEndState(void);
```

Ends the run of the sequence player or sets its state 34, then marks the sequence window enabled and completion cleared.

Behavior:

- The finishing step of a run moves the sequence player on, and the sequence window opens for the next scene.

### Playerai_UpdateStoredRunEndPlayer

```c
void Playerai_UpdateStoredRunEndPlayer(void);
```

Updates the run end of the stored life regeneration player.

Behavior:

- The player remembered for the life regeneration scene gets its run end handled.

### Playerai_ResetMotionAndSelectIdleAnimation

```c
void Playerai_ResetMotionAndSelectIdleAnimation(Player *player);
```

Clears the player's motion words, stun and idle state and selects the idle animation.

Behavior:

- The player stands still, recovers from stun and plays the idle animation.

Parameters:

- `player`: Player to reset.

### Playerai_ReleasePlayerResource

```c
void Playerai_ReleasePlayerResource(ResourceLoadState *resourceLoadState);
```

Resets the controller mode, compacts the cache and releases the resource held by the load state.

Behavior:

- A loaded player resource is freed and the cache is packed, so the memory is usable again.

Parameters:

- `resourceLoadState`: Load state with the resource handle.

### Playerai_EmptyPlayerResourceHook

```c
void Playerai_EmptyPlayerResourceHook(void);
```

Empty hook that follows the player resource release.

Behavior:

- Does nothing, so the release has no extra step.

### Playerai_RespawnFragTagPlayer

```c
void Playerai_RespawnFragTagPlayer(void *player);
```

Gives the player the frag tag bonus and plays the sound of the frag tag skin at its position.

Behavior:

- A frag tag player returns with the bonus marker and its skin's voice plays where it stands.

Parameters:

- `player`: Player that respawns as the tagged one.

### Playerai_CountTrailingSpaces

```c
s32 Playerai_CountTrailingSpaces(s32 textAddress, s32 length);
```

Counts the trailing spaces of a text of a given length.

Behavior:

- The caller learns how many spaces end a text, so names can be trimmed.

Parameters:

- `textAddress`: Address of the text.
- `length`: Length of the text.

Returns: The number of trailing spaces.

---

## Related

- Uses: [roam](../../Include/Ai/Nav/roam.md), [player_updatefragtagselection_data_player_updatefragtagselection_data](../../Include/Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.md), [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [Include/Ai/player_layouts](../../Include/Ai/player_layouts.md), [playerai_updatedelayeddamage__player](../../Include/Ai/playerai_updatedelayeddamage__player.md), [ai_behaviour_types](../../Include/Common/ai_behaviour_types.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [output](../../Include/Common/output.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [player_action_and_pose_views](../../Include/Common/player_action_and_pose_views.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [track_spline](../../Include/Common/track_spline.md), [audio](../../Include/Engine/Audio/audio.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [player_updatefragtagselection_data](../../Include/Gfx/player_updatefragtagselection_data.md), [pak_load](../../Include/Menu/pak_load.md), [shared_reactioninteraction](../../Include/Render/shared_reactioninteraction.md), [weapon_initializechargeandstartupcues_data](../../Include/Render/weapon_initializechargeandstartupcues_data.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [cbarrel](cbarrel.md), [cteamselect](cteamselect.md), [player_updateplayercamera](player_updateplayercamera.md), [instcol](../Engine/Unicol/instcol.md), [contpad](../Engine/contpad.md), [gregion](../Engine/gregion.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
