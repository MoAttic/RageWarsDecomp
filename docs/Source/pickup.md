<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pause.md) | [Up](../Home.md) | [Next](Achieve/match.md)

# pickup

Source: `Source/pickup.c`

## Data

### struct Shared_MenuAmountColumn

```c
struct Shared_MenuAmountColumn
```

One column of the menu amount table, 400 bytes apart.

Behavior:

- Indexing by column MUST step over the whole record.

### struct PowerupEntry

```c
struct PowerupEntry
```

One of the three 0x18 byte powerup rows.

Behavior:

- Collecting the item MUST run the handler, which fills the action slot and grants the ammunition.

## Functions

### find_handler

```c
static inline PowerupIdEntry *find_handler(char *table, s32 count, s32 size, s32 id);
```

Finds the record with an id in a pickup definition table.

Parameters:

- `table`: First record of the table.
- `count`: Number of records.
- `size`: Size of a record in bytes.
- `id`: Id to find.

Returns: The record, or null when no id matches.

### Pickup_CanCollect

```c
s32 Pickup_CanCollect(s32 prop, Player *actor);
```

Returns whether a player actor can use the pickup, by the rule of the definition table that holds the pickup.

Behavior:

- Only a living player can collect, and each kind of pickup is collectable by the rule of its definition table.

Parameters:

- `prop`: Pickup object being tested.
- `actor`: Actor that wants to collect it.

Returns: 1 when the actor can use the pickup, otherwise 0.

Note: In frag tag the bonus player can use any pickup. A powerup needs a special model id, or a free slot while keys 3 and 7 are not both in use. A weapon needs a special model id or room below the ammo capacity. A health item needs health below the maximum. Any ammo item is usable, and so is any special item but 0xBD6.

### Pickup_DispatchHandler

```c
s32 Pickup_DispatchHandler(Player *actor, s32 target, s32 id);
```

Runs the pickup handler that owns an item id.

Behavior:

- A living player's pickup goes to the first definition table that holds its id, and its handler decides if it is taken.

Parameters:

- `actor`: Player that touched the pickup.
- `target`: Pickup object.
- `id`: Actor type id of the pickup.

Returns: The result of the first handler that accepted the pickup, or 0.

### Pickup_ApplyWeaponPickup

```c
s32 Pickup_ApplyWeaponPickup(Player *player, MultiChannelItemEffect *pickup);
```

Applies a weapon pickup to a player.

Behavior:

- A weapon the player owns gets its ammo, a new one is granted, and a better weapon can become the current one.

Parameters:

- `player`: Player that collects the pickup.
- `pickup`: Weapon pickup definition.

Returns: 1 when the pickup was taken, otherwise 0.

### Pickup_ApplySpecialPickup

```c
s32 Pickup_ApplySpecialPickup(Player *recipient, SpecialPickupDefinition *pickup);
```

Applies a special pickup: match mode switches, a random reaction, level progress, or health and ammunition bonuses.

Behavior:

- MUST ignore a player with no health. A handled pickup MUST flash the view, post the row text, play its sound and raise its event. MAY change match counters, player inventory and profile progress.

Parameters:

- `recipient`: collecting player
- `pickup`: special pickup row; ids 3030 to 5057 select the effect

Returns: 1 when the pickup was handled, otherwise 0.

### announcePowerup

```c
static inline void announcePowerup(struct Player *player, PowerupEntry *entry);
```

Announces a powerup: flashes the player's view, posts the entry's message in the current language, plays its sound at the player and raises its event.

Parameters:

- `player`: Player that took the powerup.
- `entry`: Powerup definition.

### Pickup_HandlePowerWeaponPickup

```c
s32 Pickup_HandlePowerWeaponPickup(struct Player *player, PowerupEntry *entry);
```

Takes a powerup: it gets weapon key 3 or 7, whichever no action slot uses yet, and its ammunition is added. A powerup the player already holds only gives the pickup feedback.

Behavior:

- A powerup takes a free action slot, becomes the pending weapon outside tag matches and adds its ammo, or is refused when no slot is free.

Parameters:

- `player`: Player that collects the pickup.
- `entry`: Powerup definition.

Returns: 1 when taken, otherwise 0.

Note: For the bonus player of a tag match the powerup does not become the pending weapon, and a held powerup only counts as held for the g_playerSpecialModelIds teams.

### Pickup_ApplyEuropeanExtendedPowerup

```c
s32 Pickup_ApplyEuropeanExtendedPowerup(struct Player *player, PowerupEntry *pickup, LevelActor *obj);
```

