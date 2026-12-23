<!-- cakeunbake:generated, do not edit by hand -->

[Prev](option_text_type.md) | [Up](../../Home.md) | [Next](options_types.md)

# optioneditstate

Source: `Include/Menu/optioneditstate.h`

## Data

### struct OptionsPakAdjustPackedButtonOption

```c
struct OptionsPakAdjustPackedButtonOption
```

Partial view of a packed button option with its flags and its value at offset 0x10.

Behavior:

- Lets the pak options adjust the value of a packed button choice.

### struct OptionEditState

```c
struct OptionEditState
```

Partial view of the model editor state with its text address, selected object, controller, model index and model owner.

Behavior:

- Gives the model editor the object it edits and the controller that edits it.

### struct ModelEditRecord

```c
struct ModelEditRecord
```

One 100-byte model record of the model editor's pack section; the menu edits a field of it by byte position.

Behavior:

- Holds the bytes of one model record that the model editor changes in place.

### struct OptionEditContext

```c
struct OptionEditContext
```

The model editor's pack section: the record size, the record count and the records.

Behavior:

- Gives the model editor the list of model records it can step through and edit.

## Functions

None.

---

## Related

- Uses: [sharedplayer](../Common/sharedplayer.md), [textlayermetrics](../Common/textlayermetrics.md), [types](../types.md)
- Used By: [volume](../../Source/Engine/volume.md)
- Related Blobs: none
