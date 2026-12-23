<!-- cakeunbake:generated, do not edit by hand -->

[Prev](format.md) | [Up](../../Home.md) | [Next](frontend_video_mode.md)

# frag_tag_scores

Source: `Include/Common/frag_tag_scores.h`

## Data

### struct Scores

```c
struct Scores
```

No docblock yet.

Behavior:

- Views a player score record, exposing the table of eight per player scores at offset 0x1C.

### struct FragTagPlayerListNode

```c
struct FragTagPlayerListNode
```

No docblock yet.

Behavior:

- Views one node of the player list used by frag tag scoring, exposing the player index, the score record and the next node link.

### struct Root

```c
struct Root
```

No docblock yet.

Behavior:

- Views the match root record, exposing the head of its player list at offset 0x20.

### struct ObjRecV6

```c
struct ObjRecV6
```

No docblock yet.

Behavior:

- Views a saved player object record, exposing the saved position, source handle, resource block, yaw and flags.

### struct HudGlobals

```c
struct HudGlobals
```

No docblock yet.

Behavior:

- Holds the global heads up display fade value, a reserved byte and the display state.

### struct SubActor

```c
struct SubActor
```

No docblock yet.

Behavior:

- Views the fields of a player actor that hold its score, tested against the score limit, and its waiting request and wait state bytes.

### struct PlayerProfileView

```c
struct PlayerProfileView
```

No docblock yet.

Behavior:

- Views a player profile, exposing the difficulty byte at offset 0x93.

### struct TransientDamagePlayerView

```c
struct TransientDamagePlayerView
```

No docblock yet.

Behavior:

- Views the player fields that damage handling reads, including actor kind, object id, flags, projectile owner, profile and computer control.

### struct TransientPlayerResetView

```c
struct TransientPlayerResetView
```

No docblock yet.

Behavior:

- Views the player fields cleared on a reset, namely the floor clearance, the scan cleared word and the link to the next player.

### struct PlayerDamageVisualState

```c
struct PlayerDamageVisualState
```

No docblock yet.

Behavior:

- Views the player damage state byte and the health value that drive the damage visuals.

### struct WorldWeaponsUpdateWorldPlayers

```c
struct WorldWeaponsUpdateWorldPlayers
```

No docblock yet.

Behavior:

- Views the world record fields that the weapons update reads, namely the player array pointer and the spin value.

### struct Receiver

```c
struct Receiver
```

No docblock yet.

Behavior:

- Views the receiving player fields of a transfer, exposing an index at offset 0x5A4 and an amount.

### struct CPlayerDamageOverTime_t

```c
struct CPlayerDamageOverTime_t
```

No docblock yet.

Behavior:

- Tracks a damage over time effect on a player, with frames remaining, the damage source, total damage, damage already issued and an inflator flag.

### struct PlayerWorldActorTables

```c
struct PlayerWorldActorTables
```

No docblock yet.

Behavior:

- Views the world record fields that actor tables read, exposing the pointer to the player array at offset 0x20.

### struct ViewState

```c
struct ViewState
```

No docblock yet.

Behavior:

- Views a screen view record, exposing its float width and height at offset 0x29C.

### struct IntegerStateB4C

```c
struct IntegerStateB4C
```

No docblock yet.

Behavior:

- Views the world record count word at offset 0xB48 that tracks the second item count.

### struct Game

```c
struct Game
```

No docblock yet.

Behavior:

- Holds the match state word followed by the rules record of the current game.

### struct ActorNode

```c
struct ActorNode
```

No docblock yet.

Behavior:

- Views one node of the player actor list, exposing the actor kind, its score record and the link to the next node.

### struct FragTagLinkedActorView

```c
struct FragTagLinkedActorView
```

No docblock yet.

Behavior:

- Views a linked player actor, exposing its resource key and flags, flags word, actor block, owner and next link.

### struct TransientPlayerWorldCounts

```c
struct TransientPlayerWorldCounts
```

No docblock yet.

Behavior:

- Views the world record count word at offset 0x944 that tracks the first item count.

### struct FragTagPlayerListView

```c
struct FragTagPlayerListView
```

No docblock yet.

Behavior:

- Views a player in the frag tag list, exposing its profile, weapon handle, zoom level and model variant, alternate fire state and next player.

