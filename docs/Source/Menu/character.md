<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Frontend/Node/node_resource_and_collision_link_data.md) | [Up](../../Home.md) | [Next](character_unlocks.md)

# character

Source: `Source/Menu/character.c`

## Data

None.

## Functions

### CCharacterSelection_OpenCharacterSelectionScreen

```c
s32 CCharacterSelection_OpenCharacterSelectionScreen(s32 screen);
```

Opens the character selection screen.

Behavior:

- Creates the selection widgets for every active player, sets their previews and starts the screen transition in.

Parameters:

- `screen`: screen to build on.

Returns: zero.

### Character_CreateSelectionMenuUs

```c
s32 Character_CreateSelectionMenuUs(void *screen);
```

Builds the character selection menu for the North American build.

Behavior:

- Creates the selection widgets for every active player, sets their previews and starts the screen transition in.

Parameters:

- `screen`: screen to build on.

Returns: zero.

### Character_CreateSelectionMenuEuropean

```c
s32 Character_CreateSelectionMenuEuropean(void *screen);
```

Builds the character selection menu for the European build.

Behavior:

- Creates the selection widgets for every active player, sets their previews and starts the screen transition in.

Parameters:

- `screen`: screen to build on.

Returns: zero.

### Character_CreateSelectionMenuEuropeanX

```c
s32 Character_CreateSelectionMenuEuropeanX(void *screen);
```

Builds the character selection menu for the extended European build.

Behavior:

- Creates the selection widgets for every active player, sets their previews and starts the screen transition in.

Parameters:

- `screen`: screen to build on.

Returns: zero.

### Character_CreateSelectionMenuGerman

```c
s32 Character_CreateSelectionMenuGerman(void *screen);
```

Builds the character selection menu for the German build.

Behavior:

- Creates the selection widgets for every active player, sets their previews and starts the screen transition in.

Parameters:

- `screen`: screen to build on.

Returns: zero.

### Character_UpdateCharacterPreview

```c
s32 Character_UpdateCharacterPreview(s32 unusedFirst,s32 unusedSecond,s32 elapsedTicks);
```

Updates the character previews each frame.

Behavior:

- Fades the previews in and out, advances the highlight pulse and moves each model through its enter and exit animation.

Parameters:

- `unusedFirst`: argument, not used.
- `unusedSecond`: argument, not used.
- `elapsedTicks`: ticks since the last update.

Returns: zero.

---

## Related

- Uses: [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
