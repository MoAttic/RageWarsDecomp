#include "Menu/Items/game_and_player_options.h"
#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Engine/Audio/T2SoundElement.h"
#include "../../../Sdk/Include/Audio/sprintf.H"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Ai/player.h"
#include "Menu/player_status_text.h"
#include "Menu/bound.h"
#include "Render/material_color_and_fog_views.h"
#include "Gobjinst/gobjinst_buildactortransform.h"
#include "Gobjinst/player_drawtintedplayer_data.h"
#include "Menu/Pak/timer_cancelpendingoperation.h"
#include "Gfx/Text/onscreen_drawscaledmaskedtilegrid.h"
#include "Ovlgame/match.h"
#include "Render/playerai_toggleforcemarker.h"
#include "Engine/defs.h"
#include "Menu/menu_createmenufromparameters.h"
#include "Common/player_getplayerindex.h"
#include "Control/control.h"
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#include "Menu/Items/game_and_player_options.h"
#endif
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#include "Menu/Items/game_and_player_options.h"
#endif
#include "Common/pak_preview_selection.h"
#include "../../../Sdk/Include/Pfs/PLAYER_CONFIGUREANDPROBECONTROLLERPAK.H"
#include "Menu/menu_event_handlers.h"
#include "Menu/Pak/pak_menu_entries.h"
#include "Menu/pak_records.h"
#include "Ovlgame/menu_handlesessionoptionpage.h"

/* Returns zero. Nothing in the cartridge image calls it or stores its address as a word, so it is
   either reached through a pointer built at run time or never used. */
/**
 * Constant-zero hook placed among the partner status functions.
 * @return Always 0.
 * @behavior Returns 0. Reads and writes no state.
 */
s32 Player_PartnerStatusZeroHookOne(void) {
    return 0;
}

/* Returns zero. Nothing in the cartridge image calls it or stores its address as a word, so it is
   either reached through a pointer built at run time or never used. */
/**
 * Constant-zero hook placed among the partner status functions.
 * @return Always 0.
 * @behavior Returns 0. Reads and writes no state.
 */
s32 Player_PartnerStatusZeroHookTwo(void) {
    return 0;
}

/* Returns zero. Nothing in the cartridge image calls it or stores its address as a word, so it is
   either reached through a pointer built at run time or never used. */
/**
 * Constant-zero hook placed among the partner status functions.
 * @return Always 0.
 * @behavior Returns 0. Reads and writes no state.
 */
s32 Player_PartnerStatusZeroHookThree(void) {
    return 0;
}

/* Returns zero. Nothing in the cartridge image calls it or stores its address as a word, so it is
   either reached through a pointer built at run time or never used. */
/**
 * Constant-zero hook placed among the partner status functions.
 * @return Always 0.
 * @behavior Returns 0. Reads and writes no state.
 */
s32 Player_PartnerStatusZeroHookFour(void) {
    return 0;
}

/* Returns zero. Nothing in the cartridge image calls it or stores its address as a word, so it is
   either reached through a pointer built at run time or never used. */
/**
 * Constant-zero hook placed among the partner status functions.
 * @return Always 0.
 * @behavior Returns 0. Reads and writes no state.
 */
s32 Player_PartnerStatusZeroHookFive(void) {
    return 0;
}

/* Returns zero. Nothing in the cartridge image calls it or stores its address as a word, so it is
   either reached through a pointer built at run time or never used. */
/**
 * Constant-zero hook placed among the partner status functions.
 * @return Always 0.
 * @behavior Returns 0. Reads and writes no state.
 */
s32 Player_PartnerStatusZeroHookSix(void) {
    return 0;
}

/* Returns zero. Nothing in the cartridge image calls it or stores its address as a word, so it is
   either reached through a pointer built at run time or never used. */
/**
 * Constant-zero hook placed among the partner status functions.
 * @return Always 0.
 * @behavior Returns 0. Reads and writes no state.
 */
s32 Player_PartnerStatusZeroHookSeven(void) {
    return 0;
}

struct SoundVoicePool;

