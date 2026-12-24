<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Fx/us_screen_message_data.md) | [Up](../../Home.md) | [Next](player_rules.md)

# attack_selectweightedattackbehavior

Source: `Include/Game/attack_selectweightedattackbehavior.h`

## Data

### struct WeightSource

```c
struct WeightSource
```

The character intelligence read to choose an attack.

Behavior:

- Attack selection weighs the close, medium and far attack comfort of the character.

## Functions

None.

---

## Related

- Uses: [box_contact](../Common/box_contact.md), [resident_event_handler](../Common/resident_event_handler.md), [runtime_declarations](../Common/runtime_declarations.md), [sharedplayer](../Common/sharedplayer.md), [types](../types.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md)
- Used By: [attack](../../Source/Ai/Nav/attack.md), [reselect](../../Source/Ai/Nav/reselect.md)
- Related Blobs: none
