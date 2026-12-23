<!-- cakeunbake:generated, do not edit by hand -->

[Prev](options_types.md) | [Up](../../Home.md) | [Next](pak_directory_views.md)

# pak_action_prompt

Source: `Include/Menu/pak_action_prompt.h`

## Data

### struct PakActionPromptItemView

```c
struct PakActionPromptItemView
```

Partial view of a pak action prompt item with its x and y position at offset 0x1C and its label text.

Behavior:

- Lets the prompt place and label an item.

### struct MenuPromptKindView

```c
struct MenuPromptKindView
```

Partial view of a prompt menu whose target pointer sits at offset 0xC.

Behavior:

- Lets the prompt reach the target that carries the prompt kind flags.

## Functions

None.

---

## Related

- Uses: [pak_records](pak_records.md)
- Used By: [Source/Menu/Items/player](../../Source/Menu/Items/player.md), [status](../../Source/Menu/Pak/status.md)
- Related Blobs: none
