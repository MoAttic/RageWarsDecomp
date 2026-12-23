<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player.md) | [Up](../../Home.md) | [Next](playerai.md)

# player_updateplayercamera

Source: `Include/Ai/player_updateplayercamera.h`, `Source/Ai/player_updateplayercamera.c`

## Data

### struct Desc

```c
struct Desc
```

A character description with its ammo caps.

Behavior:

- Ammo limits of a character come from the four caps stored here.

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

Returns the game status counters used by the HUD.

Returns: Pointer to the counters of g_gameSettings.

### Player_DrawHeadsUpDisplay

```c
void Player_DrawHeadsUpDisplay(Shared_HudPlayer *player, Shared_HudView *view);
```

Draws a player's HUD for one frame: health and hurt flash, lives, score, name ticker, power up icons, zoom gauge, ammo pips and team overlays.

Behavior:

- A player's screen shows health, lives, score, name, power ups and zoom guides, and the health flashes when hurt.

Parameters:

- `player`: HUD player whose animations and counters are drawn.
- `view`: HUD view with the viewport rectangle.

### Player_UpdatePlayerCamera

```c
void Player_UpdatePlayerCamera(PlayerWeaponsUpdatePlayerCamera *player, BodyWeaponsUpdatePlayerCamera *body);
```

Sets the camera from the player's angles, sway and zoom (or the debug throw orbit), refreshes the view and updates the aim and lock marker.

Behavior:

- The camera sits at the player's eye and follows the aim, with sway and zoom applied.

Parameters:

- `player`: Player with the camera mode, angles and input.
- `body`: Body with the heading and position.

### Player_UpdateHealthRegeneration

```c
void Player_UpdateHealthRegeneration(SharedPlayer *player);
```

Regenerates a player's health toward the maximum, quickly under flag 4, otherwise by speed while moving in local play.

Behavior:

- A hurt player slowly heals, faster with the right flag and when walking in local play.

Parameters:

- `player`: Player whose health is raised.

### Player_UpdateBodyMovementAndActions

```c
void Player_UpdateBodyMovementAndActions(SharedPlayer *player);
```

Updates a player's body each frame: damage timers, movement collisions, triggers, state changes and ammo and action handling.

Behavior:

- Each frame a player's body takes damage over time, moves and collides, reacts to triggers and state changes, and handles ammo and actions.

Parameters:

- `player`: Player whose body, state and actions are updated.

### Player_SetPlayerState

```c
s32 Player_SetPlayerState(SharedPlayer *player, void *stateContext, s32 state);
```

Switches a player to a new state unless the round end rule refuses, running the state's entry handler and loading its timer and parameter.

Behavior:

- A player enters the requested state and runs its start routine, unless the round end rules refuse the change.

Parameters:

- `player`: Player to change.
- `stateContext`: Context passed to the entry handler.
- `state`: State to enter.

Returns: 1 when the entry handler left the state in place, otherwise 0.

### Player_UpdateMovementSpeedFactor

```c
void Player_UpdateMovementSpeedFactor(void *actorView, void *bodyActor, PlayerGroundContactView *ground);
```

Sets the player's movement speed factor from its state, the character's speed, the computer skill, the game option and the ground.

Behavior:

- How fast a player may move depends on its state, character, ground and mode.

Parameters:

- `actorView`: Player whose factor is set.
- `bodyActor`: Body actor with the definition speed.
- `ground`: Ground contact with the speed factor and flags, may be null.

### Player_HasAmmoForMode

```c
s32 Player_HasAmmoForMode(void *object, s32 weaponNumber);
```

Checks the ammo required by the selected primary or alternate weapon mode.

Behavior:

- A nonzero result means the player has enough ammo for the weapon's current fire mode.

Parameters:

- `object`: Player whose ammo is checked.
- `weaponNumber`: Weapon index.

Returns: Nonzero when the player has enough ammo, otherwise 0.

### Player_AddAmmo

```c
s32 Player_AddAmmo(void *player, s32 slot, s32 amount);
```

Adds ammo to a slot up to its capacity and queues a weapon for a previously empty slot.

Behavior:

- Ammo is added up to the cap, and the weapon of a slot that was empty becomes available.

Parameters:

- `player`: Player that receives the ammo.
- `slot`: Ammo slot, -1 for none.
- `amount`: Amount to add.

Returns: 1 when the slot had room, otherwise 0.

### Player_IsAmmoPickupBelowCapacity

```c
s32 Player_IsAmmoPickupBelowCapacity(void *context, s32 pickupType);
```

Reports whether the ammo count of a pickup's slot is below its capacity, 0 for an unknown pickup.

Behavior:

