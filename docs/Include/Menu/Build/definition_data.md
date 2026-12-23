<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../widget_records.md) | [Up](../../../Home.md) | [Next](earlier_menu.md)

# definition_data

Source: `Include/Menu/Build/definition_data.h`

## Data

### struct MenuBuildItemData

```c
struct MenuBuildItemData
```

ROM menu records consumed by Menu_InitializeMenu through the cartridge window. Keep halfwords and color bytes at their load widths; callback words retain the relocations of their paged entry points. Both records are 0x24 bytes.

Behavior:

- Holds one row of a menu definition's item table as stored in ROM, with its type, flags, position, colour, resource and callback words.

### struct MenuBuildDefinitionData

```c
struct MenuBuildDefinitionData
```

A menu definition as stored in ROM, with its item table, count, callbacks, position and kind.

Behavior:

- Describes a whole menu to the menu builder, which turns it into a live menu.

### struct MenuCheatCodeData

```c
struct MenuCheatCodeData
```

Twelve paged cheat records: Encoded_ApplyCheatCode reads code, flags and sound; the result widget reads the label at the second word of each record.

Behavior:

- Lists one cheat code with its label, flags and the sound played when it is entered.

## Functions

None.

---

## Related

- Uses: [pak_prompt_lines](../pak_prompt_lines.md)
- Used By: none
- Related Blobs: none
