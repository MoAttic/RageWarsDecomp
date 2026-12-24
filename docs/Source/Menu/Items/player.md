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

Constant-zero hook placed among the partner status functions.

Behavior:

- Returns 0. Reads and writes no state.

Returns: Always 0.

### Player_PartnerStatusZeroHookTwo

```c
s32 Player_PartnerStatusZeroHookTwo(void);
```

Constant-zero hook placed among the partner status functions.

Behavior:

- Returns 0. Reads and writes no state.

Returns: Always 0.

### Player_PartnerStatusZeroHookThree

```c
s32 Player_PartnerStatusZeroHookThree(void);
```

Constant-zero hook placed among the partner status functions.

Behavior:

- Returns 0. Reads and writes no state.

Returns: Always 0.

### Player_PartnerStatusZeroHookFour

```c
s32 Player_PartnerStatusZeroHookFour(void);
```

Constant-zero hook placed among the partner status functions.

Behavior:

- Returns 0. Reads and writes no state.

Returns: Always 0.

### Player_PartnerStatusZeroHookFive

```c
s32 Player_PartnerStatusZeroHookFive(void);
```

Constant-zero hook placed among the partner status functions.

Behavior:

- Returns 0. Reads and writes no state.

Returns: Always 0.

### Player_PartnerStatusZeroHookSix

```c
s32 Player_PartnerStatusZeroHookSix(void);
```

Constant-zero hook placed among the partner status functions.

Behavior:

- Returns 0. Reads and writes no state.

Returns: Always 0.

### Player_PartnerStatusZeroHookSeven

```c
s32 Player_PartnerStatusZeroHookSeven(void);
```

Constant-zero hook placed among the partner status functions.

Behavior:

- Returns 0. Reads and writes no state.

Returns: Always 0.

### Player_RestoreControlsOrCreateMenu

```c
s32 Player_RestoreControlsOrCreateMenu(void *first, void *second, void *third);
```

Ends the audio pause state, then either creates the pending menu or restores the saved controller setup.

Behavior:

- Disables the music gain override and resumes the global sound voice pool. When g_controllerReturnPending is nonzero it calls Menu_TryCreateMenu, otherwise Control_RestoreControllerSetup.

Parameters:

- `first`: Not used by the menu creation it is forwarded to.
- `second`: Creation parameters (struct MenuCreationParameters *) for the new menu; read only when g_controllerReturnPending is nonzero.
- `third`: Message list (struct MessageList *) that will own the new menu; read only when g_controllerReturnPending is nonzero.

Returns: Always 1, even when menu creation fails.

### Player_FormatPlayerPartnerStatus

```c
s32 Player_FormatPlayerPartnerStatus(PartnerStatusItem *item, PartnerStatusMenuContext *owner);
```

Writes a player's partner status line into a menu row, naming the partner when there is one.

Behavior:

- Overwrites the text through Libc_FormatString: message 0 when the player is its own partner, messages 1 to 7 with the partner's profile name when it has another partner, messages 8 to 14 with no name when it has none. The message within a group follows partnerStatus 0 to 6.

Parameters:

- `item`: Row whose field text receives the line; the EU builds pick the string by g_languageIndex. The buffer MUST hold the formatted message.
- `owner`: Menu context whose player field MUST point at a live player.

Returns: Always 0.

Note: A partnerStatus outside 0 to 6 leaves the text unchanged, except in the own-partner case. No output length is checked.

### Bound_ReadBoundValue

```c
f32 Bound_ReadBoundValue(MenuBuildEntry *item);
```

Reads the scalar a menu row is bound to and returns it as a float.

Behavior:

- Calls the binding's storage callback to obtain the address, then reads it. Writes nothing itself.

Parameters:

- `item`: Row whose binding is read; binding and its storage callback MUST be valid.

Returns: The stored value converted to float for binding types 0 (f32), 1, 2 and 5 (s32), 3 (s8), 4 (s16), 6 (u8), 7 (u16) and 8 (u32); 0.0f for any other type.

