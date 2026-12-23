<!-- cakeunbake:generated, do not edit by hand -->

[Prev](items_preparemenureturneux.md) | [Up](../../../Home.md) | [Next](option.md)

# language

Source: `Source/Menu/Items/language.c`

## Data

None.

## Functions

### Items_AdjustLanguage

```c
s32 Items_AdjustLanguage(void *first, void *second);
```

Steps the language setting from the language menu row.

Behavior:

- Changes the stored language by the requested step and keeps it within the four languages.

Parameters:

- `first`: menu entry, not used.
- `second`: row that carries the step request.

Returns: zero.

### CItemValue_BindItemValueField

```c
s32 CItemValue_BindItemValueField(struct ItemValueBindingView *field);
```

Binds the alternate language text table to a menu value field.

Behavior:

- Points the field at the alternate language menu text table.

Parameters:

- `field`: value field to bind.

Returns: zero.

### Items_SetLanguageTextTable

```c
s32 Items_SetLanguageTextTable(struct ItemValueBindingView *field);
```

Binds the language menu text table to a menu value field.

Behavior:

- Points the field at the language menu text table.

Parameters:

- `field`: value field to bind.

Returns: zero.

---

## Related

- Uses: [measured_storage](../../../Include/Common/measured_storage.md)
- Used By: none
- Related Blobs: none