/**
 * Ends the audio pause state, then either creates the pending menu or restores the saved controller setup.
 * @param first Not used by the menu creation it is forwarded to.
 * @param second Creation parameters (struct MenuCreationParameters *) for the new menu; read only when
 * g_controllerReturnPending is nonzero.
 * @param third Message list (struct MessageList *) that will own the new menu; read only when
 * g_controllerReturnPending is nonzero.
 * @return Always 1, even when menu creation fails.
 * @behavior Disables the music gain override and resumes the global sound voice pool. When
 * g_controllerReturnPending is nonzero it calls Menu_TryCreateMenu, otherwise Control_RestoreControllerSetup.
 */
s32 Player_RestoreControlsOrCreateMenu(void *first, void *second, void *third) {
    SoundElement_DisableMusicGainOverride();
    SoundVoicePool_Resume(SoundVoicePool_GetGlobalState());
    if (g_controllerReturnPending == 0) {
        Control_RestoreControllerSetup();
        return 1;
    }
    Menu_TryCreateMenu(first, second, third);
    return 1;
}


#include "Menu/Items/player_layouts.h"



/**
 * Writes a player's partner status line into a menu row, naming the partner when there is one.
 * @param item Row whose field text receives the line; the EU builds pick the string by g_languageIndex. The buffer
 * MUST hold the formatted message.
 * @param owner Menu context whose player field MUST point at a live player.
 * @return Always 0.
 * @behavior Overwrites the text through Libc_FormatString: message 0 when the player is its own partner, messages 1
 * to 7 with the partner's profile name when it has another partner, messages 8 to 14 with no name when it has none.
 * The message within a group follows partnerStatus 0 to 6.
 * @note A partnerStatus outside 0 to 6 leaves the text unchanged, except in the own-partner case. No output length
 * is checked.
 */
s32 Player_FormatPlayerPartnerStatus(PartnerStatusItem *item, PartnerStatusMenuContext *owner) {
    Player *player = owner->player;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    char *text = item->field->text[g_languageIndex];
#else
    char *text = *item->field->text;
#endif
    if (player->partner == player) {
        Libc_FormatString(text, playerStatusText(0));
    } else if (player->partner != 0) {
        switch (player->partnerStatus) {
        case 0: Libc_FormatString(text, playerStatusText(1), &((Shared_PlayerSettingsRecord *)player->partner->profile)->name); break;
        case 1: Libc_FormatString(text, playerStatusText(2), &((Shared_PlayerSettingsRecord *)player->partner->profile)->name); break;
        case 2: Libc_FormatString(text, playerStatusText(3), &((Shared_PlayerSettingsRecord *)player->partner->profile)->name); break;
        case 3: Libc_FormatString(text, playerStatusText(4), &((Shared_PlayerSettingsRecord *)player->partner->profile)->name); break;
        case 4: Libc_FormatString(text, playerStatusText(5), &((Shared_PlayerSettingsRecord *)player->partner->profile)->name); break;
        case 5: Libc_FormatString(text, playerStatusText(6), &((Shared_PlayerSettingsRecord *)player->partner->profile)->name); break;
        case 6: Libc_FormatString(text, playerStatusText(7), &((Shared_PlayerSettingsRecord *)player->partner->profile)->name); break;
        }
    } else {
        switch (player->partnerStatus) {
        case 0: Libc_FormatString(text, playerStatusText(8)); break;
        case 1: Libc_FormatString(text, playerStatusText(9)); break;
        case 2: Libc_FormatString(text, playerStatusText(10)); break;
        case 3: Libc_FormatString(text, playerStatusText(11)); break;
        case 4: Libc_FormatString(text, playerStatusText(12)); break;
        case 5: Libc_FormatString(text, playerStatusText(13)); break;
        case 6: Libc_FormatString(text, playerStatusText(14)); break;
        }
    }
    return 0;
}

#if defined(VERSION_DE)
const float k_ItemsHalfWords[1] = {
    0.5f,
};
#endif

#if defined(VERSION_DE)
char k_ItemsEncodedBytes[8] =
    "  %02d\000\000";
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU)
const char g_playerMenuValueFormat[8] =
    "%04d\000\000\000\000";
