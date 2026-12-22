<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_fade.md) | [Up](../../../../Home.md) | [Next](smp_frameanim.md)

# smp_flicker

Source: `Source/Ui/Tsmos/Smp/smp_flicker.c`

## Data

None.

## Functions

### SmpFlicker_UpdateFlicker

```c
s32 SmpFlicker_UpdateFlicker(FlickerUpdateState *flicker);
```

No docblock yet.

### SmpFlicker_InitFlicker

```c
void SmpFlicker_InitFlicker(FlickerUpdateState *flicker, s32 sampleCount);
```

No docblock yet.

### SmpFlicker_RegisterFlickerClass

```c
void SmpFlicker_RegisterFlickerClass(void);
```

No docblock yet.

### SmpFlicker_CreateFlickerWidget

```c
MenuResourceWidget *SmpFlicker_CreateFlickerWidget(s32 widgetResourceId, s32 ownerValue);
```

No docblock yet.

### SmpFlicker_EnableFlicker

```c
void SmpFlicker_EnableFlicker(struct StateBlock *object);
```

No docblock yet.

### SmpFlicker_RestoreFlickerValue

```c
void SmpFlicker_RestoreFlickerValue(struct FlickerRestoreView *source);
```

No docblock yet.

### SmpFlicker_IsFlickerIdle

```c
s32 SmpFlicker_IsFlickerIdle(struct FlickerActivityView *object);
```

No docblock yet.

### SmpFlicker_StartFlicker

```c
void SmpFlicker_StartFlicker(struct FlickerStartView *object, s32 count);
```

No docblock yet.

### SmpFlicker_DispatchEvent

```c
s32 SmpFlicker_DispatchEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

No docblock yet.

### SmpFlicker_IgnoreEvent

```c
void SmpFlicker_IgnoreEvent(s32 widget, struct Triple eventData);
```

No docblock yet.

### SmpFlicker_DestroyController

```c
s32 SmpFlicker_DestroyController(void *allocation);
```

No docblock yet.

---

## Related

- Uses: [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
