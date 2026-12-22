<!-- cakeunbake:generated, do not edit by hand -->

[Prev](curve.md) | [Up](../../Home.md) | [Next](early_math_literals.md)

# defs

Source: `Include/Engine/defs.h`, `Source/Engine/defs.c`

## Data

### struct LightNode

```c
struct LightNode
```

No docblock yet.

## Functions

### Defs_GetMemorySize

```c
u32 Defs_GetMemorySize(void);
```

No docblock yet.

### Defs_MoveMemory

```c
void Defs_MoveMemory(u8 *split, u8 *source, s32 byteCount);
```

No docblock yet.

### Defs_CompareMemory

```c
s32 Defs_CompareMemory(u8 *leftBytes, u8 *rightBytes, s32 byteCount);
```

No docblock yet.

### Defs_FindSortedValue

```c
s32 Defs_FindSortedValue(void *entries, s32 entryCount, s32 value);
```

No docblock yet.

### Defs_FindSortedGroupRange

```c
s32 Defs_FindSortedGroupRange(u32 *keys, s32 entryCount, u32 group, s32 *firstOut, s32 *last);
```

No docblock yet.

### Defs_GetBitArrayByteCount

```c
int Defs_GetBitArrayByteCount(int bitCount);
```

No docblock yet.

### Defs_TestBit

```c
s32 Defs_TestBit(void *bitArray, s32 index);
```

No docblock yet.

### Defs_SetBitValue

```c
void Defs_SetBitValue(u8 *bitArray, s32 index, s32 found);
```

No docblock yet.

### Defs_ToggleBit

```c
void Defs_ToggleBit(u8 *bytes, s32 index);
```

No docblock yet.

### Defs_CosineEase

```c
f32 Defs_CosineEase(f32 fraction);
```

No docblock yet.

### Defs_IsAddressInStaticRanges

```c
int Defs_IsAddressInStaticRanges(u32 callback);
```

Return whether an address lies within one of three recognized ranges.

### Defs_IsAddressInBufferRanges

```c
int Defs_IsAddressInBufferRanges(u32 address);
```

No docblock yet.

### Defs_IsAddressInCodeRanges

```c
int Defs_IsAddressInCodeRanges(u32 callback);
```

No docblock yet.

### Defs_NoOperation

```c
void Defs_NoOperation(void);
```

No docblock yet.

### Defs_FormatIntegerValue

```c
void Defs_FormatIntegerValue(char *buffer, const char *format, s32 value);
```

Formats one value into buffer.

### Defs_FormatSingleInteger

```c
void Defs_FormatSingleInteger(char *buffer, const char *format, s32 value);
```

Formats one value into buffer.

### Defs_FormatThreeIntegers

```c
void Defs_FormatThreeIntegers(char *buffer, const char *format, s32 first, s32 second, s32 third);
```

Formats three values into buffer.

### Defs_FormatFourIntegers

```c
void Defs_FormatFourIntegers(char *buffer, const char *format, s32 first, s32 second, s32 third, s32 fourth);
```

Formats four values into buffer.

### Defs_ReadResourceWord

```c
s32 Defs_ReadResourceWord(s32 byteOffset);
```

No docblock yet.

### Defs_SetupPointLights

```c
void Defs_SetupPointLights(struct GameplayCamera *camera);
```

No docblock yet.

### Defs_ToggleSavedFlag

```c
void Defs_ToggleSavedFlag(void);
```

No docblock yet.

---

## Related

- Uses: [gameplay_camera](../../Include/Common/gameplay_camera.md), [lightdata](../../Include/Common/lightdata.md), [objb](../../Include/Common/objb.md), [types](../../Include/types.md)
- Used By: [Source/Achieve/match](../Achieve/match.md), [Source/Achieve/results](../Achieve/results.md), [actor](../Ai/Nav/actor.md), [nav](../Ai/nav.md), [camera](../Camera/camera.md), [RAXPlayer](Audio/RAXPlayer.md), [audioworld](Audio/audioworld.md), [Source/Engine/Cache/cache](Cache/cache.md), [gobjinst](Instance/gobjinst.md), [vhandler](Virtual/vhandler.md), [particle](particle.md), [Source/Engine/scene](scene.md), [Source/Engine/session](session.md), [volume](volume.md), [focus](../Frontend/focus.md), [menu_choice](../Frontend/menu_choice.md), [Source/Menu/Items/game](../Menu/Items/game.md), [Source/Menu/Items/player](../Menu/Items/player.md), [playerstate](../Menu/Misc/playerstate.md), [button](../Menu/Pak/button.md), [note](../Menu/Pak/note.md), [profile](../Menu/Pak/profile.md), [snapshot](../Menu/Pak/snapshot.md), [timer](../Menu/Pak/timer.md), [character_unlocks](../Menu/character_unlocks.md), [Source/Menu/pak](../Menu/pak.md), [unlocklist](../Menu/unlocklist.md), [Source/Ovlgame/scene](../Ovlgame/scene.md), [scenariosetupscreen](../Ui/Tsmos/Screens/scenariosetupscreen.md), [Source/achieve](../achieve.md), [ai](../ai.md), [linkdata](../linkdata.md), [Source/menu](../menu.md), [options](../options.md)
- Related Blobs: none