### struct FadeEmitterView

```c
struct FadeEmitterView
```

No docblock yet.

Behavior:

- Views a fade emitter record, exposing its world position at offset 0x128.

### struct MenuWeaponsUpdateWorldPlayers

```c
struct MenuWeaponsUpdateWorldPlayers
```

No docblock yet.

Behavior:

- Views the world record fields that the menu weapons update reads, namely the allowed byte, the open flag and the menu rules.

### struct TransientPlayerDamagePacket

```c
struct TransientPlayerDamagePacket
```

No docblock yet.

Behavior:

- Pairs the player that dealt a hit with the amount of damage it delivers.

### struct Stats

```c
struct Stats
```

No docblock yet.

Behavior:

- Views a player statistics record, exposing the table of eight kill counts at offset 0x3C.

### struct HudState

```c
struct HudState
```

No docblock yet.

Behavior:

- Views the heads up display state of a player, exposing its float timer at offset 0x5D4.

### struct Player16C0

```c
struct Player16C0
```

No docblock yet.

Behavior:

- Views a player record, exposing its alive flag and the pair of marker matrices at offset 0x1640.

### struct TransientWorldPlayerSlotView

```c
struct TransientWorldPlayerSlotView
```

No docblock yet.

Behavior:

- Views the world record slot that holds the pointer to the first item slot table at offset 0x144.

### struct Inventory

```c
struct Inventory
```

No docblock yet.

Behavior:

- Views a player inventory, exposing the three item entries at offset 0x5F4.

### struct TransientWorldItemSlotView

```c
struct TransientWorldItemSlotView
```

No docblock yet.

Behavior:

- Views the world record slot that holds the pointer to the second item slot table at offset 0x948.

### struct PlayerResourceHandle

```c
struct PlayerResourceHandle
```

No docblock yet.

Behavior:

- Stores a player resource reference that is read either as a pointer or as an integer handle.

### struct ObjRecV5

```c
struct ObjRecV5
```

No docblock yet.

Behavior:

- Views a live player object record, exposing its position, source handle, resource block, yaw, actor block, controller state, resource handles and cooldown.

### struct PlayerControllerView

```c
struct PlayerControllerView
```

No docblock yet.

Behavior:

- Views the player fields that controller driven updates read, including controls, camera, health, selected weapon, tint state and visibility.

### struct DamageSourceFlagsView

```c
struct DamageSourceFlagsView
```

No docblock yet.

Behavior:

- Views the flags word and the status flags word of a damage source.

### struct RulesWeaponsDrawTintedPlayer

```c
struct RulesWeaponsDrawTintedPlayer
```

No docblock yet.

Behavior:

- Views the rules fields read when drawing a tinted player, namely the team setting at offset 0x54 and the color byte at offset 0x73.

### struct FragTagSelectionActorView

```c
struct FragTagSelectionActorView
```

No docblock yet.

Behavior:

- Views the actor fields read during frag tag selection, namely a flags word at offset 0x3E8 and a value word at offset 0x86C.

### struct Round

```c
struct Round
```

No docblock yet.

Behavior:

- Views the round record, exposing the head of its player actor list at offset 0x20.

### struct ForcePlayer

```c
struct ForcePlayer
```

No docblock yet.

Behavior:

- Views a player affected by a force field, exposing its active flag, strength, origin, attract flag and next player link.

### struct ForcePlayerList

```c
struct ForcePlayerList
```

No docblock yet.

Behavior:

- Views the record that holds the head of the force affected player list at offset 0x20.

### struct ForceBody

```c
struct ForceBody
```

No docblock yet.

Behavior:

- Views a body pushed by a force field, exposing its position, velocity and direction vectors.

## Functions

None.

---

## Related

- Uses: [playerai_entermovingsequencestate_data](../Ai/Player/playerai_entermovingsequencestate_data.md), [player_updatefragtagselection](../Ai/player_updatefragtagselection.md), [gameplay_camera](gameplay_camera.md), [multiplayeroptions](multiplayeroptions.md), [particle_lighting](particle_lighting.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [player_rules](../Game/player_rules.md), [types](../types.md), [mutex](../../Source/Engine/Cache/mutex.md)
- Used By: [player_record_and_fragtag_views](player_record_and_fragtag_views.md)
- Related Blobs: none