Pickup effect handler: applies the pickup's effect id (0x708..0x70F) to the player (two float settings, an accumulated float or a sound/effect spawn through ItemMenu_SetEntry) then shows the pickup text in the current language, plays its sound and raises its event. Returns one.

Behavior:

- The powerup effect of its id applies to the player, then the pickup text, sound and event are shown.

Parameters:

- `player`: Player that collects the pickup.
- `pickup`: Powerup definition.
- `obj`: Level actor that carries the pickup payload.

Returns: Always 1.

### Pickup_ApplyEuropeanPowerup

```c
s32 Pickup_ApplyEuropeanPowerup(struct Player *player, PowerupEntry *pickup, LevelActor *obj);
```

Pickup effect handler: applies the pickup's effect id (0x708..0x70F) to the player (two float settings, an accumulated float or a sound/effect spawn through ItemMenu_SetEntry) then shows the pickup text in the current language, plays its sound and raises its event. Returns one.

Behavior:

- The powerup effect of its id applies to the player, then the pickup text, sound and event are shown.

Parameters:

- `player`: Player that collects the pickup.
- `pickup`: Powerup definition.
- `obj`: Level actor that carries the pickup payload.

Returns: Always 1.

### Pickup_FindPowerupEntry

```c
void *Pickup_FindPowerupEntry(s32 itemId);
```

Returns the record of g_pickupPowerupDefinitions whose id is itemId, or null when none matches.

Behavior:

- A caller gets the powerup definition of an id.

Parameters:

- `itemId`: Pickup id to find.

Returns: The matching powerup definition, or 0.

### Pickup_FindAmmoEntry

```c
void *Pickup_FindAmmoEntry(s32 pickupId);
```

Returns the record of g_pickupWeaponDefinitions whose id is pickupId, or null when none matches.

Behavior:

- A caller gets the weapon pickup definition of an id.

Parameters:

- `pickupId`: Pickup id to find.

Returns: The matching weapon definition, or 0.

### Pickup_FindHealthEntry

```c
void *Pickup_FindHealthEntry(s32 pickupId);
```

Returns the record of g_pickupHealthDefinitions whose id is pickupId, or null when none matches.

Behavior:

- A caller gets the health pickup definition of an id.

Parameters:

- `pickupId`: Pickup id to find.

Returns: The matching health definition, or 0.

### Pickup_FindSpecialEntry

```c
void *Pickup_FindSpecialEntry(s32 pickupId);
```

Returns the record of g_pickupSpecialDefinitions whose id is pickupId, or null when none matches.

Behavior:

- A caller gets the special pickup definition of an id.

Parameters:

- `pickupId`: Pickup id to find.

Returns: The matching special definition, or 0.

### Pickup_FindSingleEntry

```c
void *Pickup_FindSingleEntry(s32 pickupId);
```

Walks the 2 records of g_pickupSingleDefinitions; returns the one whose id is pickupId, or null.

Behavior:

- A caller gets the single ammo pickup definition of an id.

Parameters:

- `pickupId`: Pickup id to find.

Returns: The matching single definition, or 0.

### Pickup_FindTargetedEntry

```c
void *Pickup_FindTargetedEntry(s32 pickupId);
```

Walks the 16 records of g_pickupTargetedDefinitions; returns the one whose id is pickupId, or null.

Behavior:

- A caller gets the targeted pickup definition of an id.

Parameters:

- `pickupId`: Pickup id to find.

Returns: The matching targeted definition, or 0.

### Pickup_TryCollectActor

```c
void Pickup_TryCollectActor(void *actor, void *pickup);
```

Lets the actor collect the pickup. A recycled pickup (flag 8) can be collected while its state flag 1 is set; any other pickup only while it is not yet collected (flag 1 clear). A pickup the handler accepts is marked collected, then either recycled or recorded in the level and linked to its source objects.

Behavior:

- A pickup the handler accepts is marked collected and then recycled, or recorded in the level and linked to its source objects.

Parameters:

- `actor`: Actor that touched the pickup.
- `pickup`: Pickup object.

### Pickup_ApplyAmmo

```c
s32 Pickup_ApplyAmmo(void *player, void *pickupEntry);
```

Apply an effect descriptor's optional setup, resource, sound, and callback.

Behavior:

- The pickup adds its ammo type when it names one, and the player sees the screen flash, message, sound and dialog.

Parameters:

- `player`: Player that collects the ammunition.
- `pickupEntry`: Ammunition definition.

