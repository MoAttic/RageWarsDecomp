<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_layouts.md) | [Up](../Home.md) | [Next](stdarg.md)

# pickup_layouts

Source: `Include/pickup_layouts.h`

## Data

### struct SpecialPickupRecipientView

```c
struct SpecialPickupRecipientView
```

Player fields a special pickup reads and changes.

Behavior:

- Special pickups read the player's position, health, bonus counts and reaction state through this layout and write the reaction and delay fields.

### struct SpecialPickupDefinition

```c
struct SpecialPickupDefinition
```

One row of the special pickup table.

Behavior:

- A special pickup row gives its text per language, its id, its sound and its event.

### struct SpecialPickupActorDefinitionView

```c
struct SpecialPickupActorDefinitionView
```

Actor definition field used by special pickups.

Behavior:

- A special pickup reads the level progress id of its actor definition through this layout.

### struct SpecialPickupPlayerOptions

```c
struct SpecialPickupPlayerOptions
```

Player option bytes used by special pickups.

Behavior:

- Special pickups read whether the player carries or returned a flag and the player's team through this layout.

## Functions

None.

---

## Related

- Uses: [types](types.md)
- Used By: [pickup](../Source/pickup.md)
- Related Blobs: none
