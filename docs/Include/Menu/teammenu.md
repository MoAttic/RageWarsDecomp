<!-- cakeunbake:generated, do not edit by hand -->

[Prev](state.md) | [Up](../../Home.md) | [Next](track_tables.md)

# teammenu

Source: `Include/Menu/teammenu.h`

## Data

### struct CBarrelWeapon_t

```c
struct CBarrelWeapon_t (typedef CBarrelWeapon)
```

The weapon barrel (wheel) menu: CBarrel_t and CBarrelWeapon_t of the debug catalog.

Behavior:

- Describes one weapon on the wheel, its enabled state and its rotation, spin and scale, which the wheel animates and draws.

### struct CBarrel_t

```c
struct CBarrel_t (typedef CBarrel)
```

The weapon wheel with its mode, timers, rotation, glow, 36 weapon slots and selection state.

Behavior:

- Runs the weapon selection wheel a player opens in play, which tracks the opening, the highlighted weapon and the quick select.

### struct TeamMenuPlayerControllerView

```c
struct TeamMenuPlayerControllerView
```

Partial view of a player whose controller pointer sits at offset 0x698.

Behavior:

- Lets the team menu reach the controller axes of a player.

### struct TeamWeaponRuntimePlayerView

```c
struct TeamWeaponRuntimePlayerView
```

Partial view of a player with its options, shield duration, controller and lock state.

Behavior:

- Gives the team weapon wheel the player fields it reads and changes while the wheel is open.

### struct Item

```c
struct Item
```

One drawn item of the team wheel with its slot, weapon, position, icon and size.

Behavior:

- Places one weapon icon on the wheel.

### struct TeamMenuSlotView

```c
struct TeamMenuSlotView
```

One slot of the team wheel with its team, angle, angular velocity and scale.

Behavior:

- Tracks where a team sits on the wheel as it turns.

### struct TeamMenu

```c
struct TeamMenu
```

The team wheel menu with its states, opening amount, spin, four team slots, cursor and hover.

Behavior:

- Lets a player pick a team from a wheel, which opens, spins to the choice and reports the cursor and hover slot.

### struct TeamMenuSelectionPairView

```c
struct TeamMenuSelectionPairView
```

Partial view of a team menu with its cursor at offset 0x6C and hover at 0x70.

Behavior:

- Lets selection code read the cursor and hover slots of the menu.

### struct Entry34

```c
struct Entry34
```

A weapon entry with its weapon id, info pointer, owned flag and position.

Behavior:

- Describes a weapon the wheel can show and whether the player owns it.

### struct Entry

```c
struct Entry
```

Partial view of a team entry with its team at offset 0x1E and enabled flag after it.

Behavior:

- Tells the team wheel which team an entry stands for and whether it can be chosen.

### struct TeamMenuIconView

```c
struct TeamMenuIconView
```

One icon of the team wheel with its slot, position, icon and size.

Behavior:

- Places one team icon on the wheel.

### struct TeamMenuPlayerLinksView

```c
struct TeamMenuPlayerLinksView
```

Partial view of a player with its options pointer at offset 0x5D8 and controller pointer at 0x698.

Behavior:

- Lets the team menu reach a player's options and controller.

### struct TeamWeaponSelectionPlayerView

```c
struct TeamWeaponSelectionPlayerView
```

Partial view of a player with its flags, options, selected, requested and pending weapon, controller and lock state.

Behavior:

- Gives the team weapon selection the player fields it reads and writes while a weapon is chosen.

### struct MenuCteamselectDrawTeamWheel

```c
struct MenuCteamselectDrawTeamWheel
```

The state the team select screen draws its wheel from, with the open amount, four slots and the cursor.

Behavior:

- Tells the wheel drawing whether the wheel is active, how open it is and where each team slot and the cursor sit.

### struct StickInput

```c
struct StickInput
```

Partial view of a controller input whose stick x and y sit at offset 0xC6.

Behavior:

- Reports the analog stick position that the wheel reads.

### struct StickPlayer

```c
struct StickPlayer
```

Partial view of a player whose input pointer sits at offset 0x698.

Behavior:

- Lets the wheel reach the stick input of a player.

## Functions

None.

---

## Related

- Uses: [animation](../Common/animation.md), [numberpadscreen](../Common/numberpadscreen.md), [runtime_declarations](../Common/runtime_declarations.md), [sharedplayer](../Common/sharedplayer.md), [track_spline](../Common/track_spline.md), [vector4f](../Common/vector4f.md), [scroll](scroll.md), [types](../types.md)
- Used By: [cbarrel](../../Source/Ai/cbarrel.md), [cteamselect](../../Source/Ai/cteamselect.md), [sequence](../../Source/Engine/Cinema/sequence.md), [Source/Menu/Items/character](../../Source/Menu/Items/character.md), [playerstate](../../Source/Menu/Misc/playerstate.md), [status](../../Source/Menu/Pak/status.md), [extraoptions](../../Source/Menu/extraoptions.md), [track](../../Source/Menu/track.md), [track_angles](../../Source/Menu/track_angles.md), [smp_list](../../Source/Ui/Tsmos/Smp/smp_list.md), [initfrontendmenus](../../Source/Ui/Tsmos/initfrontendmenus.md), [tsmos_initializeeuropeanfrontend](../../Source/Ui/Tsmos/tsmos_initializeeuropeanfrontend.md), [smp](../../Source/Ui/smp.md), [extra_options_menu](../../Source/extra_options_menu.md)
- Related Blobs: none