Returns: Always 1.

### Pickup_ApplyHealth

```c
s32 Pickup_ApplyHealth(void *player, void *pickup);
```

Advance a timed effect and apply its optional resource, sound, and callback.

Behavior:

- A living player gains the pickup's health up to the maximum, and the pickup feedback plays only when health was added.

Parameters:

- `player`: Player that collects the health.
- `pickup`: Health definition.

Returns: 1 when a living player gained health, otherwise 0.

### Pickup_ApplyLifePoints

```c
s32 Pickup_ApplyLifePoints(void *player, void *pickup);
```

Apply an accumulating effect descriptor and its optional payloads.

Behavior:

- The pickup adds to the player's health fraction, and each 100 gives a respawn life up to nine, then the feedback plays.

Parameters:

- `player`: Player that collects the life points.
- `pickup`: Life point definition.

Returns: Always 1.

### Pickup_ApplyPowerup

```c
s32 Pickup_ApplyPowerup(Player *player, PowerupIdEntry *pickup, LevelActor *effectActor);
```

Apply a scripted effect command and its optional sound callbacks.

Behavior:

- The scripted powerup of the pickup id starts a timer or an item menu entry on the player, then the feedback plays.

Parameters:

- `player`: Player that collects the powerup.
- `pickup`: Powerup entry with the pickup id.
- `effectActor`: Effect actor whose definition holds the amount.

Returns: 1 when the powerup is applied.

### Pickup_ApplyAmmoBundle

```c
s32 Pickup_ApplyAmmoBundle(Player *player, AmmoBundleDefinition *ammoBundle);
```

Apply a three-channel effect descriptor and its optional payloads.

Behavior:

- The three ammo channels of the bundle are added to the player and the feedback plays.

Parameters:

- `player`: Player that collects the bundle.
- `ammoBundle`: Bundle with three ammunition amounts.

Returns: Always 1.

### Pickup_FindBonusEntry

```c
void *Pickup_FindBonusEntry(s32 bonusId);
```

Finds the ammo bundle definition of an id.

Behavior:

- A caller gets the ammo bundle of a bonus id.

Parameters:

- `bonusId`: Bonus id to find.

Returns: The matching ammo bundle definition, or 0.

### Pickup_ShowFeedback

```c
void Pickup_ShowFeedback(void *recipientActor, void *resource, s32 sound, s32 callback);
```

Apply optional resource, sound, and callback effects for an actor.

Behavior:

- A pickup flashes the actor's camera, shows its message, plays its sound at the actor and starts its dialog.

Parameters:

- `recipientActor`: Player that collected the pickup.
- `resource`: Message text, or null for none.
- `sound`: Sound to play, or 0 for none.
- `callback`: Dialog group to play, or 0 for none.

### Pickup_ToggleEffectAndFlash

```c
s32 Pickup_ToggleEffectAndFlash(Player *actorView);
```

Flips the pickup effect switch of a player and flashes the camera.

Behavior:

- The effect switches on or off and the player's camera flashes white.

Parameters:

- `actorView`: Player that toggles the effect.

Returns: Always 1.

### Pickup_HandleItemUpdate

```c
int Pickup_HandleItemUpdate(void);
```

Return the one status used by callers.

Behavior:

- The item update step reports success and changes nothing.

Returns: Always 1.

### Pickup_NoOp_de

```c
void Pickup_NoOp_de(void);
```

Does nothing.

Behavior:

- Calling it has no effect.

### Pickup_ClassifyMenuCode

```c
s32 Pickup_ClassifyMenuCode(s32 menuCode);
```

Sorts a menu code into its group of one thousand.

Behavior:

- Codes from 1000 to 6999 give their thousands group, and the end codes of each group and 99 give 0.

Parameters:

- `menuCode`: Menu code to classify.

Returns: The group from 1 to 6, or 0 for the group end codes.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../Include/Ai/Weapon/weapon.md), [animationtriggerdefinition](../Include/Common/animationtriggerdefinition.md), [game_player_and_menu_state](../Include/Common/game_player_and_menu_state.md), [osviscale](../Include/Common/osviscale.md), [pickup_applyspecialpickup_symbols](../Include/Pickup/pickup_applyspecialpickup_symbols.md), [pickup_definitions](../Include/Pickup/pickup_definitions.md), [pickup_trailing_text](../Include/Pickup/pickup_trailing_text.md), [pickup_layouts](../Include/pickup_layouts.md), [Source/Engine/session](Engine/session.md)
- Used By: none
- Related Blobs: none
