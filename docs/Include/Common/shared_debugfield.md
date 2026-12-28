<!-- cakeunbake:generated, do not edit by hand -->

[Prev](session_state.md) | [Up](../../Home.md) | [Next](shared_gameslot.md)

# shared_debugfield

Source: `Include/Common/shared_debugfield.h`

## Data

### struct Shared_DebugField

```c
struct Shared_DebugField
```

Debug menu field descriptor: name, value type, limits, step, scale and a getter returning the value pointer.

Behavior:

- The debug menu MUST step and format the value it describes through these fields.

### struct Shared_DebugWidget

```c
struct Shared_DebugWidget
```

A menu entry that holds a debug field descriptor or a text table.

Behavior:

- Gives label rows the descriptor or text table they show.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [built_menu](../Menu/built_menu.md), [types](../types.md)
- Used By: [weapon_switch_actions](../Weapons/weapon_switch_actions.md), [playerai](../../Source/Ai/playerai.md)
- Related Blobs: none