#endif
#if defined(VERSION_EU_X)
const char g_playerMenuValueFormat[5] =
    "%04d";
#endif
#endif

#if defined(VERSION_EU)
/* bytes live in the preceding array */
#endif

#if defined(VERSION_EU)
const float k_PlayerFormatplayerpartnerstatusHalfWords[1] = {
    0.5f,
};
#endif

#if defined(VERSION_EU)
unsigned int k_playerFormatPartnerStatusPackedWords[2] = {
    0x4BFF05AA, 0x4B0A6F45,
};
#endif

#if defined(VERSION_EU_X)
const float k_PlayerConstantHalf[1] = {
    0.5f,
};
#endif

#if defined(VERSION_EU_X)
unsigned int k_menuItemsPlayerConstantWords[2] = {
    0x0000005F, 0x0000002A,
};
#endif

#if defined(VERSION_US_REV1)
/**
 * Reads the scalar a menu row is bound to and returns it as a float.
 * @param item Row whose binding is read; binding and its storage callback MUST be valid.
 * @return The stored value converted to float for binding types 0 (f32), 1, 2 and 5 (s32), 3 (s8), 4 (s16), 6 (u8),
 * 7 (u16) and 8 (u32); 0.0f for any other type.
 * @behavior Calls the binding's storage callback to obtain the address, then reads it. Writes nothing itself.
 */
f32 Bound_ReadBoundValue(MenuBuildEntry *item) {
 Binding *v = item->binding;
 void *p = v->storage();
 switch(v->type) {
 default: return 0.0f;
 case 0: return *(f32 *)p;
 case 3: return *(s8 *)p;
 case 4: return *(s16 *)p;
 case 1: case 2: case 5: return *(s32 *)p;
 case 6: return *(u8 *)p;
 case 7: return *(u16 *)p;
 case 8: return *(u32 *)p;
 }
}
/**
 * Stores a float into the scalar a menu row is bound to, converted to the bound type.
 * @param item Row whose binding is written; binding and its storage callback MUST be valid.
 * @param value Value to store; integer types receive it converted to an integer.
 * @behavior Calls the binding's storage callback and writes through the returned address using the binding type (0
 * f32; 1, 2, 5 s32; 3 s8; 4 s16; 6 u8; 7 u16; 8 u32). Other types write nothing.
 * @note No range check is made before narrowing the value.
 */
void Bound_WriteBoundValue(MenuBuildEntry *item,float value) {
 float *storage;
 struct Binding *binding;
 unsigned int *word;
 binding=item->binding;
 storage=binding->storage();

 switch(binding->type) {
 case 0:*(float *)storage=value;return;
 case 3:*(signed char *)storage=(int)value;return;
 case 4:*(short *)storage=(int)value;return;
 case 1:case 2:case 5:*(int *)storage=(int)value;return;
 case 6:*(unsigned char *)storage=(unsigned int)value;return;
 case 7:*(unsigned short *)storage=(unsigned int)value;return;
 case 8:word=(unsigned int *)storage;*word=(unsigned int)value;return;
 }
}
#endif
#if defined(VERSION_US_REV1)
/**
 * Draws a masked actor model lit by the default menu lighting block.
 * @param first Actor to draw.
 * @param second Shadow context, forwarded and not used by the draw routine.
 * @param third Draw settings, forwarded.
 * @behavior Calls Gobjinst_DrawMaskedModelWithLighting with g_defaultParticleLighting, which is copied into the
 * actor's current lighting slot before the model is drawn.
 */
void Bound_DrawActorWithMenuLighting(void *first, void *second, void *third) {
    Gobjinst_DrawMaskedModelWithLighting(first, second, third, &g_defaultParticleLighting);
}
#endif

