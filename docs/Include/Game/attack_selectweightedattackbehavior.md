<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Fx/us_screen_message_data.md) | [Up](../../Home.md) | [Next](player_rules.md)

# attack_selectweightedattackbehavior

Source: `Include/Game/attack_selectweightedattackbehavior.h`

## Data

### struct WeightSource

```c
struct WeightSource
```

Three weights of an attack choice.

Behavior:

- Attack selection reads the first, second and third weight from this layout.

### struct WeightedAttackSelectionBrainView

```c
struct WeightedAttackSelectionBrainView
```

Brain fields used to select a weighted attack.

Behavior:

- Attack selection reads the actor and writes the selected behavior through this layout.

### struct AttackBehaviorDefinitionView

```c
struct AttackBehaviorDefinitionView
```

Attack behavior definition field.

Behavior:

- Attack selection reads the address of the attack definition through this layout.

## Functions

None.

---

## Related

- Uses: [box_contact](../Common/box_contact.md), [resident_event_handler](../Common/resident_event_handler.md), [runtime_declarations](../Common/runtime_declarations.md), [sharedplayer](../Common/sharedplayer.md), [types](../types.md)
- Used By: [attack](../../Source/Ai/Nav/attack.md), [reselect](../../Source/Ai/Nav/reselect.md)
- Related Blobs: none
