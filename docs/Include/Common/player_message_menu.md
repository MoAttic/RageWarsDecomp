<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_join_requests.md) | [Up](../../Home.md) | [Next](player_pool_and_inode_cache_views.md)

# player_message_menu

Source: `Include/Common/player_message_menu.h`

## Data

### struct Messages

```c
struct Messages
```

No docblock yet.

Behavior:

- Overlays a message block to expose the text buffer that begins at offset 0x554.

### struct PlayerMessageMenuView

```c
struct PlayerMessageMenuView
```

No docblock yet.

Behavior:

- Overlays a player record to expose its message block pointer at offset 0x5DC and its menu value.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [pak_profile_prompt_views](../Menu/pak_profile_prompt_views.md), [types](../types.md)
- Used By: [pak_save_text](pak_save_text.md), [runtime_declarations](runtime_declarations.md), [pak_load](../Menu/pak_load.md)
- Related Blobs: none
