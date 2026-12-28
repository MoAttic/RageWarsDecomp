<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_screen_elements.md) | [Up](../../Home.md) | [Next](menu_ui_providers.md)

# menu_screen_setup

Source: `Include/Common/menu_screen_setup.h`

## Data

### struct SetupModelVector

```c
struct SetupModelVector
```

No docblock yet.

Behavior:

- Model coordinate vector viewed either as three floats or as three 32-bit words, so native calls copy the exact bits.

### struct SetupScreenModel

```c
struct SetupScreenModel
```

No docblock yet.

Behavior:

- One 192-byte model preview record of the setup screen, viewed as initial transform or raw bytes.

### struct SetupScreen

```c
struct SetupScreen
```

No docblock yet.

Behavior:

- Setup screen state with its window, five model preview records, widget lists, selection, category and pulse phase. The versus results read the first four records as the player panels, the fifth as the tie preview, category as the winner slot and selection as the winner.

## Functions

None.

---

## Related

- Uses: [menu_model_preview](menu_model_preview.md), [model_preview_transform](model_preview_transform.md), [selectionscreenstate](selectionscreenstate.md), [sharedplayer](sharedplayer.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [Source/Frontend/menu](../../Source/Frontend/menu.md)
- Related Blobs: none
