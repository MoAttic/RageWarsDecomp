<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frame_sequence.md) | [Up](../../Home.md) | [Next](image_and_display_command_views.md)

# handle_unlocked_level_selection_body

Source: `Include/Menu/handle_unlocked_level_selection_body.h`

## Data

None.

## Functions

### findUnlocked

```c
static inline s32 findUnlocked(s32 level, s32 step);
```

Steps through the 11 levels from a level by step with wraparound and returns the first one unlocked in the game settings.

Parameters:

- `level`: Level index to start from.
- `step`: Direction, 1 or -1.

Returns: The unlocked level index, or -1 when none is unlocked.

### Encoded_HandleUnlockedLevelSelection

```c
s32 Encoded_HandleUnlockedLevelSelection(s32 levelId, struct Shared_MenuInput *pad);
```

Handles the unlocked level selection screen: on the A button starts the selected level or the final stage and returns 1, on left or right moves the selection to the neighbouring unlocked level.

Behavior:

- Moves the level choice between unlocked levels on left and right and starts the chosen level when the player presses A.

Parameters:

- `levelId`: Level id of the screen, unused.
- `pad`: Menu input state that carries the buttons.

Returns: 1 when a session was started, else 0.

---

## Related

- Uses: [game_session](../Common/game_session.md), [runtime_declarations](../Common/runtime_declarations.md), [shared_menuselection](../Common/shared_menuselection.md), [confirming_controller](../Ovlgame/confirming_controller.md)
- Used By: [encoded](../../Source/Menu/encoded.md)
- Related Blobs: none