### Bound_WriteBoundValue

```c
void Bound_WriteBoundValue(MenuBuildEntry *item,float value);
```

Stores a float into the scalar a menu row is bound to, converted to the bound type.

Behavior:

- Calls the binding's storage callback and writes through the returned address using the binding type (0 f32; 1, 2, 5 s32; 3 s8; 4 s16; 6 u8; 7 u16; 8 u32). Other types write nothing.

Parameters:

- `item`: Row whose binding is written; binding and its storage callback MUST be valid.
- `value`: Value to store; integer types receive it converted to an integer.

Note: No range check is made before narrowing the value.

### Bound_DrawActorWithMenuLighting

```c
void Bound_DrawActorWithMenuLighting(void *first, void *second, void *third);
```

Draws a masked actor model lit by the default menu lighting block.

Behavior:

- Calls Gobjinst_DrawMaskedModelWithLighting with g_defaultParticleLighting, which is copied into the actor's current lighting slot before the model is drawn.

Parameters:

- `first`: Actor to draw.
- `second`: Shadow context, forwarded and not used by the draw routine.
- `third`: Draw settings, forwarded.

### Bound_DrawActorWithRedMenuEffect

```c
void Bound_DrawActorWithRedMenuEffect(ObjectItemsDrawActorWithRedMenuEffect *object, void *context, void *lookup);
```

Draws an actor model with a red fill at half the menu tint alpha, for this draw only.

Behavior:

- Sets g_menuModelFillEnabled to 3, copies g_defaultParticleLighting into the actor, sets g_menuModelFillColor to red 255, green and blue 0, alpha g_menuTintAlpha / 2 and element 4 to 0, draws, then clears g_menuModelFillEnabled. The color values stay set.

Parameters:

- `object`: Actor to draw; its view entry at g_lightingBufferIndex is overwritten.
- `context`: Draw context, forwarded.
- `lookup`: Draw lookup table, forwarded.

### Player_OpenPlayerDialog

```c
s32 Player_OpenPlayerDialog(void *entry, struct MenuBuildEntry *holder);
```

Menu handler that opens the player dialog for the player linked to a row.

Behavior:

- Clears the pending player message flag and opens g_playerMenuDialogRomResource on the dialog owner list inside g_playerViewRenderContext, with that player and its menu controller value.

Parameters:

- `entry`: Not used.
- `holder`: Row holder whose player field MUST point at a live player.

Returns: Always 1.

Note: The player index computed by Player_GetPlayerIndex is discarded.

### Player_SetNestedItemFlag

```c
s32 Player_SetNestedItemFlag(void *entry, struct NestedPlayerMenuFlagContext *root);
```

Menu handler that raises the flag of the item reached through the context's middle record.

Behavior:

- Sets root->middle->leaf->flag to 1.

Parameters:

- `entry`: Not used.
- `root`: Context whose middle and leaf pointers MUST be valid.

Returns: Always 1.

### Player_RespawnItemPlayer

```c
s32 Player_RespawnItemPlayer(void *entry, PlayerRespawnMenuContext *menuState);
```

Menu handler that puts the row's player back into the round.

Behavior:

- Calls Player_PlacePlayerForRound, which resets and spawns the player.

Parameters:

- `entry`: Not used.
- `menuState`: Menu context whose actor field MUST point at a live player.

Returns: Always 1.

### Player_DrawPulsingMenuSprite

```c
void Player_DrawPulsingMenuSprite(MenuBuildEntry *spriteState, CaptionEntry *caption, s32 unusedEventKind, MenuStyle *menuStyle);
```

Row draw callback that draws a sprite whose alpha pulses as a triangle wave, placed relative to a caption.

Behavior:

- Advances the phase by 20 modulo 512, sets sprite mode with alpha from the wave times alpha and fade, and draws the sprite at caption->x minus 8 times half the caption width. It sits 45 units below caption->y in video mode index 0 and 80 units below in other modes.

