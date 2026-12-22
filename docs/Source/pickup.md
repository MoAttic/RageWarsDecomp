<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pause.md) | [Up](../Home.md) | [Next](Achieve/match.md)

# pickup

Source: `Source/pickup.c`

## Data

### struct Shared_MenuAmountColumn

```c
struct Shared_MenuAmountColumn
```

No docblock yet.

### struct SpecialPickupRecipientView

```c
struct SpecialPickupRecipientView
```

No docblock yet.

### struct SpecialPickupDefinition

```c
struct SpecialPickupDefinition
```

No docblock yet.

### struct SpecialPickupActorDefinitionView

```c
struct SpecialPickupActorDefinitionView
```

No docblock yet.

### struct SpecialPickupPlayerOptions

```c
struct SpecialPickupPlayerOptions
```

No docblock yet.

### struct PowerupEntry

```c
struct PowerupEntry
```

No docblock yet.

### struct EffectAmount

```c
struct EffectAmount
```

No docblock yet.

### struct PickupPowerupPayloadView

```c
struct PickupPowerupPayloadView
```

No docblock yet.

## Functions

### find_handler

```c
static inline PowerupIdEntry *find_handler(char *table, s32 count, s32 size, s32 id);
```

No docblock yet.

### Pickup_CanCollect

```c
s32 Pickup_CanCollect(s32 prop, Player *actor);
```

No docblock yet.

### Pickup_DispatchHandler

```c
s32 Pickup_DispatchHandler(Player *actor, s32 target, s32 id);
```

No docblock yet.

### Pickup_ApplyWeaponPickup

```c
s32 Pickup_ApplyWeaponPickup(Player *player, MultiChannelItemEffect *pickup);
```

No docblock yet.

### Pickup_ApplySpecialPickup

```c
s32 Pickup_ApplySpecialPickup(SpecialPickupRecipientView *recipient, SpecialPickupDefinition *pickup);
```

No docblock yet.

### announcePowerup

```c
static inline void announcePowerup(struct Player *player, PowerupEntry *entry);
```

No docblock yet.

### Pickup_HandlePowerWeaponPickup

```c
s32 Pickup_HandlePowerWeaponPickup(struct Player *player, PowerupEntry *entry);
```

No docblock yet.

### Pickup_ApplyEuropeanExtendedPowerup

```c
s32 Pickup_ApplyEuropeanExtendedPowerup(struct Player *player, PowerupEntry *pickup, LevelActor *obj);
```

No docblock yet.

### Pickup_ApplyEuropeanPowerup

```c
s32 Pickup_ApplyEuropeanPowerup(struct Player *player, PowerupEntry *pickup, LevelActor *obj);
```

No docblock yet.

### Pickup_FindPowerupEntry

```c
void *Pickup_FindPowerupEntry(s32 itemId);
```

No docblock yet.

### Pickup_FindAmmoEntry

```c
void *Pickup_FindAmmoEntry(s32 pickupId);
```

No docblock yet.

### Pickup_FindHealthEntry

```c
void *Pickup_FindHealthEntry(s32 pickupId);
```

No docblock yet.

### Pickup_FindSpecialEntry

```c
void *Pickup_FindSpecialEntry(s32 pickupId);
```

No docblock yet.

### Pickup_FindSingleEntry

```c
void *Pickup_FindSingleEntry(s32 pickupId);
```

No docblock yet.

### Pickup_FindTargetedEntry

```c
void *Pickup_FindTargetedEntry(s32 pickupId);
```

No docblock yet.

### Pickup_TryCollectActor

```c
void Pickup_TryCollectActor(void *actor, void *pickup);
```

No docblock yet.

### Pickup_ApplyAmmo

```c
s32 Pickup_ApplyAmmo(void *player, void *pickupEntry);
```

Apply an effect descriptor's optional setup, resource, sound, and callback.

### Pickup_ApplyHealth

```c
s32 Pickup_ApplyHealth(void *player, void *pickup);
```

Advance a timed effect and apply its optional resource, sound, and callback.

### Pickup_ApplyLifePoints

```c
s32 Pickup_ApplyLifePoints(void *player, void *pickup);
```

Apply an accumulating effect descriptor and its optional payloads.

### Pickup_ApplyPowerup

```c
s32 Pickup_ApplyPowerup(Player *player, PowerupIdEntry *pickup, LevelActor *effectActor);
```

Apply a scripted effect command and its optional sound callbacks.

### Pickup_ApplyAmmoBundle

```c
s32 Pickup_ApplyAmmoBundle(Player *player, AmmoBundleDefinition *ammoBundle);
```

Apply a three-channel effect descriptor and its optional payloads.

### Pickup_FindBonusEntry

```c
void *Pickup_FindBonusEntry(s32 bonusId);
```

No docblock yet.

### Pickup_ShowFeedback

```c
void Pickup_ShowFeedback(void *recipientActor, void *resource, s32 sound, s32 callback);
```

Apply optional resource, sound, and callback effects for an actor.

### Pickup_ToggleEffectAndFlash

```c
s32 Pickup_ToggleEffectAndFlash(Player *actorView);
```

No docblock yet.

### Pickup_HandleItemUpdate

```c
int Pickup_HandleItemUpdate(void);
```

Return the one status used by callers.

### Pickup_NoOp_de

```c
void Pickup_NoOp_de(void);
```

No docblock yet.

### Pickup_ClassifyMenuCode

```c
s32 Pickup_ClassifyMenuCode(s32 menuCode);
```

No docblock yet.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../Include/Ai/Weapon/weapon.md), [animationtriggerdefinition](../Include/Common/animationtriggerdefinition.md), [game_player_and_menu_state](../Include/Common/game_player_and_menu_state.md), [pickup_applyspecialpickup_symbols](../Include/Pickup/pickup_applyspecialpickup_symbols.md), [pickup_definitions](../Include/Pickup/pickup_definitions.md), [pickup_trailing_text](../Include/Pickup/pickup_trailing_text.md), [Source/Engine/session](Engine/session.md)
- Used By: none
- Related Blobs: none
