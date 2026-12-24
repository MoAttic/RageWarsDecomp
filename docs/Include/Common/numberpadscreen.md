<!-- cakeunbake:generated, do not edit by hand -->

[Prev](note_state.md) | [Up](../../Home.md) | [Next](obj.md)

# numberpadscreen

Source: `Include/Common/numberpadscreen.h`

## Data

### struct Meter

```c
struct Meter
```

A menu fade meter and the widget that draws it.

Behavior:

- Each step MUST move the amount toward its end.

### struct NumberPadScreen

```c
struct NumberPadScreen
```

The extra options screen with its option lists and number pad.

Behavior:

- The screen MUST apply a code only once all digits are entered.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [menu_advancefademeter](../Menu/menu_advancefademeter.md), [teammenu](../Menu/teammenu.md), [extraoptions](../../Source/Menu/extraoptions.md), [extra_options_menu](../../Source/extra_options_menu.md)
- Related Blobs: none
