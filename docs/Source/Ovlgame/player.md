<!-- cakeunbake:generated, do not edit by hand -->

[Prev](dynlight.md) | [Up](../../Home.md) | [Next](scene.md)

# player

Source: `Source/Ovlgame/player.c`

## Data

### struct RespawnPair

```c
struct RespawnPair
```

Reset a player for a new life: restore health, clear status timers and effects, and drop any carried object.

## Functions

### Player_InitActorParts

```c
void Player_InitActorParts(SharedPlayer *player, LevelPlacedActorRecord *rec, s32 mode, s32 index);
```

Initializes a player actor and its weapon part: sets the callbacks and flag bits, starts the weapon state and copies the placed scale into the actor.

Parameters:

- `player`: Player actor whose two parts are initialized.
- `rec`: Placed actor record both parts are built from.
- `mode`: Mode value passed to the part initializer.
- `index`: Slot index, unused.

### Player_ResetPlayerForRound

```c
void Player_ResetPlayerForRound(void *actor, s32 character, s32 force_active);
```

Resets a player record for a new round: marks it active, picks up its camera, clears event counters, weapons and round statistics.

Parameters:

- `actor`: Player record to reset.
- `character`: Character stored in the player state.
- `force_active`: Retained argument, actorState is set to 1 regardless.

### Player_InitActorHudState

```c
void Player_InitActorHudState(SharedPlayer *actor);
```

Prepares a player's per run HUD state: resets the HUD effect, sets up the on screen movers, zeroes the counters and copies the camera orientation.

Parameters:

- `actor`: Shared player whose HUD, movers and links are initialized.

### isOnline

```c
static inline int isOnline(void);
```

Reports whether the session runs in local mode.

Returns: The local flag of the frontend screen status.

### releaseState

```c
static inline void releaseState(LevelActor *carried, s32 *state);
```

Stops the looping sound of a carried actor and sets bit 0x20 of its state.

Parameters:

- `carried`: Actor whose looping sound is stopped.
- `state`: Behavior flags of the actor, ignored when null.

### Player_ResetRespawnedPlayer

```c
void Player_ResetRespawnedPlayer(struct RespawnPlayer *player);
```

Resets a player for a new life: restores health, clears timers, effects and the carried object.

Parameters:

- `player`: Respawn player view to reset.

### Player_PlacePlayerForRound

```c
void Player_PlacePlayerForRound(SharedPlayer *player);
```

Starts a player's round by choosing its laps and run type, resetting it and placing it at its spawn point.

Parameters:

- `player`: Shared player to place.

### Player_UpdateRunEndPlayer

```c
void Player_UpdateRunEndPlayer(struct Player *player);
```

Ends a human player's run, counting down the remaining tries, then respawns the player or settles the run through its state.

Parameters:

- `player`: Player whose countdown and respawn state are updated.

### Player_InitializePlayerPool

```c
void Player_InitializePlayerPool(CPlayerPool *pool, s32 count, s32 force_active);
```

Initializes the player pool lists, allocates the players and sets up every player slot from the game settings.

Parameters:

- `pool`: Player pool whose lists and players are initialized.
- `count`: Number of players to allocate, zero only frees the pool.
- `force_active`: Force the active state for the single player case.

### Player_ResetMenuPool

```c
void Player_ResetMenuPool(struct MenuPlayerPoolRecord *record);
```

Clears a menu player pool record and re-initializes its free and active lists.

Parameters:

- `record`: Menu player pool record to reset.

### Player_RefreshActivePlayerSceneState

```c
void Player_RefreshActivePlayerSceneState(CPlayerPool *pool);
```

Refreshes the HUD, floor polygon and camera of every active player and clears the definition flag bit 4.

Parameters:

- `pool`: Player pool whose active list is walked.

### Player_InitializePlayerFromRecord

```c
void Player_InitializePlayerFromRecord(char *player, s32 slot, PlayerSettingsRecordView *record);
```

Initializes a player from its settings record: controller input, slot, profile, projectile base and cleared state.

Parameters:

- `player`: Player record to initialize.
- `slot`: Controller slot used for a human player.
- `record`: Settings record that supplies the bot flag, slot and team.

### Player_ActivatePlayerAtSpawn

```c
void Player_ActivatePlayerAtSpawn(struct PlayerSpawnActivationActor *actor, s32 character);
```

Marks the player part active, resets the player for a round and places it at the session spawn selector.

Parameters:

- `actor`: Player spawn activation view.
- `character`: Character used for the round reset.

### Player_ReleaseObjectHandles

```c
void Player_ReleaseObjectHandles(struct ItemsHandleOwner *object);
```

Stops the two sound voice handles of an object and clears them.

Parameters:

- `object`: Handle owner whose first and second handles are released.

### Player_StartPlayerAnimation

```c
void Player_StartPlayerAnimation(Player *animatedPlayer, s32 animationState);
```

Starts a player animation state: resets health and weapons and switches the instance model by mode.

Parameters:

- `animatedPlayer`: Player whose state and model are changed.
- `animationState`: State stored in the player.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [Include/Ai/Devices/Movingai/movingai](../../Include/Ai/Devices/Movingai/movingai.md), [farthest](../../Include/Ai/Nav/farthest.md), [game_session](../../Include/Common/game_session.md), [gameplay_transition](../../Include/Common/gameplay_transition.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [stagepreset](../../Include/Common/stagepreset.md), [game_and_player_options](../../Include/Menu/Items/game_and_player_options.md), [Include/Menu/menu](../../Include/Menu/menu.md), [pak_load](../../Include/Menu/pak_load.md), [Include/Ovlgame/player_layouts](../../Include/Ovlgame/player_layouts.md), [cteamselect](../Ai/cteamselect.md), [contpad](../Engine/contpad.md), [initial](../Multi/initial.md)
- Used By: none
- Related Blobs: none
