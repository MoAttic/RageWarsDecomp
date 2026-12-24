<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Include/World/collision_records.md) | [Up](../Home.md) | [Next](ai.md)

# achieve

Source: `Source/achieve.c`

## Data

None.

## Functions

### Achieve_CountPlayerAchievements

```c
static inline s32 Achieve_CountPlayerAchievements(s32 index);
```

Counts the achievements a player has earned.

Parameters:

- `index`: Player profile index.

Returns: Number of set flags among the 50 achievements.

### Achieve_AwardCharacterCompletionUnlock

```c
s32 Achieve_AwardCharacterCompletionUnlock(s32 p);
```

Marks the character completion achievement of the current arena for a player and reports which one was newly earned.

Behavior:

- After a human win in mode 1 on stage 35 or later, the player's character slot sets its own completion flag once, and the three combo flags set when their three member flags are all held.

Parameters:

- `p`: Index of the player whose profile is updated.

Returns: The achievement index newly set, or -1 when nothing was earned.

### Achieve_UpdateUnlockTiers

```c
void Achieve_UpdateUnlockTiers(s32 index);
```

Raises the weapon tier flags of a player profile from the number of achievements it holds.

Behavior:

- Every two achievements raise one more weapon to tier 2, and from 28 achievements the same weapons rise to tier 3 in the same order.

Parameters:

- `index`: Index of the local player profile.

### Achieve_CopyPreset

```c
Preset *Achieve_CopyPreset(s32 key, s32 row, s32 column);
```

Copies one preset out of the level's preset table into a shared buffer.

Behavior:

- A caller gets a stable copy of the chosen preset, or nothing when the table is missing.

Parameters:

- `key`: Level data key of the preset table.
- `row`: Row of the table.
- `column`: Preset column inside the row.

Returns: The shared copy of the preset, or 0 when the level has no preset table.

### Achieve_MarkLevelPlayed

```c
void Achieve_MarkLevelPlayed(s32 slot);
```

Records the selected level as played in the profile table of the current game mode.

Behavior:

- The selected level's played bit is set for this profile under the current mode, and an unknown mode records nothing.

Parameters:

- `slot`: Index of the profile slot.

### Achieve_AwardMilestoneCompletion

```c
s32 Achieve_AwardMilestoneCompletion(s32 profileIndex);
```

Awards the milestone of the current stage once per profile.

Behavior:

- Stages 4, 9, 22 and 35 each own one milestone bit, and the first completion of one sets it and reports the award.

Parameters:

- `profileIndex`: Index of the profile slot.

Returns: 5052 when the milestone was newly completed, otherwise -1.

### Achieve_AwardAllMilestoneAchievement

```c
void Achieve_AwardAllMilestoneAchievement(s32 player, s32 *award);
```

Awards the all milestones achievement when a player holds every track flag.

Behavior:

- An enabled, unlocked player who has all four track flags and no achievement 49 yet gets it set and reported.

Parameters:

- `player`: Index of the player.
- `award`: Receives 49 when the achievement was newly granted.

### Achieve_CountEarnedAchievements

```c
s32 Achieve_CountEarnedAchievements(s32 index);
```

Counts the achievements a profile has earned.

Behavior:

- The result is how many of the fifty unlock flags of the profile are set.

Parameters:

- `index`: Index of the profile.

Returns: The number of set unlock flags among the fifty.

### Achieve_ApplyProfileWeaponUnlocks

```c
void Achieve_ApplyProfileWeaponUnlocks(struct Player *player);
```

Marks which of the player's weapon slots the profile has unlocked.

Behavior:

- Each of the eight model slots that holds an unlockable weapon the profile has the flag for is marked available with its slot index, unless the profile is locked.

Parameters:

- `player`: Player view with its profile and model.

---

## Related

- Uses: [Include/Achieve/achieve](../Include/Achieve/achieve.md), [preset_and_weapon_unlock_views](../Include/Achieve/preset_and_weapon_unlock_views.md)
- Used By: none
- Related Blobs: none
