<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player.md) | [Up](../../Home.md) | [Next](playerai.md)

# player_updateplayercamera

Source: `Include/Ai/player_updateplayercamera.h`, `Source/Ai/player_updateplayercamera.c`

## Data

### struct PlayerIntelligence

```c
struct PlayerIntelligence
```

The intelligence block of a player character definition.

Behavior:

- Computer players read their skill, comfort ranges, weapon lists, body size and ammo caps from it.

### struct Desc

```c
struct Desc
```

A character definition: the common intelligence header followed by the player block.

Behavior:

- Ammo limits of a character come from intelligence.ammoMax.

### struct Shared_HudPlayer

```c
struct Shared_HudPlayer
```

Player record as the display's prototype names it.

Behavior:

- Player_DrawHeadsUpDisplay reads and updates the viewer's state through record.

### struct ViewTuning

```c
struct ViewTuning
```

No docblock yet.

## Functions

### hudRules

```c
static inline CGameStatus *hudRules(void);
```

Gives the HUD short access to the active game rule and status counters.

Behavior:

- Returns the address of g_gameSettings.counters; no side effects.

Returns: Pointer to the counters, never null.

### Player_DrawHeadsUpDisplay

```c
void Player_DrawHeadsUpDisplay(Shared_HudPlayer *player, GameplayCamera *view);
```

Draws and animates one player's on screen display for the current frame.

Behavior:

- Does nothing in game states 8 and 11. Draws the aim HUD, both selection wheels, item menu, health, hurt flash, lives, score and name ticker, frag tag or capture counts, status icons, zoom gauge, weapon 12 ammo pips and team markers, gated by game settings. Also advances mover scripts, flash alpha, icon frames, name fades and the related HUD record fields, and appends to the display list.

Parameters:

- `player`: Player record of the viewer; animation and counter fields are updated.
- `view`: Camera whose viewport rectangle places and scales the display.

Note: When the status icon fades out, the code clears iconState rather than statusState.

### Player_UpdatePlayerCamera

```c
void Player_UpdatePlayerCamera(PlayerWeaponsUpdatePlayerCamera *playerView, BodyWeaponsUpdatePlayerCamera *bodyView);
```

Positions a player's view camera for this frame and refreshes aim and lock-on display state.

Behavior:

- With a view and camera mode 1, passes the eye position (height at least 40.96), heading, angles plus sway and zoom to Gsky_SetPlayerViewInputs. Mode 2 orbits the body, adjusting the debug orbit globals from input bits 0x100, 0x200, 0x400 and 0x800. Then updates the view projection. Always calls Playerai_UpdateAimAndLockMarker.

Parameters:

- `playerView`: Player record with camera mode, view, angles, sway, eye offsets and input.
- `bodyView`: Player record supplying position, heading, rotation and room.

### Player_UpdateHealthRegeneration

```c
void Player_UpdateHealthRegeneration(Player *player);
```

Restores some of a living player's health each frame when the regeneration conditions hold.

Behavior:

- With flags bit 4 and positive health, adds elapsed time times the fast rate, caps at maximum and also writes the actor and mirrored health. Otherwise, only when settings.local is set, a definition speed at or above the threshold and nonzero health add an amount proportional to that speed, capped at maximum; this is skipped when the control flag and tag mode are both set.

Parameters:

- `player`: Player whose health is raised.

Note: The slow path tests the speed stored in the definition, not the current movement speed.

### Player_UpdateBodyMovementAndActions

```c
void Player_UpdateBodyMovementAndActions(Player *player);
```

Runs a player's per-frame simulation from timers and movement through world interaction and state upkeep.

Behavior:

- Scales g_frameElapsedTime by the player's time effects (restoring it after movement), updates health and damage, runs the pose handler, moves with collision, applies surface damage, links, triggers, pickups and teleports, and handles falling out of the level. It then updates animation, models, cheats, weapon and team wheels, the item menu and the timed reaction effects.

Parameters:

- `player`: Player to simulate; its actor record, input, timers, weapons and effects are updated.

Note: Input "pressed" words are cleared for the movement step, then the saved input is restored.

### Player_SetPlayerState

```c
s32 Player_SetPlayerState(Player *player, void *stateContext, s32 state);
```

Pointer hazard: state is not range checked before indexing the state table.

Moves a player into a new pose state and runs that state's entry handler.

Behavior:

- Refuses (when g_gameSettings.local is set and the round is ending) all but states 19 to 21. Otherwise saves the previous pose and timer, clears weapon flag 0x800000, stores the state, calls its enter handler, loads the resulting state's timer and nonzero animation parameter, and clears poseTimer when the handler did not change the state.

Parameters:

