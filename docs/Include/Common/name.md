<!-- cakeunbake:generated, do not edit by hand -->

[Prev](multiplayeroptions.md) | [Up](../../Home.md) | [Next](navigation_actor_search_views.md)

# name

Source: `Include/Common/name.h`

## Data

### struct Name

```c
struct Name
```

No docblock yet.

Behavior:

- Holds one saved name entry with two flag bytes, a 20 byte code string and the display text.

### struct PakDisplayName

```c
struct PakDisplayName
```

No docblock yet.

Behavior:

- Holds a pak profile name as a 60 byte text string followed by its short code bytes.

### struct PakNoteText

```c
struct PakNoteText
```

No docblock yet.

Behavior:

- Holds one pak note line of the note list: its label, the note name and its size text.

### struct PakProfilePanelState

```c
struct PakProfilePanelState
```

No docblock yet.

Behavior:

- Holds the per player pak profile panel: menu state, four profile records, note and name lists, and name entry cursor.

### struct PakMenuLink

```c
struct PakMenuLink
```

No docblock yet.

Behavior:

- Holds one pak transfer link: a player's record slot picked as a copy source and its state.

### struct PakSavePacket

```c
struct PakSavePacket
```

No docblock yet.

Behavior:

- Holds the 0x648 byte save packet: four profile records, the chosen profile and a checksum over the records.

### struct PakMenuController

```c
struct PakMenuController
```

No docblock yet.

Behavior:

- Holds the pak and name-entry menu block in Scene memory that g_pakProfileScreenState points to.

### struct Char

```c
struct Char
```

No docblock yet.

Behavior:

- Holds a single text character followed by one padding byte.

### struct RecordPAKInterfaceReassignLocalProfiles

```c
struct RecordPAKInterfaceReassignLocalProfiles
```

No docblock yet.

Behavior:

- Views a 400 byte profile record and exposes its owner byte, which the pak interface rewrites when local profiles are reassigned.

### struct Shared_Item

```c
struct Shared_Item
```

No docblock yet.

Behavior:

- Represents one linked list menu item with a label widget, flags and a pointer to the next item.

### struct MatchSetupGlobals

```c
struct MatchSetupGlobals
```

No docblock yet.

Behavior:

- Holds the match setup globals, exposing an array of eight list screen records that track per slot status.

### struct PakPanelSelectionView

```c
struct PakPanelSelectionView
```

No docblock yet.

Behavior:

- Views a pak panel and exposes its selection state, entry count, phase and timer.

### struct ItemFrontendRelabelSlotRows

```c
struct ItemFrontendRelabelSlotRows
```

No docblock yet.

Behavior:

- Views one frontend item slot row and exposes the label widget that is relabeled.

### struct Blk

```c
struct Blk
```

No docblock yet.

Behavior:

- Views the pak note screen block and exposes its panel state, selected note, note scroll offset and name entry phase and timer.

## Functions

None.

---

## Related

- Uses: [weapon_unlock_records](../Achieve/weapon_unlock_records.md), [pak_player_panel](pak_player_panel.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [archivedata](../Frontend/archivedata.md)
- Related Blobs: none
