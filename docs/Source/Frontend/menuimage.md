<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_image.md) | [Up](../../Home.md) | [Next](model.md)

# menuimage

Source: `Include/Frontend/menuimage.h`, `Source/Frontend/menuimage.c`

## Data

### struct MenuImageState

```c
struct MenuImageState
```

No docblock yet.

## Functions

### Frontend_InitMenuImage

```c
void Frontend_InitMenuImage(s32 *record, s32 first, s32 second, s32 third, s32 fourth);
```

No docblock yet.

### Frontend_StartMenuImageTransition

```c
void Frontend_StartMenuImageTransition(s32 *record);
```

No docblock yet.

### Frontend_AdvanceMenuImageTransition

```c
void Frontend_AdvanceMenuImageTransition(s32 *record);
```

No docblock yet.

### Frontend_GetMenuImageFrame

```c
s32 Frontend_GetMenuImageFrame(s32 *record);
```

No docblock yet.

### Frontend_IsMenuImageTransitionComplete

```c
s32 Frontend_IsMenuImageTransitionComplete(s32 *record);
```

No docblock yet.

### Frontend_SetMenuImageResource

```c
void Frontend_SetMenuImageResource(s32 *record, s32 value);
```

No docblock yet.

### Frontend_SetMenuImageColor

```c
void Frontend_SetMenuImageColor(s32 *record, s32 first, s32 second, s32 third);
```

No docblock yet.

### Frontend_GetMenuImageState

```c
s32 Frontend_GetMenuImageState(s32 *record);
```

No docblock yet.

---

## Related

- Uses: [results_player_panels](../../Include/Frontend/results_player_panels.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: [Source/Achieve/results](../Achieve/results.md), [Source/Frontend/game](game.md), [match_options](match_options.md), [menu_image](menu_image.md), [resident](resident.md), [Source/Frontend/results](results.md), [timed](timed.md), [optiontransition](../Menu/optiontransition.md), [match_reason](../Ui/Tsmos/Screens/match_reason.md), [scenariosetupscreen](../Ui/Tsmos/Screens/scenariosetupscreen.md), [Source/menu](../menu.md), [options](../options.md)
- Related Blobs: none
