<!-- cakeunbake:generated, do not edit by hand -->

[Prev](equip.md) | [Up](../../Home.md) | [Next](game.md)

# focus

Source: `Source/Frontend/focus.c`

## Data

None.

## Functions

### Focus_GetStatisticsScreen

```c
static __inline__ ProfileStatisticsScreen *Focus_GetStatisticsScreen(void);
```

Views the profile statistics screen block with its statistics fields.

Behavior:

- Returns the global screen pointer retyped; no side effects. Callers MAY use the result only while the screen is allocated.

Returns: the block, or null when the screen is not allocated.

### Focus_GetStatisticsRecord

```c
static __inline__ void *Focus_GetStatisticsRecord(void);
```

Gives the preview model record of the profile statistics screen.

Behavior:

- Computes the address of the block's `record` member; no side effects.

Returns: the record address. The screen MUST be allocated.

### Focus_UpdateFocusCaption

```c
void Focus_UpdateFocusCaption(void);
```

Shows the preview model of the focused achievement entry when the profile has unlocked it.

Behavior:

- Clears the preview model when nothing is focused or the entry is locked. For an unlocked entry sets its model and render value and, if the resource cache is idle, sets it active. A focus outside the 50 entries changes nothing.

Note: Entries 0-35 use model 3700 with the entry index as render value; entries 36-49 use models 3701-3714 with 0.

### Focus_RefreshProfileStatistics

```c
void Focus_RefreshProfileStatistics(void);
```

Fills the statistics screen with the selected profile's record.

Behavior:

- Makes visible and sets the text of the name, rank title, kills, wins, deaths, earned achievement count and profile `count` widgets, formatting numbers into the screen block's buffers.

Note: Widget resource ids differ on DE and EU-X.

### Focus_RefreshUnlockedFocusLabel

```c
void Focus_RefreshUnlockedFocusLabel(void);
```

Labels the focused achievement entry, hiding the text of locked ones.

Behavior:

- Sets the label to the entry's text when its unlock bit is set, otherwise to the default text; with nothing focused, sets the default text. A focus outside the 50 entries changes nothing.

Note: EU and EU-X use the text of the current language.

### Focus_ShowUnlockedEntries

```c
void Focus_ShowUnlockedEntries(s32 style);
```

Pointer hazard: The active slot MUST NOT be -1, and every entry's widget MUST exist under the screen root.

Shows only the achievement entries the active slot has unlocked.

Behavior:

- For all 50 entries, makes an unlocked entry's widget visible with the given alpha and hides a locked one.

Parameters:

- `style`: alpha, 0 to 255, for the visible widgets.

### Focus_AdvanceActiveSlot

```c
void Focus_AdvanceActiveSlot(int *cursor);
```

Advances a profile slot cursor to the next slot that holds a profile.

Behavior:

- Increments the cursor, wrapping 4 to 0, until its profile slot index is not negative.

Parameters:

- `cursor`: slot, -1 to 3, updated in place; MUST NOT be null.

Note: The cursor becomes -1 on the sixth step when none of the five before it found a profile.

### Focus_FreeMenuBlock

```c
s32 Focus_FreeMenuBlock(void);
```

Releases the profile statistics screen.

Behavior:

- Frees the screen block and nulls the global pointer to it.

Returns: always 0.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
