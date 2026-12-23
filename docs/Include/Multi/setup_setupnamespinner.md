<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_slots.md) | [Up](../../Home.md) | [Next](../Ovlgame/confirming_controller.md)

# setup_setupnamespinner

Source: `Include/Multi/setup_setupnamespinner.h`

## Data

### struct NameSlotPart

```c
struct NameSlotPart
```

Name-slot model a spinner menu points at: four 0x28-byte part records from +0x30, each with display flags at +0 (0x1800000 marks the highlighted slot).

Behavior:

- The name spinner marks the highlighted part of the model with the flags of this record.

### struct NameSlotModel

```c
struct NameSlotModel
```

Name slot model with four parts.

Behavior:

- The name spinner reads the four part records that follow the model header.

### struct NameSpinnerMenu

```c
struct NameSpinnerMenu
```

Name spinner menu fields.

Behavior:

- The name spinner reads the menu state, model, player id and input through this layout.

### struct PlayerOptionsEntry

```c
struct PlayerOptionsEntry
```

Player options entry fields.

Behavior:

- The options menu reads the state and the actor of the entry through this layout.

### struct StyleMultiDrawNameCursor

```c
struct StyleMultiDrawNameCursor
```

Style fields used to draw the name cursor.

Behavior:

- The cursor drawing reads the player id, alpha and fade through this layout.

### struct NameSpinnerEntry

```c
struct NameSpinnerEntry
```

Name entry state of one player.

Behavior:

- The name entry keeps the cursor value, blink timer, character count and text of the name in this record.

### struct NameEditMenuContext

```c
struct NameEditMenuContext
```

Name edit menu context.

Behavior:

- The name editor reaches the player that owns the profile through this layout.

## Functions

None.

---

## Related

- Uses: [aiprofile](../Common/aiprofile.md), [pak_enter_player_options](../Common/pak_enter_player_options.md)
- Used By: [volume](../../Source/Engine/volume.md)
- Related Blobs: none
