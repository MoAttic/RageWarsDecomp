#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Multi/initial.h"
#include "Gfx/Text/onscreen_drawscaledmaskedtilegrid.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"

/**
 * Reports whether the player holds the item, checking type 4350 indices 0-2 against count64D, 3-5 against count64E and type 4500 by its flag.
 * @param player Player inventory view with the item counts and flags.
 * @param type Item type, 4350 or 4500.
 * @param index Item index within the type.
 * @return 1 when the player holds the item, otherwise 0.
 */
static inline s32 Multi_HasItemSlot(struct Player *player, s32 type, s32 index) {
    switch (type) {
    case 4350:
        if (index >= 0) {
            if (index < 3) {
                return index < player->itemCount64D;
            }
            if (index < 6) {
                return index - 3 < player->itemCount64E;
            }
        }
        break;
    case 4500:
        return player->itemFlags[index] != 0;
    }
    return 0;
}

/**
 * Draws an item icon of the player item list, bright when held and dimmed when not.
 * @behavior MUST take the fade and alpha from the menu. Types other than 4350 and 4500 draw dimmed. Appends display list commands and sets sprite mode once.
 * @param item entry with the sprite resource and availability definition
 * @param box icon position and scale
 * @param direction unused
 * @param context menu whose player word points to the player
 */
void Multi_DrawPlayerItemAvailability(struct MenuBuildEntry *item, MenuOptionBox *box, s32 direction, struct HolderMultiIsPlayerItemAvailable *context) {
    struct MenuBuildItem *def = item->definition;
    s32 type = def->availabilityKind;
    s32 index = def->availabilitySlot;
    struct Player *player = (struct Player *)context->menu.player;
    s32 available = 0;
    switch (type) {
    case 4350:
        if (index >= 0) {
            if (index < 3) goto low;
            if (index < 6) goto high;
            break;
        low:
            available = index < player->itemCount64D;
            break;
        high:
            available = index - 3;
            available = available < player->itemCount64E;
        }
        break;
    case 4500:
        available = player->itemFlags[index] != 0;
        break;
    }
    if (g_multiplayerItemRenderState != 5) {
        g_multiplayerItemRenderState = 5;
        Onscrn_SetupSpriteMode((s32)(context->menu.openA * (context->menu.openB * g_playerItemAlphaScale[0])));
    }
    gDPPipeSync(g_displayListCursor++);
    gDPSetCycleType(g_displayListCursor++, G_CYC_2CYCLE);
    if (available) {
        gDPSetEnvColor(g_displayListCursor++, 255, 255, 255, (s32)(context->menu.openA * (context->menu.openB * g_playerItemAlphaScale[1])));
    } else {
        gDPSetEnvColor(g_displayListCursor++, 50, 50, 50, (s32)(context->menu.openA * (context->menu.openB * g_playerItemDisabledAlphaScale)));
    }
    OnScreen_DrawSpriteResource(item->resource, 0, box->left, box->top, box->scaleX, box->scaleY, 1);
}

/**
 * Does nothing, an empty item hook.
 * @behavior Calling it has no effect.
 */
void Multi_EmptyItemHook(void) {
}

/* Reports whether an item is available to the player: for item type 0x10FE its index 0-2 must be below the player's count at 0x64D and 3-5 (less three) below the count at 0x64E, and for type 0x1194 the player's flag byte at 0x644 for the index must be set; any other type or index gives zero. */

/**
 * Tests whether the menu player holds an item.
 * @behavior Type 4350 MUST compare indices 0 to 2 and 3 to 5 with the two item counts; type 4500 MUST read the item flag table. Changes no state.
 * @param item entry with the availability type and index
 * @param holder menu whose player word points to the player
 * @return 1 when held, otherwise 0.
 */
s32 Multi_IsPlayerItemAvailable(struct MenuBuildEntry *item, struct HolderMultiIsPlayerItemAvailable *holder) {
    struct MenuBuildItem *def = item->definition;
    s32 type = def->availabilityKind;
    s32 index = def->availabilitySlot;
    struct Player *player = (struct Player *)holder->menu.player;
    s32 result = 0;

    switch (type) {
    case 4350:
        if (index >= 0) {
            /* The ROM tests both ranges before either block. */
            if (index < 3) {
                goto first_bank;
            }
            if (index < 6) {
                goto second_bank;
            }
            break;
        first_bank:
            result = index < player->itemCount64D;
            break;
        second_bank:
            result = index - 3;
            result = result < player->itemCount64E;
        }
        break;
    case 4500:
        result = player->itemFlags[index] != 0;
        break;
    }
    return result;
}

/**
 * Clears the music gain override and then creates the menu.
 * @param first First argument passed to Menu_TryCreateMenu.
 * @param second Second argument passed to Menu_TryCreateMenu.
 * @param third Third argument passed to Menu_TryCreateMenu.
 * @return The result of Menu_TryCreateMenu.
 * @behavior The menu is created with the music gain at its default.
 */
s32 Multi_CreateMenuWithDefaultMusicGain(void *first, void *second, void *third) {
    SoundElement_DisableMusicGainOverride();
    return Menu_TryCreateMenu(first, second, third);
}
