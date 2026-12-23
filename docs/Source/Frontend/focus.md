<!-- cakeunbake:generated, do not edit by hand -->

[Prev](equip.md) | [Up](../../Home.md) | [Next](game.md)

# focus

Source: `Source/Frontend/focus.c`

## Data

None.

## Functions

### Focus_GetStatisticsScreen

```c
static __inline__ MenuFrontendRefreshUnlockedFocusLabel *Focus_GetStatisticsScreen(void);
```

Views the shared profile statistics screen block as a focus label screen.

Returns: the screen block pointer retyped for the focus label fields.

### Focus_GetStatisticsRecord

```c
static __inline__ void *Focus_GetStatisticsRecord(void);
```

Gives the record area inside the profile statistics screen block.

Returns: address of the screen's record member.

### Focus_UpdateFocusCaption

```c
void Focus_UpdateFocusCaption(void);
```

Sets the preview model caption for the focused node when the current player has unlocked its entry, otherwise clears it.

Behavior:

- Shows the caption of the focused entry when the current player has unlocked it. A locked entry shows no caption.

### Focus_RefreshProfileStatistics

```c
void Focus_RefreshProfileStatistics(void);
```

Fills the player record screen for the selected profile with its name, rank text, kill, win, death, achievement and count values and makes each item visible.

Behavior:

- Shows the selected profile's name, rank and match statistics on the player record screen.

### Focus_RefreshUnlockedFocusLabel

```c
void Focus_RefreshUnlockedFocusLabel(void);
```

Sets the focus label text to the focused entry's text when its unlock bit is set, otherwise to the default text; European builds pick the entry text by current language.

Behavior:

- Labels the focused entry with its own text once unlocked, and with the default text while it is locked.

### Focus_ShowUnlockedEntries

```c
void Focus_ShowUnlockedEntries(s32 style);
```

Shows the node of each of the 50 unlock entries the active slot has unlocked, giving it the requested alpha, and hides the rest.

Behavior:

- Makes visible only the entries the active slot has unlocked, drawn with the requested alpha. Every other entry is hidden.

Parameters:

- `style`: alpha value stored on each visible node.

### Focus_AdvanceActiveSlot

```c
void Focus_AdvanceActiveSlot(int *cursor);
```

Advances a slot cursor over four entries, wrapping to 0, until it reaches one whose flag byte is not negative, or sets it to -1 after six steps.

Behavior:

- Moves the slot cursor forward to the next usable slot, wrapping around. The cursor becomes -1 when no slot qualifies.

Parameters:

- `cursor`: slot cursor that is stepped in place.

### Focus_FreeMenuBlock

```c
s32 Focus_FreeMenuBlock(void);
```

Releases the profile statistics screen block and clears the pointer to it.

Behavior:

- Releases the profile statistics screen memory. The screen pointer is cleared so it cannot be used again.

Returns: always zero.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [defs](../Engine/defs.md)
- Used By: none
- Related Blobs: none
