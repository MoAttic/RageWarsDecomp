<!-- cakeunbake:generated, do not edit by hand -->

[Prev](definition_data.md) | [Up](../../../Home.md) | [Next](../Items/game_and_player_options.md)

# earlier_menu

Source: `Include/Menu/Build/earlier_menu.h`

## Data

### struct EarlierMenuItem

```c
struct EarlierMenuItem
```

Menu records in the earlier images are for inspection only. Callback addresses refer to paged code and must never be called in this build.

Behavior:

- Records one item of an earlier release's menu, its type, flags, position, colour, resource and callback addresses, for inspection only.

### struct EarlierMenuScreen

```c
struct EarlierMenuScreen
```

A screen of an earlier release's menu, with its item table, callbacks, position and next screen.

Behavior:

- Records one whole menu screen of an earlier release for inspection only.

### struct EarlierMenuKey

```c
struct EarlierMenuKey
```

A keyboard key of an earlier release's menu with its label and one extra word.

Behavior:

- Records the label shown on one key of the earlier name entry keyboard.

### struct EarlierOptionFlag

```c
struct EarlierOptionFlag
```

An option flag of an earlier release with the word it lives in, its name, its mask and its enabled value.

Behavior:

- Records which bit of an options word an earlier menu entry toggles and what it is called.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
