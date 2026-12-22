<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../tsmos_updatefrontend.md) | [Up](../../../../Home.md) | [Next](pakinterfacescreen.md)

# match_reason

Source: `Source/Ui/Tsmos/Screens/match_reason.c`

## Data

None.

## Functions

### Frontend_InitMatchResultsMenu

```c
void Frontend_InitMatchResultsMenu(void);
```

No docblock yet.

### Frontend_ContinueCupOrOpenResults

```c
void Frontend_ContinueCupOrOpenResults(void);
```

No docblock yet.

### Frontend_OpenControllerModeResults

```c
void Frontend_OpenControllerModeResults(void);
```

No docblock yet.

### Frontend_GetMatchEndReason

```c
s32 Frontend_GetMatchEndReason(void);
```

Returns why the current match ended.

Returns: A MATCH_END_* reason, or the last standing flag when none applies.

Note: Retail bug: the score limit is tested before the Frag Tag tag limit and always passes for Frag Tag, so the tag limit reason is never reached and results rank by frags instead of tags.

### Frontend_AwardResultAchievements

```c
void Frontend_AwardResultAchievements(void);
```

No docblock yet.

### Frontend_AwardResultMilestones

```c
void Frontend_AwardResultMilestones(void);
```

No docblock yet.

### Frontend_DrawResultSelectionPreview

```c
void Frontend_DrawResultSelectionPreview(void);
```

No docblock yet.

### Frontend_ShowResultRankBadge

```c
void Frontend_ShowResultRankBadge(s32 player, s32 kind, unsigned short group);
```

No docblock yet.

### Frontend_HideResultBadgeGroup

```c
void Frontend_HideResultBadgeGroup(s32 screenAddress);
```

No docblock yet.

### Frontend_DestroyMatchResults

```c
s32 Frontend_DestroyMatchResults(void);
```

No docblock yet.

### Frontend_UpdateMatchResultsTransition

```c
s32 Frontend_UpdateMatchResultsTransition(void *window, void *eventKind, s32 event);
```

No docblock yet.

### Frontend_HandleResultsConfirmation

```c
s32 Frontend_HandleResultsConfirmation(s32 context);
```

No docblock yet.

---

## Related

- Uses: [Include/Achieve/achieve](../../../../Include/Achieve/achieve.md), [level_goal](../../../../Include/Common/level_goal.md), [statepair](../../../../Include/Common/statepair.md), [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [material_color_and_fog_views](../../../../Include/Render/material_color_and_fog_views.md), [menuimage](../../../Frontend/menuimage.md)
- Used By: none
- Related Blobs: none
