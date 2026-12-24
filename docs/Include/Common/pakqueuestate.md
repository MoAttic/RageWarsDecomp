<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_save_text.md) | [Up](../../Home.md) | [Next](particle_lighting.md)

# pakqueuestate

Source: `Include/Common/pakqueuestate.h`

## Data

### struct PakQueueState

```c
struct PakQueueState
```

Status byte and message queue of controller pak operations.

Behavior:

- Control code locks the pak through the queue.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [Source/Ai/player](../../Source/Ai/player.md), [playerai](../../Source/Ai/playerai.md), [control](../../Source/Engine/control.md), [Source/Engine/session](../../Source/Engine/session.md), [tengine](../../Source/Engine/tengine.md), [playercount](../../Source/Frontend/playercount.md), [Source/Menu/Items/game](../../Source/Menu/Items/game.md), [playerstate](../../Source/Menu/Misc/playerstate.md), [note](../../Source/Menu/Pak/note.md), [prompt](../../Source/Menu/Pak/prompt.md), [timer](../../Source/Menu/Pak/timer.md), [extraoptions](../../Source/Menu/extraoptions.md), [initial](../../Source/Multi/initial.md), [confirming](../../Source/Ovlgame/confirming.md), [Source/Ovlgame/player](../../Source/Ovlgame/player.md), [smp_overlay](../../Source/Ui/Tsmos/Smp/smp_overlay.md), [ovlgame](../../Source/ovlgame.md)
- Related Blobs: none
