<!-- cakeunbake:generated, do not edit by hand -->

[Prev](fx.md) | [Up](../Home.md) | [Next](linkdata.md)

# itemmenu

Source: `Source/itemmenu.c`

## Data

None.

## Functions

### toggle

```c
static inline void toggle(CItemMenu *menu, CItem *item);
```

No docblock yet.

### ItemMenu_UpdateToggleMenu

```c
void ItemMenu_UpdateToggleMenu(CItemMenu *menu, Player *input);
```

No docblock yet.

### clearEntry

```c
static inline void clearEntry(CItem *e);
```

No docblock yet.

### isRestorable

```c
static inline s32 isRestorable(u32 address);
```

No docblock yet.

### ItemMenu_DrawEntries

```c
void ItemMenu_DrawEntries(CItemMenu *panel, Player *player);
```

No docblock yet.

### ItemMenu_ResetEntries

```c
void ItemMenu_ResetEntries(CItemMenu *rec);
```

No docblock yet.

### ItemMenu_SetEntry

```c
s32 ItemMenu_SetEntry(char *menu, s32 entryValue, s32 entryKey, s32 imageResource, s32 imageFrame, f32 restoreValue, s32 restoreExtra, s32 selectCallbackAddress, s32 updateCallbackAddress);
```

No docblock yet.

### ItemMenu_IsSelectedEntryActive

```c
s32 ItemMenu_IsSelectedEntryActive(void *menu);
```

No docblock yet.

### ItemMenu_AdvanceSelection

```c
s32 ItemMenu_AdvanceSelection(CItemMenu *menu, s32 backward);
```

No docblock yet.

### ItemMenu_ClearEntry

```c
void ItemMenu_ClearEntry(CItem *entry);
```

No docblock yet.

### ItemMenu_ToggleEntry

```c
void ItemMenu_ToggleEntry(void *entryAddress, void *menuAddress);
```

No docblock yet.

### ItemMenu_RestoreBootMemory

```c
s32 ItemMenu_RestoreBootMemory(void);
```

No docblock yet.

### ItemMenu_RestoreBootMemoryNoOp

```c
void ItemMenu_RestoreBootMemoryNoOp(void);
```

No docblock yet.

### ItemMenu_IsRestorableAddress

```c
s32 ItemMenu_IsRestorableAddress(u32 address);
```

No docblock yet.

### ItemMenu_IsRestorableAddressNoOp

```c
void ItemMenu_IsRestorableAddressNoOp(void);
```

No docblock yet.

---

## Related

- Uses: [rangenode](../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
