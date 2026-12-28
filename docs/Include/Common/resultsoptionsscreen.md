<!-- cakeunbake:generated, do not edit by hand -->

[Prev](results_text.md) | [Up](../../Home.md) | [Next](round_session.md)

# resultsoptionsscreen

Source: `Include/Common/resultsoptionsscreen.h`

## Data

### struct ResultsOptionsScreen

```c
struct ResultsOptionsScreen
```

The results options screen, with its preview panels, sliding side panels, cursor, text buffers and banner state.

Behavior:

- Holds everything the trial catalogue screen animates and edits between its creation and release.

### struct PlayerSettingsOptionRow

```c
struct PlayerSettingsOptionRow
```

The portrait record of one character, 0x70 bytes, with its preview placement for each of four players.

Behavior:

- Gives a preview its portrait image and each player its scale, distance, position and light values.

### struct Pair

```c
struct Pair
```

Two 32-bit values followed by a third word that reads as one id or as two halfwords.

Behavior:

- Carries a keyed value pair whose third word callers MAY read whole or by half.

### struct ResultsOptionEntry

```c
struct ResultsOptionEntry
```

One 28 byte node of the trial catalogue, with its widget id and stage selection.

Behavior:

- Maps a catalogue cursor position to its widget and to the stage it selects.

### struct TableFrontendMarkLinkedTrialsAvailable

```c
struct TableFrontendMarkLinkedTrialsAvailable
```

The head of a stage preset copy, seen as the record flag and the trials that finishing this one unlocks.

Behavior:

- Tells which trials become available when a trial is finished.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [archivedata](../Frontend/archivedata.md)
- Related Blobs: none