- `player`: Player to change.
- `stateContext`: Context passed to the enter handler.
- `state`: Index into the player's state table.

Returns: 1 when the player is left in the requested state, otherwise 0.

### Player_UpdateMovementSpeedFactor

```c
void Player_UpdateMovementSpeedFactor(void *actorView, void *bodyActor, struct RegionSet *ground);
```

Recomputes how strongly a player's velocity translates into movement this frame.

Behavior:

- Writes cameraScale: a base factor for poses 0 and 1, otherwise the definition speed, scaled twice by computer difficulty (0 or 1; 2 is unscaled), by the g_gameSettings speed factor when enabled, and by the ground speed factor when motion state bits 3 are clear and the actor is grounded or the ground has 0x800.

Parameters:

- `actorView`: Player whose factor is written.
- `bodyActor`: LevelActor supplying the definition speed and motion state.
- `ground`: Model record under the actor, or null.

Note: A computer difficulty outside 0 to 2 is overwritten with 0 in the profile.

### Player_HasAmmoForMode

```c
s32 Player_HasAmmoForMode(void *object, s32 weaponNumber);
```

Pointer hazard: weaponNumber is not range checked.

Tests whether a player can afford one shot of a weapon in the current fire mode.

Behavior:

- Picks the ammo slot from the weapon class for fire mode 1, else the alternate class. Weapon 3 needs 3 or 25 rounds (modes 1 and 2) and weapon 4 needs 5 or 48; others need the cost in the class record.

Parameters:

- `object`: Player whose ammo and fire mode (gear) are read.
- `weaponNumber`: Index into g_weaponInfoByType.

Returns: 1 when there is enough ammo, 0 when not, -1 when there is no ammo slot or cost or the mode is not 1 or 2.

### Player_AddAmmo

```c
s32 Player_AddAmmo(void *player, s32 slot, s32 amount);
```

Pointer hazard: Slot -1 still reads ammo[-1], and writes it if its value is negative.

Grants ammo to one of a player's slots without exceeding its capacity.

Behavior:

- Takes capacity from the definition, or, when controllerMode is 1, the base table plus a profile bonus for human players. Below capacity, adds amount and clamps; filling an empty slot 0, 1 or 2 also sets weaponWheel.m_DisplaySlot to 1, 5 or 4.

Parameters:

- `player`: Player receiving ammo.
- `slot`: Ammo slot index, or -1 for none.
- `amount`: Rounds to add.

Returns: 1 when the slot was below capacity, otherwise 0.

### Player_IsAmmoPickupBelowCapacity

```c
s32 Player_IsAmmoPickupBelowCapacity(void *context, s32 pickupType);
```

Pointer hazard: For a slot of -1 it reads ammo[-1] and compares it with 0.

Tells whether a player still has room for the ammo a pickup type would give.

Behavior:

- Looks up the pickup with Pickup_FindAmmoEntry and compares its slot's ammo with the capacity rule used by Player_AddAmmo. Writes nothing.

Parameters:

- `context`: Player whose ammo is checked.
- `pickupType`: Pickup type id.

Returns: 1 when below capacity, 0 when full or the type is not an ammo pickup.

### Player_TryEnterHitReactionState

```c
s32 Player_TryEnterHitReactionState(void *player, void *bodyActor);
```

Starts a ducking pose when the player's input or downward motion calls for one.

Behavior:

- Unless already in pose 9 to 12 or 38: motion bit 0x1000 enters pose 12, or in poses 19 to 21 latches bit 0x1000 in movementFlags. Otherwise, outside poses 19 to 21, motion bits 0x2003 equal to 0x2000 with vertical velocity at most 0 and above the limit enter pose 10. Uses Player_SetPlayerState.

Parameters:

- `player`: Player whose pose is read and changed.
- `bodyActor`: LevelActor supplying input flags and vertical velocity.

Returns: 1 when a change to pose 10 or 12 was requested, otherwise 0.

### Player_TryThrowSelectedActor

```c
s32 Player_TryThrowSelectedActor(void *playerObject, void *positionObject, s32 *stateFlags);
```

Handles a flagged player colliding with an enemy, flinging the enemy or only shaking the player's view.

Behavior:

- Requires player flag 0x8000 and a touched instance that is a kind 1 actor with definition kind 1, other than the selected actor, which must be set. An active actor gets velocity from the player's speed and angle, timer -1 and state 52 (flag 0x200 too if the selected actor's kind is 46), with a heavy shake; otherwise only a light shake starts.

Parameters:

- `playerObject`: Player record of the thrower.
- `positionObject`: Position and facing angle of the player.
- `stateFlags`: Unused.

Returns: 1 when the contact was handled, otherwise 0.

### Player_UpdateViewAngles

