<!-- cakeunbake:generated, do not edit by hand -->

[Prev](bit_reader.md) | [Up](../../Home.md) | [Next](control.md)

# contpad

Source: `Include/Engine/contpad.h`, `Source/Engine/contpad.c`

## Data

### struct ButtonRemap

```c
struct ButtonRemap
```

No docblock yet.

### struct ControllerInput

```c
struct ControllerInput
```

No docblock yet.

## Functions

### ContPad_BuildControllerState

```c
void ContPad_BuildControllerState(ControllerInput *input, Player *player);
```

No docblock yet.

### ContPad_InitControllerInput

```c
void ContPad_InitControllerInput(struct AnimationResourceHandleView *input, s32 attributes);
```

No docblock yet.

### ContPad_ClearControllerInput

```c
void ContPad_ClearControllerInput(Shared_Input *object);
```

Clear the object's fields, preserving the field.

### ContPad_SwapButtonPairs

```c
s32 ContPad_SwapButtonPairs(s32 buttons);
```

No docblock yet.

---

## Related

- Uses: [animation_pool](../../Include/Common/animation_pool.md), [types](../../Include/types.md)
- Used By: [Source/Ai/Nav/player](../Ai/Nav/player.md), [Source/Ai/player](../Ai/player.md)
- Related Blobs: none
