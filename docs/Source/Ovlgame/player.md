<!-- cakeunbake:generated, do not edit by hand -->

[Prev](dynlight.md) | [Up](../../Home.md) | [Next](scene.md)

# player

Source: `Source/Ovlgame/player.c`

## Data

### struct RespawnPair

```c
struct RespawnPair
```

One timed action slot of a respawning player.

Behavior:

- Respawn MUST clear a slot in state 3 or 7 and set its state to -1.

## Functions

### Player_InitActorParts

```c
void Player_InitActorParts(Player *player, LevelPlacedActorRecord *rec, s32 mode, s32 index);
```

Initializes a player actor and its weapon part: sets the callbacks and flag bits, starts the weapon state and copies the placed scale into the actor.

Behavior:

- A player and its weapon part start with their callbacks and flags and the placed scale.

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

Behavior:

- A player starts a round active with a fresh camera, cleared weapons, counters and round statistics.

Parameters:

- `actor`: Player record to reset.
- `character`: Character stored in the player state.
- `force_active`: Retained argument, actorState is set to 1 regardless.

### Player_InitActorHudState

```c
void Player_InitActorHudState(Player *actor);
```

Prepares a player's per run HUD state: resets the HUD effect, sets up the on screen movers, zeroes the counters and copies the camera orientation.

Behavior:

- A player's hud, movers and counters start fresh, and a local player gets its model and profile weapon unlocks.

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

Behavior:

- A respawned player gets full health, cleared timers and effects and drops what it carried.

Parameters:

- `player`: Respawn player view to reset.

### Player_PlacePlayerForRound

```c
void Player_PlacePlayerForRound(Player *player);
```

Starts a player's round by choosing its laps and run type, resetting it and placing it at its spawn point.

Behavior:

- A player begins its round with its laps and run type, reset and placed at its spawn point.

Parameters:

- `player`: Shared player to place.

### Player_UpdateRunEndPlayer

```c
void Player_UpdateRunEndPlayer(struct Player *player);
```

Ends a human player's run, counting down the remaining tries, then respawns the player or settles the run through its state.

Behavior:

- A human player's run ends by counting down its tries, and then it respawns or the run is settled.

Parameters:

- `player`: Player whose countdown and respawn state are updated.

### Player_InitializePlayerPool

```c
void Player_InitializePlayerPool(CPlayerPool *pool, s32 count, s32 force_active);
```

Initializes the player pool lists, allocates the players and sets up every player slot from the game settings.

Behavior:

- The player pool is rebuilt with the requested number of players, each set up from the game settings and ready for the round.

Parameters:

- `pool`: Player pool whose lists and players are initialized.
- `count`: Number of players to allocate, zero only frees the pool.
- `force_active`: Force the active state for the single player case.

### Player_ResetMenuPool

```c
void Player_ResetMenuPool(struct MenuPlayerPoolRecord *record);
```

Clears a menu player pool record and re-initializes its free and active lists.

Behavior:

- The menu player pool is emptied and its lists and counters start fresh.

Parameters:

- `record`: Menu player pool record to reset.

### Player_RefreshActivePlayerSceneState

```c
void Player_RefreshActivePlayerSceneState(CPlayerPool *pool);
```

Refreshes the HUD, floor polygon and camera of every active player and clears the definition flag bit 4.

Behavior:

- Every active player gets a fresh hud, floor polygon and camera for the scene.

Parameters:

- `pool`: Player pool whose active list is walked.

### Player_InitializePlayerFromRecord

```c
void Player_InitializePlayerFromRecord(char *player, s32 slot, struct Shared_PlayerSettingsRecord *record);
```

Initializes a player from its settings record: controller input, slot, profile, projectile base and cleared state.

Behavior:

- A player is bound to its controller or bot profile and its settings record, with its state cleared.

Parameters:

- `player`: Player record to initialize.
- `slot`: Controller slot used for a human player.
- `record`: Settings record that supplies the bot flag, slot and team.

### Player_ActivatePlayerAtSpawn

```c
void Player_ActivatePlayerAtSpawn(struct PlayerSpawnActivationActor *actor, s32 character);
```

Activates a player at the session spawn selector.

Behavior:

- MUST mark the player profile, reset the player for the round, request actor state 2 and place the player at the spawn point.

Parameters:

- `actor`: player to activate; its profile MUST NOT be null
- `character`: character used by the round reset

### Player_ReleaseObjectHandles

```c
void Player_ReleaseObjectHandles(struct ItemsHandleOwner *object);
```

Stops the two sound voice handles of an object and clears them.

Behavior:

- The two sounds an object was playing are stopped and forgotten.

Parameters:

- `object`: Handle owner whose first and second handles are released.

### Player_StartPlayerAnimation

```c
void Player_StartPlayerAnimation(Player *animatedPlayer, s32 animationState);
```

Starts a player animation state: resets health and weapons and switches the instance model by mode.

Behavior:

- A player enters the animation state with full health and fresh weapons, wearing the model that fits the game mode.

Parameters:

- `animatedPlayer`: Player whose state and model are changed.
- `animationState`: State stored in the player.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [Include/Ai/Devices/Movingai/movingai](../../Include/Ai/Devices/Movingai/movingai.md), [farthest](../../Include/Ai/Nav/farthest.md), [game_session](../../Include/Common/game_session.md), [gameplay_transition](../../Include/Common/gameplay_transition.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [player_score_table](../../Include/Common/player_score_table.md), [stagepreset](../../Include/Common/stagepreset.md), [game_and_player_options](../../Include/Menu/Items/game_and_player_options.md), [pak_load](../../Include/Menu/pak_load.md), [Include/Ovlgame/player_layouts](../../Include/Ovlgame/player_layouts.md), [types](../../Include/types.md), [cteamselect](../Ai/cteamselect.md), [contpad](../Engine/contpad.md), [initial](../Multi/initial.md)
- Used By: none
- Related Blobs: none