#if defined(VERSION_US_REV1)
/**
 * Draws an actor model with a red fill at half the menu tint alpha, for this draw only.
 * @param object Actor to draw; its view entry at g_lightingBufferIndex is overwritten.
 * @param context Draw context, forwarded.
 * @param lookup Draw lookup table, forwarded.
 * @behavior Sets g_menuModelFillEnabled to 3, copies g_defaultParticleLighting into the actor, sets
 * g_menuModelFillColor to red 255, green and blue 0, alpha g_menuTintAlpha / 2 and element 4 to 0, draws, then
 * clears g_menuModelFillEnabled. The color values stay set.
 */
void Bound_DrawActorWithRedMenuEffect(ObjectItemsDrawActorWithRedMenuEffect *object, void *context, void *lookup) {
 g_menuModelFillEnabled=3;
 object->view[g_lightingBufferIndex]=g_defaultParticleLighting;
 g_menuModelFillColor[0]=(255.0f);
 g_menuModelFillColor[1]=0;
 g_menuModelFillColor[2]=0;
 g_menuModelFillColor[4]=0;
 g_menuModelFillColor[3]=(float)(g_menuTintAlpha/2);
 Gobjinst_DrawActorModelWithViewEffects(object,context,lookup);
 g_menuModelFillEnabled=0;
}
#endif

/**
 * Menu handler that opens the player dialog for the player linked to a row.
 * @param entry Not used.
 * @param holder Row holder whose player field MUST point at a live player.
 * @return Always 1.
 * @behavior Clears the pending player message flag and opens g_playerMenuDialogRomResource on the dialog owner list
 * inside g_playerViewRenderContext, with that player and its menu controller value.
 * @note The player index computed by Player_GetPlayerIndex is discarded.
 */
s32 Player_OpenPlayerDialog(void *entry, struct MenuBuildEntry *holder) {
    struct Player *owner = holder->player;

    Player_GetPlayerIndex(&g_playerViewRenderContext, owner);
    Timer_ClearTimerFlag();
    Menu_OpenDialog(&((Shared_MenuData *)&g_playerViewRenderContext)->dialogOwner, g_playerMenuDialogRomResource, owner, owner->menuValue, 0);
    return 1;
}

/**
 * Menu handler that raises the flag of the item reached through the context's middle record.
 * @param entry Not used.
 * @param root Context whose middle and leaf pointers MUST be valid.
 * @return Always 1.
 * @behavior Sets root->middle->leaf->flag to 1.
 */
s32 Player_SetNestedItemFlag(void *entry, struct NestedPlayerMenuFlagContext *root) {
    root->middle->leaf->flag = 1;
    return 1;
}

/**
 * Menu handler that puts the row's player back into the round.
 * @param entry Not used.
 * @param menuState Menu context whose actor field MUST point at a live player.
 * @return Always 1.
 * @behavior Calls Player_PlacePlayerForRound, which resets and spawns the player.
 */
s32 Player_RespawnItemPlayer(void *entry, PlayerRespawnMenuContext *menuState) {
    Player_PlacePlayerForRound(menuState->actor);
    return 1;
}

/**
 * Row draw callback that draws a sprite whose alpha pulses as a triangle wave, placed relative to a caption.
 * @param spriteState Row holding the sprite resource; its selection field is the pulse phase in 0 to 511.
 * @param caption Caption giving position, width and scale.
 * @param unusedEventKind Not used.
 * @param menuStyle Supplies the alpha and fade multipliers.
 * @behavior Advances the phase by 20 modulo 512, sets sprite mode with alpha from the wave times alpha and fade,
 * and draws the sprite at caption->x minus 8 times half the caption width. It sits 45 units below caption->y in
 * video mode index 0 and 80 units below in other modes.
 */
void Player_DrawPulsingMenuSprite(MenuBuildEntry *spriteState, CaptionEntry *caption, s32 unusedEventKind, MenuStyle *menuStyle) {
    s32 phase;
    s32 amount;
    s32 half;
    s32 drop;
    f32 scale;
    f32 sx;
    phase = spriteState->selection = (spriteState->selection + 20) % 512;
    if (phase >= 256) {
        amount = (s32) ((f32) (512 - phase) * menuStyle->alpha * menuStyle->fade);
    } else {
        amount = (s32) ((f32) phase * menuStyle->alpha * menuStyle->fade);
    }
    Onscrn_SetupSpriteMode(amount);
    drop = 80;
    half = caption->width >> 1;
    if (g_frontendCurrentVideoModeIndex == 0) {
        drop = 45;
    }
    sx = caption->scaleX;
    scale = *(&k_playerMenuSpriteScaleConstants + 1);
    OnScreen_DrawSpriteResource(spriteState->resource, 0, caption->x - (half * 8), caption->y + drop,
                  sx * scale, caption->scaleY * scale, 1);
}

