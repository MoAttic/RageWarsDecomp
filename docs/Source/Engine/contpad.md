<!-- cakeunbake:generated, do not edit by hand -->

[Prev](bit_reader.md) | [Up](../../Home.md) | [Next](control.md)

# contpad

Source: `Include/Engine/contpad.h`, `Source/Engine/contpad.c`

## Data

### struct ButtonRemap

```c
struct ButtonRemap
```

One entry of the controller button remap table.

Behavior:

- Holds a controller button mask and the input bit it sets. A zero source ends the table.

### struct ControllerInput

```c
struct ControllerInput
```

Per player input block filled from the player's controller each frame.

Behavior:

- Holds the raw turn, pitch, strafe and forward axes with their shaped values, the controller profile, the button masks, a two entry history and the button state.

## Functions

### ContPad_BuildControllerState

```c
void ContPad_BuildControllerState(ControllerInput *input, Player *player);
```

Builds the player's analog input from its controller.

Behavior:

- Remaps the buttons through g_controllerButtonRemap when the profile asks for it (control modes 0 and 1). It then turns stick and C buttons into turn, pitch, strafe and forward for the profile's control mode. Pitch steps scale with the profile sensitivity, the frame time g_frameElapsedTime and the player's damping, and mode 1 recentres the pitch through Graphu64_DecayToZero while moving. It finally writes the cubic-shaped turn and strafe and the pitch and forward copies.

Parameters:

- `input`: Controller input record to fill.
- `player`: Player that owns the controller and its profile.

Note: The ROM keeps two pieces of dead source: a first per-mode table choice that the reset to NULL overrides, and a pitch-mode test whose two arms are the same. gcc deletes the dead stores and the merged branches, but their tests still load controlMode once more and keep the profile live in a saved register across Graphu64_DecayToZero.

### ContPad_InitControllerInput

```c
void ContPad_InitControllerInput(struct AnimationResourceHandleView *input, s32 attributes);
```

Resets a controller input record and attaches its controller profile.

Behavior:

- Clears the record through ContPad_ClearControllerInput, then stores attributes as the controller pointer.

Parameters:

- `input`: Controller input record.
- `attributes`: Controller profile pointer to store.

### ContPad_ClearControllerInput

```c
void ContPad_ClearControllerInput(Shared_Input *object);
```

Clears the analog and button fields of a controller input record.

Behavior:

- Zeroes the stick words, the held and pressed button masks and the reserved words. The controller pointer stays as it was.

Parameters:

- `object`: Controller input record to clear.

### ContPad_SwapButtonPairs

```c
s32 ContPad_SwapButtonPairs(s32 buttons);
```

Swaps two pairs of button bits in a button mask.

Behavior:

- Moves bit 0x10000 to bit 8 and bit 8 to bit 0x10000, then bit 0x80000 to bit 4 and bit 4 to bit 0x80000. All other bits pass through.

Parameters:

- `buttons`: Button mask to remap.

Returns: The remapped button mask.

---

## Related

- Uses: [animation_pool](../../Include/Common/animation_pool.md), [types](../../Include/types.md)
- Used By: [Source/Ai/Nav/player](../Ai/Nav/player.md), [Source/Ai/player](../Ai/player.md), [playerai](../Ai/playerai.md), [Source/Ovlgame/player](../Ovlgame/player.md)
- Related Blobs: none