```c
void Player_UpdateViewAngles(Player *player, Player *body, ViewTuning *tuning);
```

Turns the player toward the stick yaw and eases the view pitch, using profile sensitivity and state damping.

Behavior:

- Does nothing while locked or in cooldown. Eases body heading toward the steer input unless the surface bits 0x6000 equal 0x2000 or yawScale is 0, and eases pitchOffset toward the scaled pitch input. Rates shrink with chargeBlend; control settings can fix the pitch rate at 0.5 or 0.8.

Parameters:

- `player`: Player supplying input and profile; pitchOffset is updated.
- `body`: Actor whose heading is turned.
- `tuning`: Yaw and pitch rates and scales for the current movement mode.

### Player_UpdateGroundThrustAndBoost

```c
void Player_UpdateGroundThrustAndBoost(Player *player, Player *body, SharedMovement *movementProfile);
```

Integrates a walking player's forward, strafe and boost speeds into this frame's movement.

Behavior:

- Does nothing during a cinema sequence or while lockState is set. Accelerates or decays stick and lateralSpeed, clamps their combined motion, adds forward and side boosts (actionFlags 8 and 4, buttonHistory[1] 1 and 2) and adds the result times movementTimeScale to previousPosition. A boost adds 7.5 cooldown and plays the boost sound.

Parameters:

- `player`: Player whose speeds, cooldown and movement target are updated.
- `body`: Actor supplying heading and sound position.
- `movementProfile`: Limits, accelerations, decays and boost sound.

### Player_UpdateFlyingThrustAndBoost

```c
void Player_UpdateFlyingThrustAndBoost(Player *player, LevelActor *body,SharedMovement *movementProfile);
```

Integrates aim-relative movement for a player in free flight or swimming, including boosts and lift.

Behavior:

- Accelerates or decays stick and lateralSpeed, applies boosts, rotates the result by the aim quaternion and adds it times movementTimeScale to previousPosition. Lift inputs raise the body's vertical velocity; while it is negative, a speed-scaled gravity term is subtracted. Eases lean, and a boost adds 7.5 cooldown and plays the boost sound.

Parameters:

- `player`: Player whose speeds, cooldown, lean and movement target are updated.
- `body`: Actor whose vertical velocity is changed and whose aim orients movement.
- `movementProfile`: Limits, accelerations, decays, lift values and boost sound.

### Player_UpdateWeaponSwayAndBob

```c
void Player_UpdateWeaponSwayAndBob(Player *player, LevelActor *camera);
```

Lets view sway settle and applies the walking bob to the eye height and offsets.

Behavior:

- Skipped while cooldown is positive. Eases lean, kickYaw and sway to 0, caps and decays bobSpeed and bobStrength (both cleared below strength 0.06), then eases baseHeight toward 0.9 of the definition height (82.944 without one) plus the bob, and sideOffset and forwardOffset along the camera yaw.

Parameters:

- `player`: Player whose sway and bob fields are updated.
- `camera`: Actor whose yaw orients the offsets.

### Player_EaseOwnerHeightEffect

```c
void Player_EaseOwnerHeightEffect(struct EffectOwnerObject *object);
```

Smoothly moves an object's height-derived value toward the level set by its owner.

Behavior:

- Eases effect740 at rate 0.5 toward the owner height times g_playerOwnerHeightEffectTuning[0], or toward element 1 when there is no owner.

Parameters:

- `object`: Object with the owner pointer and the eased value. MUST NOT be null.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [Include/Ai/player_layouts](../../Include/Ai/player_layouts.md), [playerai_updatedelayeddamage__player](../../Include/Ai/playerai_updatedelayeddamage__player.md), [game_session](../../Include/Common/game_session.md), [gameplay_camera](../../Include/Common/gameplay_camera.md), [player_action_and_pose_views](../../Include/Common/player_action_and_pose_views.md), [small_records](../../Include/Common/small_records.md), [vector](../../Include/Common/vector.md), [types](../../Include/types.md), [cteamselect](cteamselect.md), [insthdr](../Engine/Instance/insthdr.md), [PLTFMCOL](../Engine/Unicol/PLTFMCOL.md), [instcol](../Engine/Unicol/instcol.md), [contpad](../Engine/contpad.md), [gregion](../Engine/gregion.md)
- Used By: [multiplayeroptions](../../Include/Common/multiplayeroptions.md), [attack_selectweightedattackbehavior](../../Include/Game/attack_selectweightedattackbehavior.md), [Source/Ai/player](player.md), [playerai](playerai.md), [Source/Menu/pak](../Menu/pak.md), [Source/Ovlgame/player](../Ovlgame/player.md), [ai](../ai.md)
- Related Blobs: none