/**
 * Menu handler that returns a player from the pause menu, or resets the match when the session option mode asks.
 * @param entry Not used.
 * @param player Menu context whose actor and actor info MUST be valid.
 * @return Always 1.
 * @behavior When frag tag is on and the actor's info has fragTagEnabled equal to 1, sets m_FragTagMode to 1. Then,
 * if g_sessionOptionResetMode is 1, resets the match controller state of g_gameSession; otherwise clears the
 * actor's waiting flag.
 */
int Player_ResumePlayerFromMenu(int entry, PlayerMenuResumeContext *player) {
    CGameStatus *sync = &g_gameSettings.counters;
    int team;

    if (sync->m_bFragTagOn != 0) {
        team = player->actor->info->fragTagEnabled;
        if (team == 1) {
            sync->m_FragTagMode = team;
        }
    }
    if (g_sessionOptionResetMode == 1) {
        Match_ResetMatchControllerState(&g_gameSession);
    } else {
        player->actor->waiting = 0;
    }
    return 1;
}

/**
 * Counts frames for an inactive human player and respawns it once the delay has run out.
 * @param menuState Menu context whose actor field MUST point at a live player.
 * @return 1 when the player was placed this call; otherwise 1 if the round, elapsed or state counter is nonzero,
 * else 0.
 * @behavior For a human player with zero health, increments respawnDelayFrames and, from 76 on, calls
 * Player_PlacePlayerForRound.
 * @note This function does not reset respawnDelayFrames.
 */
s32 Player_UpdatePlayerRespawnDelay(PlayerRespawnMenuContext *menuState) {
    CGameStatus *state;
    s32 respawnFrames;
    s32 roundFinished;
    PlayerRespawnMenuActor *player;
    player = menuState->actor;
    if ((player->computerControlled == 0) && (Playerai_IsPlayerInactive(player) != 0)) {
        respawnFrames = player->respawnDelayFrames + 1;
        player->respawnDelayFrames = respawnFrames;
        if (respawnFrames >= 76) {
            Player_PlacePlayerForRound(menuState->actor);
            return 1;
        }
    }
    roundFinished = 0;
    state = &g_gameSettings.counters;
    if (state->round || state->elapsed || state->state) roundFinished = 1;
    return roundFinished;
}

/**
 * Points a row at the frag tag on or off label.
 * @param field Row whose text pointer is replaced.
 * @return Always 0.
 * @behavior Sets field->text to the on label when m_bFragTagOn is nonzero, else the off label.
 */
s32 Player_SelectFragTagLabel(struct MenuBuildEntry *field) {
    if (g_gameSettings.counters.m_bFragTagOn != 0) {
        field->text = g_fragTagOnLabelText;
    } else {
        field->text = g_fragTagOffLabelText;
    }
    return 0;
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Writes a player's result score into the last four characters of a row's text (EU builds).
 * @param field Row whose text for the current language receives the digits; the line MUST be at least 4 characters.
 * @param holder Row holder whose locked field is the address of the player.
 * @return Always 0.
 * @behavior Finds the player index and formats that player's result score with g_playerMenuValueFormat, in place.
 * @note Neither the player index nor the line length is checked.
 */
s32 Player_FormatPlayerResultScore(LayeredText *field, struct MenuRules *holder) {
    Shared_MenuData *players = &g_playerViewRenderContext;
    s32 player = Player_GetPlayerIndex(players, holder->locked);
    s32 value = g_playerResultScoreFields[player * 75];
    char *text = field->text[players->game.language];
    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuValueFormat, value);
    return 0;
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Writes a player's result score into the last four characters of a row's text.
 * @param field Row whose text receives the digits; the line MUST be at least 4 characters.
 * @param holder Row holder whose locked field is the address of the player.
 * @return Always 0.
 * @behavior Finds the player index and formats that player's resultScore with g_fmtDecPadLong, in place.
 * @note Neither the player index nor the line length is checked.
 */
s32 Player_FormatPlayerResultScore(LayeredText *field, struct MenuRules *holder) {

#if defined(VERSION_EU) || defined(VERSION_EU_X)
    struct LocalizedInputState *players = &g_playerViewRenderContext;
    s32 player = Player_GetPlayerIndex(players, holder->locked);
#else
    s32 player = Player_GetPlayerIndex(&g_playerViewRenderContext, holder->locked);
#endif

    s32 value = g_gameSettings.playerSettings[player].resultScore;
    char *text =

#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->text[players->language];
#else
        *field->text;
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuValueFormat, value);
#else
    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_fmtDecPadLong, value);
