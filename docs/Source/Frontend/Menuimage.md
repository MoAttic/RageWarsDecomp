<!-- cakeunbake:generated, do not edit by hand -->

[Prev](MenuImage) | [Up](Home) | [Next](Model)

# Menuimage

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

- Uses: [ResultsPlayerPanels](ResultsPlayerPanels)
- Used By: [AchieveResults](AchieveResults), [FrontendGame](FrontendGame), [FrontendResults](FrontendResults), [MatchOptions](MatchOptions), [MatchReason](MatchReason), [Menu](Menu), [MenuImage](MenuImage), [Options](Options), [Optiontransition](Optiontransition), [Resident](Resident), [Scenariosetupscreen](Scenariosetupscreen), [Timed](Timed)
- Related Blobs: none
