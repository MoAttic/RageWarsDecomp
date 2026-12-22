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

### struct RespawnPlayer

```c
struct RespawnPlayer
```

No docblock yet.

## Functions

### Player_InitActorParts

```c
void Player_InitActorParts(SharedPlayer *player, LevelPlacedActorRecord *rec, s32 mode, s32 index);
```

No docblock yet.

### Player_ResetPlayerForRound

```c
void Player_ResetPlayerForRound(void *actor, s32 character, s32 force_active);
```

No docblock yet.

### Player_InitActorHudState

```c
void Player_InitActorHudState(SharedPlayer *actor);
```

No docblock yet.

### isOnline

```c
static inline int isOnline(void);
```

No docblock yet.

### releaseState

```c
static inline void releaseState(LevelActor *carried, s32 *state);
```

No docblock yet.

### Player_ResetRespawnedPlayer

```c
void Player_ResetRespawnedPlayer(struct RespawnPlayer *player);
```

No docblock yet.

### Player_PlacePlayerForRound

```c
void Player_PlacePlayerForRound(SharedPlayer *player);
```

No docblock yet.

### Player_UpdateRunEndPlayer

```c
void Player_UpdateRunEndPlayer(struct Player *player);
```

No docblock yet.

### Player_InitializePlayerPool

```c
void Player_InitializePlayerPool(CPlayerPool *pool, s32 count, s32 force_active);
```

No docblock yet.

### Player_ResetMenuPool

```c
void Player_ResetMenuPool(struct MenuPlayerPoolRecord *record);
```

No docblock yet.

### Player_RefreshActivePlayerSceneState

```c
void Player_RefreshActivePlayerSceneState(CPlayerPool *pool);
```

No docblock yet.

### Player_InitializePlayerFromRecord

```c
void Player_InitializePlayerFromRecord(char *player, s32 slot, PlayerSettingsRecordView *record);
```

No docblock yet.

### Player_ActivatePlayerAtSpawn

```c
void Player_ActivatePlayerAtSpawn(struct PlayerSpawnActivationActor *actor, s32 character);
```

No docblock yet.

### Player_ReleaseObjectHandles

```c
void Player_ReleaseObjectHandles(struct ItemsHandleOwner *object);
```

No docblock yet.

### Player_StartPlayerAnimation

```c
void Player_StartPlayerAnimation(Player *animatedPlayer, s32 animationState);
```

No docblock yet.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [Include/Ai/Devices/Movingai/movingai](../../Include/Ai/Devices/Movingai/movingai.md), [farthest](../../Include/Ai/Nav/farthest.md), [game_session](../../Include/Common/game_session.md), [gameplay_transition](../../Include/Common/gameplay_transition.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [stagepreset](../../Include/Common/stagepreset.md), [game_and_player_options](../../Include/Menu/Items/game_and_player_options.md), [Include/Menu/menu](../../Include/Menu/menu.md), [pak_load](../../Include/Menu/pak_load.md), [cteamselect](../Ai/cteamselect.md), [initial](../Multi/initial.md)
- Used By: none
- Related Blobs: none
