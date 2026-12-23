<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_settings_text.md) | [Up](../../Home.md) | [Next](scene_resource_preview_and_collision_views.md)

# playersettings

Source: `Include/Menu/playersettings.h`

## Data

### struct PlayerSettings

```c
struct PlayerSettings
```

Partial view of a 150 byte player slot with its active flag at offset 0x78 and selected flag at 0x80.

Behavior:

- Tells the settings screens whether a slot is in use and selected.

### struct StatusView

```c
struct StatusView
```

Partial view of a player status whose active flag sits at offset 0x150.

Behavior:

- Tells the menu whether a status entry is active.

### struct MenuCMenuProfileUpdatePlayerAnimationChoice

```c
struct MenuCMenuProfileUpdatePlayerAnimationChoice
```

Partial view of the profile menu with its player pointer at offset 0x1C and an input value after it.

Behavior:

- Gives the animation choice update the player it changes and the input that picked the choice.

### struct PlayerProfileMenuContext

```c
struct PlayerProfileMenuContext
```

Partial view of a profile menu with its owning player at offset 0x1C and its widget slot after it.

Behavior:

- Gives profile menu handlers the player and the widget they act on.

### struct GameSpeedMenuValue

```c
struct GameSpeedMenuValue
```

Partial view of the game speed menu whose controller index sits at offset 0x20.

Behavior:

- Tells the game speed menu which controller is changing the value.

### struct Obj1C

```c
struct Obj1C
```

Partial view of a player with its dialog parameter, character kind view, dialog parent, dialog controller and alternate dialog flag.

Behavior:

- Gives the player dialog menus the fields they read to open a dialog for a player.

### struct PlayerDialogMenuContext

```c
struct PlayerDialogMenuContext
```

Partial view of a dialog menu whose selection player pointer sits at offset 0x1C.

Behavior:

- Gives dialog handlers the player whose selection they act on.

### struct ProfileOptions

```c
struct ProfileOptions
```

Partial view of a profile options block whose mode byte sits at offset 0x7B.

Behavior:

- Tells the profile menu which mode a profile is set to.

### struct ProfileModeSelectionPlayer

```c
struct ProfileModeSelectionPlayer
```

Partial view of a player whose profile options pointer sits at offset 0x5D8.

Behavior:

- Lets the profile mode menu reach the options of the selecting player.

### struct ProfileModeMenuContext

```c
struct ProfileModeMenuContext
```

Partial view of the profile mode menu whose selection player pointer sits at offset 0x1C.

Behavior:

- Gives the profile mode handlers the player whose mode is being chosen.

### struct StatusStep

```c
struct StatusStep
```

One 150 byte player slot status record.

Behavior:

- Reserves the space of one slot status so the menu can step through a table of them.

### struct FlaggedRosterView

```c
struct FlaggedRosterView
```

Partial view of a roster entry whose flag byte sits at offset 0x148.

Behavior:

- Lets the roster menu test the flag of an entry.

## Functions

None.

---

## Related

- Uses: [sharedplayer](../Common/sharedplayer.md), [types](../types.md)
- Used By: [runtime_declarations](../Common/runtime_declarations.md), [Include/Menu/Misc/cmenuprofile_opentimedplayerdialog](Misc/cmenuprofile_opentimedplayerdialog.md)
- Related Blobs: none
