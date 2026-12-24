<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game.md) | [Up](../../../Home.md) | [Next](option.md)

# language

Source: `Source/Menu/Items/language.c`

## Data

None.

## Functions

### Items_AdjustLanguage

```c
s32 Items_AdjustLanguage(void *first, void *second);
```

Steps the language setting from controller input (EU builds).

Behavior:

- Moves g_gameSettings.language by one within 0 to 3 with wrap: left steps down, right or A steps up.

Parameters:

- `first`: Menu entry; not used.
- `second`: Menu state that carries the controller input. MUST be valid.

Returns: Always 0.

### CItemValue_BindItemValueField

```c
s32 CItemValue_BindItemValueField(struct MenuBuildEntry *field);
```

Binds the language menu value row to its text table (EU build).

Behavior:

- Sets field->table to g_languageMenuAlternateTextTable.

Parameters:

- `field`: Row whose table pointer is set. MUST be valid.

Returns: Always 0.

### Items_SetLanguageTextTable

```c
s32 Items_SetLanguageTextTable(struct MenuBuildEntry *field);
```

Binds the language menu value row to its text table (EU-X build).

Behavior:

- Sets field->table to g_languageMenuTextTable.

Parameters:

- `field`: Row whose table pointer is set. MUST be valid.

Returns: Always 0.

---

## Related

- Uses: [built_menu](../../../Include/Menu/built_menu.md)
- Used By: none
- Related Blobs: none
