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
void Player_DrawRedMarkerPrism(Player *player, void *camera);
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
static inline s32 Weapons_TargetShielded(NavActor *target);
```

Reports whether the target's view has an active shield.

Parameters:

- `target`: Target view to test.

Returns: 1 when shielded, otherwise 0.

### Playerai_CanLockTarget

```c
s32 Playerai_CanLockTarget(Player *attacker, NavActor *target);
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
void Player_BuildAimMarkerMatrices(Player *player, CVector3 *target, CVector3 *normal);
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
void Playerai_DrawProjectedAimIcon(PlayerCamera *view, CVector3 *point, s32 icon, f32 frame, f32 scale, f32 size);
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
void Playerai_DrawAimHud(Player *player, void *view);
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
void Playerai_DrawAmmoCounters(PowerHudPlayer *player, GameplayCamera *view);
```

Draws the ammo counters of a power HUD player with animated movers and numbers.

Behavior:

- The ammo counters of the power HUD slide in and show the current counts as numbers.

Parameters:

- `player`: Power HUD player with the counters.
- `view`: HUD view with the viewport size.

### try_jump_Player_UpdateFlyMode

```c
static inline s32 try_jump_Player_UpdateFlyMode(Player *player, BodyPlayerUpdateStandingState *body);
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
void Player_UpdateStandingState(Player *player, BodyPlayerUpdateStandingState *body);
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
static inline s32 try_jump_Player_UpdateWadingState(Player *player, BodyPlayerUpdateWadingState *body);
```

Enters state 5 when the jump input is pressed on solid ground and the player is not stunned.

Parameters:

- `player`: Player to test.
- `body`: Body with the flags and surface.

Returns: 1 when the jump started, otherwise 0.

### Player_UpdateWadingState

```c
void Player_UpdateWadingState(Player *player, BodyPlayerUpdateWadingState *body);
```

Updates the wading state: picks the idle or moving mode, updates view angles and thrust and leaves the state on a flag change.

Behavior:

- A wading player moves through shallow water with its own idle and moving poses and leaves the state when the water flag changes.

Parameters:

- `player`: Wading player.
- `body`: Body with the flags.

### Player_UpdateFloatingState

```c
void Player_UpdateFloatingState(Player *player, BodyPlayerUpdateFloatingState *body);
```

Updates the floating state: picks the idle or moving mode, sways the view and updates flying thrust.

Behavior:

- A floating player bobs in place or drifts with flying thrust, and the view sways with it.

Parameters:

- `player`: Floating player.
- `body`: Body with the flags.

### Player_UpdateSwimmingState

```c
void Player_UpdateSwimmingState(Player *player, Player *body);
```

Updates swimming turn, pitch, stride motion, sounds and animation.

Behavior:

- A swimming player turns and pitches with the stick, strokes forward and makes swimming sounds and animation.

Parameters:

- `player`: Swimming player.
- `body`: Body of the player.

### Playerai_ResetPlayerAfterDeath

```c
void Playerai_ResetPlayerAfterDeath(Player *player, Player *body);
```

Resets a player after death: clears its motion, releases handles and opens the death dialog or starts the respawn by slot and mode.

Behavior:

- A dead player is cleared of motion and handles, then either sees the death dialog or respawns, depending on slot and mode.

Parameters:

- `player`: Player to reset.
- `body`: Body view with the motion.

### Playerai_TryStartPlayerSequence

```c
void Playerai_TryStartPlayerSequence(Player *playerActor, void *bodyActor, s32 sequenceType);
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
void Playerai_UpdateMountedMovement(Player *player, Player *body);
```

Updates a mounted player's yaw and sway from the stick and a ride wave and moves the player with its mount.

Behavior:

- A mounted player turns with the stick and sways with the ride, and travels wherever its mount goes.

Parameters:

- `player`: Mounted player.
- `body`: Body with the position and yaw.

### Playerai_UpdateHazardDamage

```c
void Playerai_UpdateHazardDamage(Player *player);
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
void Playerai_ApplyStun(Player *player, f32 amount);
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
void Playerai_CreditDamageSource(Player *damagedPlayer, TransientPlayerDamagePacket *damagePacket);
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

### Playerai_DrawPlayersForCamera

```c
void Playerai_DrawPlayersForCamera(void *world, void *view);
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
void Playerai_SetTrackedRecordValue(PlayerHudEffect *record, int newValue);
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
f32 Playerai_GetSequenceFade(Player *rampState);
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
int Playerai_IsHealthBelowThreshold(struct Player *object, s32 choiceId);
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
int Playerai_IsPlayerInactive(struct Player *player);
```

Reports whether the player's health is zero.

Behavior:

- A player with no health left counts as inactive.

Parameters:

- `player`: Player to test.

Returns: 1 when the health is zero, otherwise 0.

### Playerai_IsAlternateFireHeld

```c
int Playerai_IsAlternateFireHeld(struct Player *object);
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
