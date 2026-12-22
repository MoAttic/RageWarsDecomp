<!-- cakeunbake:generated, do not edit by hand -->

[Prev](character_unlocks.md) | [Up](../../Home.md) | [Next](course.md)

# choice

Source: `Source/Menu/choice.c`

## Data

### enum PakScreenPhase

```c
enum PakScreenPhase
```

No docblock yet.

### enum PakActionRow

```c
enum PakActionRow
```

No docblock yet.

## Functions

### Menu_CreatePakActionMenu

```c
s32 Menu_CreatePakActionMenu(s32 root);
```

No docblock yet.

### Menu_DestroyPakActionMenu

```c
s32 Menu_DestroyPakActionMenu(void);
```

No docblock yet.

### Menu_UpdatePakActionMenu

```c
s32 Menu_UpdatePakActionMenu(void);
```

No docblock yet.

### Menu_ChoosePakActionOption

```c
s32 Menu_ChoosePakActionOption(void);
```

No docblock yet.

### Menu_CancelPakActionMenu

```c
s32 Menu_CancelPakActionMenu(void);
```

No docblock yet.

### Menu_DispatchPakActionEvent

```c
s32 Menu_DispatchPakActionEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

No docblock yet.

### Menu_GetFadeMeterDone

```c
s32 Menu_GetFadeMeterDone(struct Meter *record);
```

No docblock yet.

### Menu_SetFadeMeterDirection

```c
void Menu_SetFadeMeterDirection(struct Meter *timer, s32 mode);
```

No docblock yet.

### Menu_AdvanceFadeMeter

```c
s32 Menu_AdvanceFadeMeter(struct Meter *meter, s32 step);
```

No docblock yet.

### Menu_InitializeFadeMeter

```c
void Menu_InitializeFadeMeter(struct FadeMeterRecord *record, s32 value);
```

No docblock yet.

---

## Related

- Uses: [archivedata](../../Include/Frontend/archivedata.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md)
- Used By: none
- Related Blobs: none
