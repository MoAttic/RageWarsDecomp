<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_prompt_lines.md) | [Up](../../Home.md) | [Next](paktext_layouts.md)

# pak_records

Source: `Include/Menu/pak_records.h`

## Data

### struct EntryPakCreateMenuFromParameters

```c
struct EntryPakCreateMenuFromParameters
```

One 0x24 byte menu entry that leads with its type.

Behavior:

- Gives pak menu creation the type of each entry in a dialog.

### struct TargetPakSelectPromptKindEight

```c
struct TargetPakSelectPromptKindEight
```

Partial view of a prompt target whose flag word sits at offset 0x120.

Behavior:

- Tells the prompt selection which flags the target carries.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [pak_action_prompt](pak_action_prompt.md), [items](../../Source/Menu/items.md), [Source/Menu/pak](../../Source/Menu/pak.md)
- Related Blobs: none