- A nonzero result means the player has room for the pickup's ammo, and an unknown pickup never does.

Parameters:

- `context`: Player whose ammo is checked.
- `pickupType`: Pickup type to look up.

Returns: 1 when below capacity, otherwise 0.

### Player_TryEnterHitReactionState

```c
s32 Player_TryEnterHitReactionState(void *player, void *bodyActor);
```

Starts the player's ducking states from the input flags and the body motion.

Behavior:

- A player ducks when the input and body motion call for it. A nonzero result means a ducking state began.

Parameters:

- `player`: Player whose pose is read.
- `bodyActor`: Body with the input flags and motion.

Returns: 1 when a state was entered, otherwise 0.

### Player_TryThrowSelectedActor

```c
s32 Player_TryThrowSelectedActor(void *playerObject, void *positionObject, s32 *stateFlags);
```

Tries to throw the selected actor at the current actor instance, positioning it by the throw offsets.

Behavior:

- A player throws its held actor where it is looking. A nonzero result means the throw happened.

Parameters:

- `playerObject`: Player with the selection and flags.
- `positionObject`: Position and angle of the throw.
- `stateFlags`: State flags updated by the throw.

Returns: 1 when a throw was started, otherwise 0.

### Player_UpdateViewAngles

```c
void Player_UpdateViewAngles(Player *player, Player *body, ViewTuning *tuning);
```

Eases the player's pitch and yaw offsets from the view rates and the profile's sensitivities.

Behavior:

- The player's view turns smoothly with the stick, and the profile's sensitivity sets how fast.

Parameters:

- `player`: Player whose offsets are eased, ignored when locked or in cooldown.
- `body`: Body, unused.
- `tuning`: View tuning with the rates and scales.

### Player_UpdateGroundThrustAndBoost

```c
void Player_UpdateGroundThrustAndBoost(SharedPlayer *player, PlayerBodyPositionYawView *body, SharedMovement *movementProfile);
```

Updates player forward, strafe and impulse velocities, accumulates movement and plays the impulse sound.

Behavior:

- A walking player speeds up and slows down smoothly, with boosts and pushes added to the stick movement.

Parameters:

- `player`: Player whose speeds are updated.
- `body`: Body with the position and yaw.
- `movementProfile`: Movement profile with the limits and boost sound.

### Player_UpdateFlyingThrustAndBoost

```c
void Player_UpdateFlyingThrustAndBoost(SharedPlayer *player, PlayerBodyMotionView *body, SharedMovement *movementProfile);
```

Updates flying player thrust and impulses, transforms movement into world space and applies descent and roll.

Behavior:

- A flying player speeds up and slows down smoothly in the direction it looks, with boosts and pushes added.

Parameters:

- `player`: Player whose speeds are updated.
- `body`: Body with the motion state.
- `movementProfile`: Movement profile with the limits and boost sound.

### Player_UpdateWeaponSwayAndBob

```c
void Player_UpdateWeaponSwayAndBob(SharedPlayer *player, LevelActor *camera);
```

Settles the weapon sway and applies the walking bob unless the player is recoiling.

Behavior:

- The held weapon settles after movement and bobs while the player walks, but not while it recoils.

Parameters:

- `player`: Player whose sway and bob are updated.
- `camera`: Camera actor whose heading orients the offsets.

### Player_EaseOwnerHeightEffect

```c
void Player_EaseOwnerHeightEffect(struct EffectOwnerObject *object);
```

Eases the object's effect value toward a level taken from its owner's height, or a default without an owner.

Behavior:

- An effect follows the height of its owner smoothly, and takes a stock height when it has no owner.

Parameters:

- `object`: Effect owner object.

---

## Related

- Uses: [player_updatefragtagselection_data_player_updatefragtagselection_data](../../Include/Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.md), [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [player_updateplayercamera_layouts](../../Include/Ai/player_updateplayercamera_layouts.md), [playerai_updatedelayeddamage__player](../../Include/Ai/playerai_updatedelayeddamage__player.md), [shared_pickupgoalnode](../../Include/Ai/shared_pickupgoalnode.md), [game_session](../../Include/Common/game_session.md), [player_action_and_pose_views](../../Include/Common/player_action_and_pose_views.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [small_records](../../Include/Common/small_records.md), [types](../../Include/types.md), [cteamselect](cteamselect.md), [PLTFMCOL](../Engine/Unicol/PLTFMCOL.md), [instcol](../Engine/Unicol/instcol.md), [gregion](../Engine/gregion.md)
- Used By: [multiplayeroptions](../../Include/Common/multiplayeroptions.md), [Source/Ai/player](player.md), [Source/Menu/pak](../Menu/pak.md)
- Related Blobs: none
