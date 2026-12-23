<!-- cakeunbake:generated, do not edit by hand -->

[Prev](option.md) | [Up](../../../Home.md) | [Next](pool.md)

# player

Source: `Source/Menu/Items/player.c`

## Data

None.

## Functions

### Player_PartnerStatusZeroHookOne

```c
s32 Player_PartnerStatusZeroHookOne(void);
```

Placeholder partner status hook that does nothing.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Player_PartnerStatusZeroHookTwo

```c
s32 Player_PartnerStatusZeroHookTwo(void);
```

Placeholder partner status hook that does nothing.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Player_PartnerStatusZeroHookThree

```c
s32 Player_PartnerStatusZeroHookThree(void);
```

Placeholder partner status hook that does nothing.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Player_PartnerStatusZeroHookFour

```c
s32 Player_PartnerStatusZeroHookFour(void);
```

Placeholder partner status hook that does nothing.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Player_PartnerStatusZeroHookFive

```c
s32 Player_PartnerStatusZeroHookFive(void);
```

Placeholder partner status hook that does nothing.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Player_PartnerStatusZeroHookSix

```c
s32 Player_PartnerStatusZeroHookSix(void);
```

Placeholder partner status hook that does nothing.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Player_PartnerStatusZeroHookSeven

```c
s32 Player_PartnerStatusZeroHookSeven(void);
```

Placeholder partner status hook that does nothing.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Player_RestoreControlsOrCreateMenu

```c
s32 Player_RestoreControlsOrCreateMenu(void *first, void *second, void *third);
```

Ends the pause state and either rebuilds the menu or gives control back to the game.

Behavior:

- Restores music gain and resumes the voice pool, then creates the menu when a controller return is pending and otherwise restores the controller setup.

Parameters:

- `first`: menu argument passed on when a menu is rebuilt.
- `second`: menu argument passed on when a menu is rebuilt.
- `third`: menu argument passed on when a menu is rebuilt.

Returns: one.

### Player_FormatPlayerPartnerStatus

```c
s32 Player_FormatPlayerPartnerStatus(PartnerStatusItem *item, PartnerStatusMenuContext *owner);
```

Writes the partner status line of a player into a menu field.

Behavior:

- Picks one message for a player who is their own partner, a status message that names the partner when there is one, and a status message without a name when there is none.

Parameters:

- `item`: row whose text is written.
- `owner`: menu context that holds the player.

Returns: zero.

### Bound_ReadBoundValue

```c
f32 Bound_ReadBoundValue(MenuBindingItemView *item);
```

Reads the value that a menu row is bound to.

Behavior:

- Reads the storage of the binding as its declared scalar type and converts it to a float. An unknown type reads as zero.

Parameters:

- `item`: bound row.

Returns: the value as a float.

### Bound_WriteBoundValue

```c
void Bound_WriteBoundValue(MenuBindingItemView *item,float value);
```

Writes a number into the storage that a menu row is bound to.

Behavior:

- Converts the float to the declared scalar type of the binding and stores it there. An unknown type stores nothing.

Parameters:

- `item`: bound row.
- `value`: value to store.

### Bound_DrawActorWithMenuLighting

```c
void Bound_DrawActorWithMenuLighting(void *first, void *second, void *third);
```

Draws a masked actor model with the default menu lighting.

Behavior:

- Draws the model lit by the default particle lighting table.

Parameters:

- `first`: draw argument passed on.
- `second`: draw argument passed on.
- `third`: draw argument passed on.

### Bound_DrawActorWithRedMenuEffect

```c
void Bound_DrawActorWithRedMenuEffect(ObjectItemsDrawActorWithRedMenuEffect *object, void *context, void *lookup);
```

Draws an actor model with a red tint for the menu.

Behavior:

- Fills the model with red at half the menu alpha for this draw only, and turns the fill off again afterward.

Parameters:

- `object`: actor to draw.
- `context`: draw context.
- `lookup`: draw lookup table.

### Player_OpenPlayerDialog

```c
s32 Player_OpenPlayerDialog(void *entry, struct MenuItemOwnerLinkView *holder);
```

Opens the player dialog for the player that a row belongs to.

Behavior:

- Finds the player index, clears the timer flag, and opens the dialog for that player.

Parameters:

- `entry`: menu entry, not used.
- `holder`: row holder that links the player.

Returns: one.

### Player_SetNestedItemFlag

```c
s32 Player_SetNestedItemFlag(void *entry, struct NestedPlayerMenuFlagContext *root);
```

Sets the flag of a nested menu item.

Behavior:

- Turns on the flag of the innermost item.

Parameters:

- `entry`: menu entry, not used.
- `root`: menu context that reaches the item.

Returns: one.

### Player_RespawnItemPlayer

```c
s32 Player_RespawnItemPlayer(void *entry, PlayerRespawnMenuContext *menuState);
```

Respawns the player from the respawn menu row.

Behavior:

- Places the player back into the round.

Parameters:

- `entry`: menu entry, not used.
- `menuState`: menu state that holds the player.

Returns: one.

### Player_DrawPulsingMenuSprite

```c
void Player_DrawPulsingMenuSprite(MenuBuildEntry *spriteState, CaptionEntry *caption, s32 unusedEventKind, MenuStyle *menuStyle);
```

Draws a menu sprite that fades in and out.

Behavior:

- Advances the pulse each call and draws the sprite centered on the caption, lower on the screen in the taller video modes.

Parameters:

- `spriteState`: sprite entry that keeps the pulse phase.
- `caption`: caption that places the sprite.
- `unusedEventKind`: event kind, not used.
- `menuStyle`: menu style that supplies alpha and fade.

