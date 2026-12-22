<!-- cakeunbake:generated, do not edit by hand -->

[Prev](nodepair.md) | [Up](../../Home.md) | [Next](pakprofile.md)

# pak

Source: `Source/Frontend/pak.c`

## Data

None.

## Functions

### Pak_GetMenuChannel

```c
static inline s32 Pak_GetMenuChannel(struct Shared_PakMenu *record);
```

No docblock yet.

### Pak_OpenPakChannel

```c
s32 Pak_OpenPakChannel(s32 entry, Shared_PakMenu *menu);
```

No docblock yet.

### Pak_OpenPakStatusPrompt

```c
s32 Pak_OpenPakStatusPrompt(void *menuContext, Shared_PakMenu *menu);
```

No docblock yet.

### Pak_CancelPakAction

```c
s32 Pak_CancelPakAction(s32 entry, PakCancelActionView *action);
```

No docblock yet.

### Pak_SelectPakLoadHeading

```c
s32 Pak_SelectPakLoadHeading(struct PakActionLabelView *field);
```

No docblock yet.

### Pak_CheckPakActionChange

```c
s32 Pak_CheckPakActionChange(struct Shared_PakMenu *record);
```

No docblock yet.

### Pak_SelectPakOperationZero

```c
void Pak_SelectPakOperationZero(void);
```

No docblock yet.

### Pak_SelectPakOperationOne

```c
void Pak_SelectPakOperationOne(void);
```

No docblock yet.

### Pak_SelectPakOperationTwo

```c
void Pak_SelectPakOperationTwo(void);
```

No docblock yet.

### Pak_SelectPakOperationThree

```c
void Pak_SelectPakOperationThree(void);
```

No docblock yet.

### Pak_SelectPakOperationFour

```c
void Pak_SelectPakOperationFour(void);
```

No docblock yet.

### Pak_SelectPakOperationTextOne

```c
s32 Pak_SelectPakOperationTextOne(struct PakActionLabelView *field);
```

No docblock yet.

### Frontend_SelectPakOperationTextTwo

```c
s32 Frontend_SelectPakOperationTextTwo(struct PakActionLabelView *field);
```

No docblock yet.

### Frontend_SelectPakOperationTextThree

```c
s32 Frontend_SelectPakOperationTextThree(struct PakActionLabelView *field);
```

No docblock yet.

### Frontend_SelectPakOperationTextFour

```c
s32 Frontend_SelectPakOperationTextFour(struct PakActionLabelView *field);
```

No docblock yet.

### Frontend_SelectPakOperationTextFive

```c
s32 Frontend_SelectPakOperationTextFive(struct PakActionLabelView *field);
```

No docblock yet.

### Frontend_SelectPakConfirmationLabel

```c
s32 Frontend_SelectPakConfirmationLabel(struct PakActionLabelView *field);
```

No docblock yet.

---

## Related

- Uses: [pak_preview_selection](../../Include/Common/pak_preview_selection.md), [menu_event_handlers](../../Include/Menu/menu_event_handlers.md)
- Used By: none
- Related Blobs: none