#endif
    return 0;
}

#endif
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Writes a player's reward score into the last four characters of a row's text (EU builds).
 * @param field Row whose text for the current language receives the digits; the line MUST be at least 4 characters.
 * @param holder Row holder whose locked field is the address of the player.
 * @return Always 0.
 * @behavior Finds the player index and formats that player's reward score with g_playerMenuValueFormat, in place.
 * @note Neither the player index nor the line length is checked.
 */
s32 Player_FormatPlayerRewardScore(LayeredText *field, struct MenuRules *holder) {
    Shared_MenuData *players = &g_playerViewRenderContext;
    s32 player = Player_GetPlayerIndex(players, holder->locked);
    s32 value = g_playerRewardScoreFields[player * 75];
    char *text = field->text[players->game.language];
    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuValueFormat, value);
    return 0;
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
/**
 * Writes a player's reward score into the last four characters of a row's text.
 * @param field Row whose text receives the digits; the line MUST be at least 4 characters.
 * @param holder Row holder whose owner field is the address of the player.
 * @return Always 0.
 * @behavior Finds the player index and formats that player's score with g_fmtDecPadLong, in place.
 * @note Neither the player index nor the line length is checked.
 */
s32 Player_FormatPlayerRewardScore(LayeredText *field, struct Holder *holder) {
    s32 player = Player_GetPlayerIndex(&g_playerViewRenderContext, (u32)holder->owner);
    s32 value = g_gameSettings.playerSettings[player].score;
    char *text = *field->text;

    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_fmtDecPadLong, value);
    return 0;
}
#endif

/**
 * Writes the settings value at record offset 2 for a player into the last four characters of a row's text.
 * @param field Row whose text receives the digits, per language on EU builds; the line MUST be at least 4
 * characters.
 * @param holder Row holder whose locked field is the address of the player.
 * @return Always 0.
 * @behavior Finds the player index and formats that player's halfword, in place, zero padded to four digits.
 * @note Neither the player index nor the line length is checked.
 */
s32 Player_FormatPlayerResultHalfword(LayeredText *field, struct MenuRules *holder) {

#if defined(VERSION_EU) || defined(VERSION_EU_X)
    struct LocalizedInputState *players = &g_playerViewRenderContext;
    s32 player = Player_GetPlayerIndex(players, holder->locked);
#else
    s32 player = Player_GetPlayerIndex(&g_playerViewRenderContext, holder->locked);
#endif

    s32 value = g_gameSettings.playerSettings[player].unknown02;
    char *text =

#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->text[players->language];
#else
        *field->text;
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuValueFormat, value);
#else
    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_fmtDecPadLong, value);
#endif
    return 0;
}

/**
 * Writes a player's suicide total into the last four characters of a row's text.
 * @param field Widget whose inner text receives the digits, per language on EU builds; the line MUST be at least 4
 * characters.
 * @param holder Menu handle whose owner is the address of the player.
 * @return Always 0.
 * @behavior Finds the player index and formats that player's totalSuicide value, in place, zero padded to four
 * digits.
 * @note Neither the player index nor the line length is checked.
 */
