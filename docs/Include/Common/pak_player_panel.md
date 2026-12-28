<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_enter_player_options.md) | [Up](../../Home.md) | [Next](pak_profile_load.md)

# pak_player_panel

Source: `Include/Common/pak_player_panel.h`

## Data

### struct LinkedProfileOwnerRecord

```c
struct LinkedProfileOwnerRecord
```

A 400 byte saved profile read from the profile's time word on, so it ends with the next profile's name.

Behavior:

- Matches a profile to its owner by id and owner kind, and callers MUST step through records 400 bytes apart.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [name](name.md), [archivedata](../Frontend/archivedata.md)
- Related Blobs: none
