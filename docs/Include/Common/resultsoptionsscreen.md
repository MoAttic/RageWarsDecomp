<!-- cakeunbake:generated, do not edit by hand -->

[Prev](results_text.md) | [Up](../../Home.md) | [Next](rg.md)

# resultsoptionsscreen

Source: `Include/Common/resultsoptionsscreen.h`

## Data

### struct ResultsOptionsScreen

```c
struct ResultsOptionsScreen
```

No docblock yet.

Behavior:

- State of the results options screen that holds its two sliding panels, focus item, heading and time text and banner blink timers.

### struct ProfileWeaponOwnedView

```c
struct ProfileWeaponOwnedView
```

No docblock yet.

Behavior:

- Partial view of a profile that exposes the owned weapon flags byte at offset 0x11C.

### struct PlayerSettingsOptionRow

```c
struct PlayerSettingsOptionRow
```

No docblock yet.

Behavior:

- Row of the player settings options that stores a portrait image id and per-slot scale, distance, position and light values.

### struct ResultsPreviewProfile

```c
struct ResultsPreviewProfile
```

No docblock yet.

Behavior:

- Partial profile view for the results preview that exposes the single, versus, three and four player flag arrays of five bytes each.

### struct Pair

```c
struct Pair
```

No docblock yet.

Behavior:

- Record of two 32-bit values followed by a third word that can be read as one id or as a high and low halfword pair.

### struct EntryFrontendRefreshTrialCharacterPreview

```c
struct EntryFrontendRefreshTrialCharacterPreview
```

No docblock yet.

Behavior:

- Per-trial status entry of the frontend whose kind byte decides which character preview the refresh shows.

### struct GameSettingsModeStatusView

```c
struct GameSettingsModeStatusView
```

No docblock yet.

Behavior:

- Partial game settings view that exposes the mode byte and an array of eight trial status entries.

### struct ResultsOptionEntry

```c
struct ResultsOptionEntry
```

No docblock yet.

Behavior:

- One 28-byte unlock node of the trial catalogue that stores an id and two linked values.

### struct TableFrontendMarkLinkedTrialsAvailable

```c
struct TableFrontendMarkLinkedTrialsAvailable
```

No docblock yet.

Behavior:

- Link table row that lists the first trial and up to three follow-up trials that become available together.

### struct RecordFrontendFillTrialPresetWeaponRows

```c
struct RecordFrontendFillTrialPresetWeaponRows
```

No docblock yet.

Behavior:

- Trial preset record whose eight halfword items supply the weapon rows that the frontend fills in.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [archivedata](../Frontend/archivedata.md)
- Related Blobs: none
