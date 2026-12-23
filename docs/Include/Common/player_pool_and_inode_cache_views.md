<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_message_menu.md) | [Up](../../Home.md) | [Next](player_record_and_fragtag_views.md)

# player_pool_and_inode_cache_views

Source: `Include/Common/player_pool_and_inode_cache_views.h`

## Data

### struct __OSInodeCache

```c
struct __OSInodeCache
```

No docblock yet.

Behavior:

- Caches one Controller Pak inode page together with its bank number and a 256 byte block map.

### struct CPlayerPool_t

```c
struct CPlayerPool_t
```

No docblock yet.

Behavior:

- Holds the player pool with its player array, a free list, an active list and the save location and team triangle state. Player_ResetMenuPool_GameSession clears the first 0x44 bytes and initializes both lists.

### struct __OSPackId

```c
struct __OSPackId
```

No docblock yet.

Behavior:

- Stores the Controller Pak identification block with its serial numbers, device id, bank count, version and checksum pair.

### struct PlayerSettingsRecordView

```c
struct PlayerSettingsRecordView
```

No docblock yet.

Behavior:

- Overlays a player settings record to expose its slot, team and computer controlled flag.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [ovlgame_initializeplayerpool](../Ovlgame/ovlgame_initializeplayerpool.md), [types](../types.md)
- Used By: [game_session](game_session.md)
- Related Blobs: none