Parameters:

- `spriteState`: Row holding the sprite resource; its selection field is the pulse phase in 0 to 511.
- `caption`: Caption giving position, width and scale.
- `unusedEventKind`: Not used.
- `menuStyle`: Supplies the alpha and fade multipliers.

### Player_ResumePlayerFromMenu

```c
int Player_ResumePlayerFromMenu(int entry, PlayerMenuResumeContext *player);
```

Menu handler that returns a player from the pause menu, or resets the match when the session option mode asks.

Behavior:

- When frag tag is on and the actor's info has fragTagEnabled equal to 1, sets m_FragTagMode to 1. Then, if g_sessionOptionResetMode is 1, resets the match controller state of g_gameSession; otherwise clears the actor's waiting flag.

Parameters:

- `entry`: Not used.
- `player`: Menu context whose actor and actor info MUST be valid.

Returns: Always 1.

### Player_UpdatePlayerRespawnDelay

```c
s32 Player_UpdatePlayerRespawnDelay(PlayerRespawnMenuContext *menuState);
```

Counts frames for an inactive human player and respawns it once the delay has run out.

Behavior:

- For a human player with zero health, increments respawnDelayFrames and, from 76 on, calls Player_PlacePlayerForRound.

Parameters:

- `menuState`: Menu context whose actor field MUST point at a live player.

Returns: 1 when the player was placed this call; otherwise 1 if the round, elapsed or state counter is nonzero, else 0.

Note: This function does not reset respawnDelayFrames.

### Player_SelectFragTagLabel

```c
s32 Player_SelectFragTagLabel(struct MenuBuildEntry *field);
```

Points a row at the frag tag on or off label.

Behavior:

- Sets field->text to the on label when m_bFragTagOn is nonzero, else the off label.

Parameters:

- `field`: Row whose text pointer is replaced.

Returns: Always 0.

### Player_FormatPlayerResultScore

```c
s32 Player_FormatPlayerResultScore(LayeredText *field, struct MenuRules *holder);
```

Writes a player's result score into the last four characters of a row's text (EU builds).

Behavior:

- Finds the player index and formats that player's result score with g_playerMenuValueFormat, in place.

Parameters:

- `field`: Row whose text for the current language receives the digits; the line MUST be at least 4 characters.
- `holder`: Row holder whose locked field is the address of the player.

Returns: Always 0.

Note: Neither the player index nor the line length is checked.

### Player_FormatPlayerRewardScore

```c
s32 Player_FormatPlayerRewardScore(LayeredText *field, struct MenuRules *holder);
```

Writes a player's reward score into the last four characters of a row's text (EU builds).

Behavior:

- Finds the player index and formats that player's reward score with g_playerMenuValueFormat, in place.

Parameters:

- `field`: Row whose text for the current language receives the digits; the line MUST be at least 4 characters.
- `holder`: Row holder whose locked field is the address of the player.

Returns: Always 0.

Note: Neither the player index nor the line length is checked.

### Player_FormatPlayerRewardScore

```c
s32 Player_FormatPlayerRewardScore(LayeredText *field, struct Holder *holder);
```

Writes a player's reward score into the last four characters of a row's text.

Behavior:

- Finds the player index and formats that player's score with g_fmtDecPadLong, in place.

Parameters:

- `field`: Row whose text receives the digits; the line MUST be at least 4 characters.
- `holder`: Row holder whose owner field is the address of the player.

Returns: Always 0.

Note: Neither the player index nor the line length is checked.

### Player_FormatPlayerResultHalfword

```c
s32 Player_FormatPlayerResultHalfword(LayeredText *field, struct MenuRules *holder);
```

Writes the settings value at record offset 2 for a player into the last four characters of a row's text.

Behavior:

- Finds the player index and formats that player's halfword, in place, zero padded to four digits.

Parameters:

- `field`: Row whose text receives the digits, per language on EU builds; the line MUST be at least 4 characters.
- `holder`: Row holder whose locked field is the address of the player.

