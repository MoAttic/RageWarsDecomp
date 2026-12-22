<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_frameanim.md) | [Up](../../../../Home.md) | [Next](smp_overlay.md)

# smp_list

Source: `Source/Ui/Tsmos/Smp/smp_list.c`

## Data

None.

## Functions

### SmpList_ResetEntryCommands

```c
s32 SmpList_ResetEntryCommands(struct CommandListMenu *commandListMenu);
```

No docblock yet.

### SmpList_HandleIncrementInput

```c
s32 SmpList_HandleIncrementInput(struct SliderStepRecord *menu, void *second, void *third, s32 active, s32 fifth);
```

No docblock yet.

### SmpList_HandleDecrementInput

```c
s32 SmpList_HandleDecrementInput(struct SliderStepRecord *menu, void *second, void *third, s32 active, s32 fifth);
```

No docblock yet.

### SmpList_HandleStopEvent

```c
s32 SmpList_HandleStopEvent(struct SliderStepRecord *object, void *eventKind, u32 event, s32 value);
```

No docblock yet.

### SmpList_UpdateSliderMotion

```c
s32 SmpList_UpdateSliderMotion(struct SliderStepRecord *menu);
```

No docblock yet.

### SmpList_DestroyController

```c
s32 SmpList_DestroyController(void *allocation);
```

No docblock yet.

### SmpList_RegisterListClass

```c
void SmpList_RegisterListClass(void);
```

No docblock yet.

---

## Related

- Uses: [menu_screen_elements](../../../../Include/Common/menu_screen_elements.md), [statepair](../../../../Include/Common/statepair.md), [teammenu](../../../../Include/Menu/teammenu.md), [rangenode](../../../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
