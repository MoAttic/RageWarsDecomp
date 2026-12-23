<!-- cakeunbake:generated, do not edit by hand -->

[Prev](packedmeshmaterial.md) | [Up](../../Home.md) | [Next](pak_menu.md)

# pak_enter_player_options

Source: `Include/Common/pak_enter_player_options.h`

## Data

### struct ActorPakEnterPlayerOptions

```c
struct ActorPakEnterPlayerOptions
```

No docblock yet.

Behavior:

- Views an actor entering the player options screen and exposes the two option masks at offsets 0x80 and 0xA8.

### struct LocalizedInputState

```c
struct LocalizedInputState
```

No docblock yet.

Behavior:

- Views the input state block and exposes the language byte at offset 0x1809.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [types](../types.md)
- Used By: [pak_menu_entries](../Menu/Pak/pak_menu_entries.md), [setup_setupnamespinner](../Multi/setup_setupnamespinner.md), [volume](../../Source/Engine/volume.md)
- Related Blobs: none
