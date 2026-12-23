<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Actionhit/actionhit.md) | [Up](../../../../Home.md) | [Next](../../Enemies/turretai_layouts.md)

# movingai

Source: `Include/Ai/Devices/Movingai/movingai.h`

## Data

### struct GameModeEnableView

```c
struct GameModeEnableView
```

Game mode flag of a session.

Behavior:

- A moving device checks the local play flag stored here to decide whether it works in this match.

### struct Params

```c
struct Params
```

Effect parameters made of a vector and a word.

Behavior:

- A spawned effect takes its offset and its extra value from these parameters.

## Functions

None.

---

## Related

- Uses: [small_records](../../../Common/small_records.md), [types](../../../types.md)
- Used By: [Source/Ai/Devices/movingai](../../../../Source/Ai/Devices/movingai.md), [linktables](../../../../Source/Data/Overlays/Actor/linktables.md), [Source/Ovlgame/player](../../../../Source/Ovlgame/player.md)
- Related Blobs: none