Returns: Always 0.

Note: Neither the player index nor the line length is checked.

### Player_FormatPlayerFirstHalfword

```c
s32 Player_FormatPlayerFirstHalfword(Shared_DebugWidget *field, Shared_MenuHandle *holder);
```

Writes a player's suicide total into the last four characters of a row's text.

Behavior:

- Finds the player index and formats that player's totalSuicide value, in place, zero padded to four digits.

Parameters:

- `field`: Widget whose inner text receives the digits, per language on EU builds; the line MUST be at least 4 characters.
- `holder`: Menu handle whose owner is the address of the player.

Returns: Always 0.

Note: Neither the player index nor the line length is checked.

### Player_MenuFlagsNoOp

```c
void Player_MenuFlagsNoOp(void);
```

Empty menu flags hook.

Behavior:

- Does nothing.

### Player_SetFragTagItemFlag

```c
void Player_SetFragTagItemFlag(struct MenuBuildState *record);
```

Lights or dims menu entry 7 according to whether frag tag is on.

Behavior:

- Sets flag bit 0x01000000 of entry 7 when m_bFragTagOn is nonzero and clears it otherwise. The text of an unselected entry without that bit is drawn dimmed.

Parameters:

- `record`: Menu whose entries array MUST have at least 8 elements.

### Player_ConfigurePlayerMenuFlags

```c
void Player_ConfigurePlayerMenuFlags(PlayerMenuFlagContext *object);
```

Sets which player menu entries are drawn and which are dimmed.

Behavior:

- Marks object->parent (when not null) as player state dirty. Flag 0x00800000 draws an entry and 0x01000000 keeps it lit: entry 11 gets drawn but dimmed, entry 2 drawn and lit, entries 13 to 15 lose both, and entry 7 is lit only while frag tag is on.

Parameters:

- `object`: Menu context; its actor array is the menu entry list and MUST cover index 15.

### Player_ConfigureAndProbeControllerPak

```c
void Player_ConfigureAndProbeControllerPak(ControllerPakMenuContext *menuContext);
```

Sets up the controller pak menu entries, then enables and probes the pak of the selecting player.

Behavior:

- Draws and lights entries 14 and 15, removes entries 11, 2 and 13, lights entry 7 only with frag tag on, clears g_pakUseScannedChannel and g_pakPlayerMessagePending, enables the pak for the player index (0 without a player) and calls Note_ProbeStatus on it.

Parameters:

- `menuContext`: Menu context; actor MUST cover entry 15, playerAddress is 0 or the address of a player in g_playerViewRenderContext.

Note: The player index is used as the controller port number without a range check.

### Player_ConfigureControllerPakMenu

```c
void Player_ConfigureControllerPakMenu(ControllerPakMenuContext *menuContext);
```

Enables the selecting player's controller pak and sets up the controller pak menu entries, without probing.

Behavior:

- Clears g_pakPlayerMessagePending, enables the pak for the player index (0 without a player), draws and lights entries 14 and 15, removes entries 11, 2 and 13, and lights entry 7 only with frag tag on.

Parameters:

- `menuContext`: Menu context; actor MUST cover entry 15, playerAddress is 0 or the address of a player in g_playerViewRenderContext.

Note: The player index is used as the controller port number without a range check.

---

## Related

- Uses: [osviscale](../../../Include/Common/osviscale.md), [game_and_player_options](../../../Include/Menu/Items/game_and_player_options.md), [Include/Menu/Items/player_layouts](../../../Include/Menu/Items/player_layouts.md), [pak_menu_entries](../../../Include/Menu/Pak/pak_menu_entries.md), [bound](../../../Include/Menu/bound.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [pak_records](../../../Include/Menu/pak_records.md), [menu_handlesessionoptionpage](../../../Include/Ovlgame/menu_handlesessionoptionpage.md), [material_color_and_fog_views](../../../Include/Render/material_color_and_fog_views.md)
- Used By: none
- Related Blobs: none