s32 Player_FormatPlayerFirstHalfword(Shared_DebugWidget *field, Shared_MenuHandle *holder) {
    s32 player = Player_GetPlayerIndex(&g_playerViewRenderContext, holder->owner);
    /* The field shows the player's total from the selection screen's per-player settings. */
    s32 value = ((CPlayerOptions *)g_playerSettings)[player].totalSuicide;
    char *text;

#if defined(VERSION_EU) || defined(VERSION_EU_X)
    text = field->inner->text[g_playerViewRenderContext.object.language];
    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuValueFormat, value);
#else
    text = *field->inner->text;
    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_fmtDecPadLong, value);
#endif
    return 0;
}

/**
 * Empty menu flags hook.
 * @behavior Does nothing.
 */
void Player_MenuFlagsNoOp(void) {
}

/**
 * Lights or dims menu entry 7 according to whether frag tag is on.
 * @param record Menu whose entries array MUST have at least 8 elements.
 * @behavior Sets flag bit 0x01000000 of entry 7 when m_bFragTagOn is nonzero and clears it otherwise. The text of
 * an unselected entry without that bit is drawn dimmed.
 */
void Player_SetFragTagItemFlag(struct MenuBuildState *record) {
    if (g_gameSettings.counters.m_bFragTagOn != 0) {
        record->entries[7].flags |= 0x01000000;
    } else {
        record->entries[7].flags &= ~0x01000000;
    }
}

/**
 * Sets which player menu entries are drawn and which are dimmed.
 * @param object Menu context; its actor array is the menu entry list and MUST cover index 15.
 * @behavior Marks object->parent (when not null) as player state dirty. Flag 0x00800000 draws an entry and
 * 0x01000000 keeps it lit: entry 11 gets drawn but dimmed, entry 2 drawn and lit, entries 13 to 15 lose both, and
 * entry 7 is lit only while frag tag is on.
 */
void Player_ConfigurePlayerMenuFlags(PlayerMenuFlagContext *object) {
 if(object->parent) object->parent->playerStateDirty=1;
 object->actor[11].flags |= 0x01800000;
 object->actor[11].flags &= 0xFEFFFFFF;
 object->actor[2].flags |= 0x01800000;
 object->actor[13].flags &= 0xFE7FFFFF;
 object->actor[14].flags &= 0xFE7FFFFF;
 object->actor[15].flags &= 0xFE7FFFFF;
 if(g_gameSettings.counters.m_bFragTagOn) {object->actor[7].flags |= 0x01000000; return;}
 object->actor[7].flags &= 0xFEFFFFFF;
}

/**
 * Sets up the controller pak menu entries, then enables and probes the pak of the selecting player.
 * @param menuContext Menu context; actor MUST cover entry 15, playerAddress is 0 or the address of a player in
 * g_playerViewRenderContext.
 * @behavior Draws and lights entries 14 and 15, removes entries 11, 2 and 13, lights entry 7 only with frag tag on,
 * clears g_pakUseScannedChannel and g_pakPlayerMessagePending, enables the pak for the player index (0 without a
 * player) and calls Note_ProbeStatus on it.
 * @note The player index is used as the controller port number without a range check.
 */