### Player_ResumePlayerFromMenu

```c
int Player_ResumePlayerFromMenu(int entry, PlayerMenuResumeContext *player);
```

Returns a player to the game from the pause menu.

Behavior:

- Joins frag tag when the player's team asks for it, then either resets the match controller state or clears the player's waiting flag.

Parameters:

- `entry`: menu entry, not used.
- `player`: menu context that holds the player.

Returns: one.

### Player_UpdatePlayerRespawnDelay

```c
s32 Player_UpdatePlayerRespawnDelay(PlayerRespawnMenuContext *menuState);
```

Counts the respawn delay of an idle player.

Behavior:

- Counts frames while a human player is inactive and places them back in the round after 76 frames.

Parameters:

- `menuState`: menu state that holds the player.

Returns: one when the player respawns or the round is under way, otherwise zero.

### Player_SelectFragTagLabel

```c
s32 Player_SelectFragTagLabel(struct PakActionLabelView *field);
```

Shows the frag tag label.

Behavior:

- Sets the field to the on or off label that matches the frag tag mode.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Player_FormatPlayerResultScore

```c
s32 Player_FormatPlayerResultScore(LayeredText *field, struct MenuRules *holder);
```

Writes the result score of a player into a menu field.

Behavior:

- Formats the score into the last four characters of the field text in the selected language.

Parameters:

- `field`: text field to fill.
- `holder`: row holder that names the player.

Returns: zero.

### Player_FormatPlayerRewardScore

```c
s32 Player_FormatPlayerRewardScore(LayeredText *field, struct MenuRules *holder);
```

Writes the reward score of a player into a menu field.

Behavior:

- Formats the score into the last four characters of the field text in the selected language.

Parameters:

- `field`: text field to fill.
- `holder`: row holder that names the player.

Returns: zero.

### Player_FormatPlayerRewardScore

```c
s32 Player_FormatPlayerRewardScore(LayeredText *field, struct Holder *holder);
```

Writes the reward score of a player into a menu field.

Behavior:

- Formats the score into the last four characters of the field text.

Parameters:

- `field`: text field to fill.
- `holder`: row holder that names the player.

Returns: zero.

### Player_FormatPlayerResultHalfword

```c
s32 Player_FormatPlayerResultHalfword(LayeredText *field, struct MenuRules *holder);
```

Writes a second result value of a player into a menu field.

Behavior:

- Formats the value into the last four characters of the field text.

Parameters:

- `field`: text field to fill.
- `holder`: row holder that names the player.

Returns: zero.

### Player_FormatPlayerFirstHalfword

```c
s32 Player_FormatPlayerFirstHalfword(Shared_DebugWidget *field, Shared_MenuHandle *holder);
```

Writes the suicide total of a player into a menu field.

Behavior:

- Formats the total, padded to four digits, into the last four characters of the field text.

Parameters:

- `field`: text field to fill.
- `holder`: row holder that names the player.

Returns: zero.

### Player_MenuFlagsNoOp

```c
void Player_MenuFlagsNoOp(void);
```

Placeholder menu flags hook that does nothing.

Behavior:

- Returns at once and changes nothing.

### Player_SetFragTagItemFlag

```c
void Player_SetFragTagItemFlag(struct MenuPromptKindView *record);
```

Shows or hides the item that depends on frag tag mode.

Behavior:

- Makes the item selectable while frag tag is on and not selectable while it is off.

Parameters:

- `record`: prompt record that points at the item.

### Player_ConfigurePlayerMenuFlags

```c
void Player_ConfigurePlayerMenuFlags(PlayerMenuFlagContext *object);
```

Sets the display flags of the player menu widgets.

Behavior:

- Marks the parent as changed, switches the widget groups on or off for the menu, and shows the frag tag group only while frag tag is on.

Parameters:

- `object`: menu context that holds the widgets.

### Player_ConfigureAndProbeControllerPak

```c
void Player_ConfigureAndProbeControllerPak(ControllerPakMenuContext *menuContext);
```

Sets up the controller pak menu widgets and probes the pak of the player.

Behavior:

- Sets the widget groups for the pak menu, clears pending pak messages, enables the controller pak of the player and starts a status probe on it.

Parameters:

- `menuContext`: menu context that holds the widgets and the player.

### Player_ConfigureControllerPakMenu

```c
void Player_ConfigureControllerPakMenu(ControllerPakMenuContext *menuContext);
```

Sets up the controller pak menu widgets for a player.

Behavior:

- Enables the controller pak of the player and sets the widget groups for the pak menu.

Parameters:

- `menuContext`: menu context that holds the widgets and the player.

---

## Related

- Uses: [pak_preview_selection](../../../Include/Common/pak_preview_selection.md), [game_and_player_options](../../../Include/Menu/Items/game_and_player_options.md), [Include/Menu/Items/player_layouts](../../../Include/Menu/Items/player_layouts.md), [pak_menu_entries](../../../Include/Menu/Pak/pak_menu_entries.md), [bound](../../../Include/Menu/bound.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [menu_event_handlers](../../../Include/Menu/menu_event_handlers.md), [pak_action_prompt](../../../Include/Menu/pak_action_prompt.md), [menu_handlesessionoptionpage](../../../Include/Ovlgame/menu_handlesessionoptionpage.md), [material_color_and_fog_views](../../../Include/Render/material_color_and_fog_views.md), [defs](../../Engine/defs.md)
- Used By: none
- Related Blobs: none
