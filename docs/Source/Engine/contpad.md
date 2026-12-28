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

Builds the player's analog axes and button masks from its controller.

Behavior:

- Copies the controller button masks, remapped through g_controllerButtonRemap when controlType is 0 or 1 and controlSide is 1. For control mode 0 or 1 it sets turn, pitch, strafe and forward from the stick (1/80 per unit) and buttons; pitch steps scale with profile sensitivity, g_frameElapsedTime and chargeBlend damping, and mode 1 may recentre pitch through Graphu64_DecayToZero while moving. It then writes cubed turn and strafe and copies of pitch and forward.

Parameters:

- `input`: Controller input record to update; its controller pointer MUST be set, and pitch carries over between calls.
- `player`: Player that supplies the profile, lock state and charge state.

Note: The ROM keeps two pieces of dead source: a first per-mode table choice that the reset to NULL overrides, and a pitch-mode test whose two arms are the same. gcc deletes the dead stores and the merged branches, but their tests still load controlType once more and keep the profile live in a saved register across Graphu64_DecayToZero.

### ContPad_InitControllerInput

```c
void ContPad_InitControllerInput(struct ControllerInput *input, s32 attributes);
```

Resets a controller input record and attaches its controller.

Behavior:

- Clears the record through ContPad_ClearControllerInput, then stores attributes as its controller pointer.

Parameters:

- `input`: Controller input record.
- `attributes`: Address of the controller record the input will read.

### ContPad_ClearControllerInput

```c
void ContPad_ClearControllerInput(ControllerInput *object);
```

Clears the analog and button fields of a controller input record.

Behavior:

- Zeroes the four axes, the four shaped axes, the held and pressed button masks, both history words and the button state. The controller pointer stays as it was.

Parameters:

- `object`: Controller input record to clear.

### ContPad_SwapButtonPairs

```c
s32 ContPad_SwapButtonPairs(s32 buttons);
```

Swaps two pairs of button bits in a button mask.

Behavior:

- Exchanges bit 0x10000 with bit 0x8 and bit 0x80000 with bit 0x4. All other bits pass through; touches no state.

Parameters:

- `buttons`: Button mask to remap.

Returns: The remapped button mask.

---

## Related

- Uses: [animation_pool](../../Include/Common/animation_pool.md), [types](../../Include/types.md)
- Used By: [Source/Ai/Nav/player](../Ai/Nav/player.md), [Source/Ai/player](../Ai/player.md), [player_updateplayercamera](../Ai/player_updateplayercamera.md), [playerai](../Ai/playerai.md), [Source/Ovlgame/player](../Ovlgame/player.md)
- Related Blobs: none