void Player_ConfigureAndProbeControllerPak(ControllerPakMenuContext *menuContext) {
    s32 playerId;
    s32 controllerIndex;
    MenuBuildEntry *pakUnavailableWidgets;
    MenuBuildEntry *pakAvailableWidgets;
    MenuBuildEntry *profileWidgets;
    MenuBuildEntry *transferWidgets;
    MenuBuildEntry *secondaryWidgets;
    MenuBuildEntry *headerWidgets;
    MenuBuildEntry *statusWidgets;
    profileWidgets = menuContext->actor;
    profileWidgets[14].flags = (s32) (profileWidgets[14].flags | 0x01800000);
    transferWidgets = menuContext->actor;
    transferWidgets[15].flags = (s32) (transferWidgets[15].flags | 0x01800000);
    secondaryWidgets = menuContext->actor;
    secondaryWidgets[11].flags = (s32) (secondaryWidgets[11].flags & 0xFE7FFFFF);
    headerWidgets = menuContext->actor;
    headerWidgets[2].flags = (s32) (headerWidgets[2].flags & 0xFE7FFFFF);
    statusWidgets = menuContext->actor;
    statusWidgets[13].flags = (s32) (statusWidgets[13].flags & 0xFE7FFFFF);
    g_pakUseScannedChannel = 0;
    g_pakPlayerMessagePending = 0;
    controllerIndex = 0;
    if (g_gameSettings.counters.m_bFragTagOn != 0) {
        pakAvailableWidgets = menuContext->actor;
        pakAvailableWidgets[7].flags = (s32) (pakAvailableWidgets[7].flags | 0x01000000);
    } else {
        pakUnavailableWidgets = menuContext->actor;
        pakUnavailableWidgets[7].flags = (s32) (pakUnavailableWidgets[7].flags & 0xFEFFFFFF);
    }
    playerId = menuContext->playerAddress;
    if (playerId != 0) {
        controllerIndex = Player_GetPlayerIndex((s32 *)&g_playerViewRenderContext, playerId);
    }
    Control_EnableControllerPak(controllerIndex);
    Note_ProbeStatus(controllerIndex);
}

                         /**
 * Enables the selecting player's controller pak and sets up the controller pak menu entries, without probing.
 * @param menuContext Menu context; actor MUST cover entry 15, playerAddress is 0 or the address of a player in
 * g_playerViewRenderContext.
 * @behavior Clears g_pakPlayerMessagePending, enables the pak for the player index (0 without a player), draws and
 * lights entries 14 and 15, removes entries 11, 2 and 13, and lights entry 7 only with frag tag on.
 * @note The player index is used as the controller port number without a range check.
 */
void Player_ConfigureControllerPakMenu(ControllerPakMenuContext *menuContext) {
    s32 playerId;
    s32 controllerIndex;
    MenuBuildEntry *pakUnavailableWidgets;
    MenuBuildEntry *pakAvailableWidgets;
    MenuBuildEntry *profileWidgets;
    MenuBuildEntry *transferWidgets;
    MenuBuildEntry *secondaryWidgets;
    MenuBuildEntry *headerWidgets;
    MenuBuildEntry *statusWidgets;

    playerId = menuContext->playerAddress;
    g_pakPlayerMessagePending = 0;
    controllerIndex = 0;
    if (playerId != 0) {
        controllerIndex = Player_GetPlayerIndex((s32 *)&g_playerViewRenderContext, playerId);
    }
    Control_EnableControllerPak(controllerIndex);
    profileWidgets = menuContext->actor;
    profileWidgets[14].flags = (s32) (profileWidgets[14].flags | 0x01800000);
    transferWidgets = menuContext->actor;
    transferWidgets[15].flags = (s32) (transferWidgets[15].flags | 0x01800000);
    secondaryWidgets = menuContext->actor;
    secondaryWidgets[11].flags = (s32) (secondaryWidgets[11].flags & 0xFE7FFFFF);
    headerWidgets = menuContext->actor;
    headerWidgets[2].flags = (s32) (headerWidgets[2].flags & 0xFE7FFFFF);
    statusWidgets = menuContext->actor;
    statusWidgets[13].flags = (s32) (statusWidgets[13].flags & 0xFE7FFFFF);
    if (g_gameSettings.counters.m_bFragTagOn != 0) {
        pakAvailableWidgets = menuContext->actor;
        pakAvailableWidgets[7].flags = (s32) (pakAvailableWidgets[7].flags | 0x01000000);
        return;
    }
    pakUnavailableWidgets = menuContext->actor;
    pakUnavailableWidgets[7].flags = (s32) (pakUnavailableWidgets[7].flags & 0xFEFFFFFF);
}

#if defined(VERSION_US)
/* Stale bytes 00000010 000B0000; no instruction reads it. */
unsigned char g_menuItemsPlayerStaleBytes[8] = { 0x00, 0x00, 0x00, 0x10, 0x00, 0x0B, 0x00, 0x00 };
#endif
