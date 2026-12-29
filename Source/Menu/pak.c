#include "Control/control.h"
#include "Menu/menu_box.h"
#include "Render/setn64_updatefadetransition.h"
#include "Menu/Pak/menu_measuremenutext_symbols.h"
#include "Menu/menu_drawanimatedmenusprite.h"
#include "Engine/defs.h"
#include "Menu/menu_measuremenutext.h"
#include "Ai/player_updateplayercamera.h"
#include "Common/game_session.h"
#include "Common/font_style_and_glyph_operations.h"
#include "Gfx/Text/onscreen_drawscaledmaskedtilegrid.h"
#include "Menu/Pak/pak_menu_entries.h"
#include "Menu/bound.h"
#include "Menu/Items/menu_drawanimatedmenusprite.h"
#include "Menu/menu.h"
#include "Menu/Pak/pak_menu_entries_symbols.h"
#include "types.h"
#include "Menu/menu_createmenufromparameters.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Common/cache_allocateresource.h"
#include "Engine/Cache/list.h"
#include "Engine/Cinema/cinema.h"
#include "Common/weapon_marker_and_profile_views.h"
#include "Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.h"
#include "Menu/pak_load.h"
#include "Control/control_cycleactorsnapshotmode.h"
#include "Menu/menu_address_symbols.h"
#include "Menu/pak.h"
#include "Ui/XFiles/x_plus.h"
#include "Gobjinst/gobjinst_findnearestbonebounds.h"
#include "Common/globals.h"
#include "Common/shared_menureply.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Frontend/player.h"
#include "Cache/cache_allocateresourceat.h"
#include "Menu/items.h"

float g_menuTextDefaultScale = 1.0f;

/**
 * Selects the font record used to measure a text item, from its style bits and the current language.
 * @param text Text item whose flags bits 0x3FE0 pick the style; MUST NOT be null.
 * @return Pointer into g_menuFontStyles at style 0 to 8 plus MENU_LANGUAGE * 9. No bit or more than one style bit
 * set selects style 0.
 * @behavior Reads only the item flags and MENU_LANGUAGE.
 */
static __inline__ TextBoundsFont *textBoundsFont_menuMeasuremenutext(MenuBuildEntry *text) {
    s32 style = 0;
    switch ((u32)text->flags & 0x3FE0) {
    case 32: style = 0; break;
    case 64: style = 1; break;
    case 128: style = 2; break;
    case 0x100: style = 3; break;
    case 0x200: style = 4; break;
    case 0x400: style = 5; break;
    case 0x800: style = 6; break;
    case 0x1000: style = 7; break;
    case 0x2000: style = 8; break;
    default: style = 0; break;
    }
    style += MENU_LANGUAGE * 9;
    return &g_menuFontStyles[style];
}

/* Measures a text item into its metrics: size by kind (glyph run, image, three-part composite, box), then the scaled screen
 * rectangle from the item position (284 x 222 virtual screen). */
/**
 * Computes the size, scale and screen rectangle of one menu item according to its kind.
 * @param text Item to measure. It MUST NOT be null and its descriptor MUST point at a menu whose list context key
 * lies in a camera.
 * @param metrics In and out. On entry right and m_Bottom hold the previous item's edges, and left or m_Top hold
 * values to keep when the item flags pin that axis; on return it holds the size, scales and rectangle. MUST NOT be
 * null.
 * @behavior Kind 0 and 5 measure the first line of the language or run-time text with the style font. Kind 4 uses
 * the font cell, kind 1 an image resource, kind 2 the union of a text and two images, kind 3 a box sized against
 * the camera view; other kinds measure 1 x 1. The position is then scaled from a 284 x 222 reference screen, with
 * flags 0x4000 and 0x10000 offsetting from the previous edges and 0x8000 and 0x20000 keeping the old left or top.
 * It recurses for kind 2 and writes only the metrics.
 * @note The default branch of the image kind uses the reference viewport scale; flag 0x10000000 instead fits the
 * image to the camera view, and in video mode 13 (flag 0x40000000) or on a 4 MB console (negative flags with the
 * local setting on) the image is 284 x 222.
 * @hazard If an image resource cannot be loaded, the image width and height keep whatever the metrics held on
 * entry.
 */
void Menu_MeasureMenuText(MenuBuildEntry *text, CItemInfo *metrics) {
    MenuBuildEntry part;
    CItemInfo first, second, third;
    GameplayCamera *data;
    TextBoundsFont *font;
    TextBoundsBox *box;
    u8 *string;
    s32 count, width;
    f32 size, w, boxW, boxH, sx, sy, x, y;

    data = Menu_GetListContext((s8 *)text->menu->owner);
    metrics->m_ScaleY = g_menuTextDefaultScale;
    metrics->m_ScaleX = g_menuTextDefaultScale;
    switch (text->type) {
    case 0:
    case 5:
        font = textBoundsFont_menuMeasuremenutext(text);
        if (font->kind == 0) {
            size = font->width;
            if (text->type == 5) {
                string = Menu_GetDynamicItemText(text);
            } else {
                string = text->strings[MENU_LANGUAGE];
            }
            w = Menu_MeasureLine(string, size, size);
        } else {
            count = 0;
            if (text->type == 5) {
                string = Menu_GetDynamicItemText(text);
            } else {
                string = text->strings[MENU_LANGUAGE];
            }
            while (string != 0 && *string != 0 && *string != '\n') {
                string++;
                count++;
            }
            w = count * font->width;
        }
        metrics->width = w;
        if (text->flags & 0x08000000) {
            metrics->height = g_hudReferenceViewportHeight * g_menuTextScreenHeightScale;
        } else if (font->kind == 2 && g_hudReferenceViewportHeight >= 223) {
            metrics->height = (font->height + g_menuTextFontHeightPadding) * g_hudReferenceViewportHeight * g_menuTextFontHeightScale;
        } else {
            metrics->height = font->height * g_hudReferenceViewportHeight * g_menuTextFontHeightScale;
        }
        metrics->width = metrics->width * g_hudReferenceViewportWidth / 284;
        break;
    case 4:
        font = textBoundsFont_menuMeasuremenutext(text);
        metrics->width = font->width;
        metrics->height = font->height * g_hudReferenceViewportHeight * g_menuTextAlternateFontHeightScale;
        break;
    case 1:
        if ((SetN64_IsModeThirteen() != 0 && (text->flags & 0x40000000)) ||
            (g_frontendScreenStatus.settings.local != 0 && text->flags < 0 && Defs_GetMemorySize() == 0x400000)) {
            metrics->width = 284;
            metrics->height = 222;
        } else {
            OnScreen_GetImageDimensions(text->resource, 0, &metrics->width, &metrics->height);
        }
        if ((text->flags & 0x10000000) && (boxW = metrics->width) != 0.0f && (boxH = metrics->height) != 0.0f) {
            sx = data->viewWidth / boxW;
            sy = data->viewHeight / boxH;
        } else {
            sx = g_hudReferenceViewportWidth * g_menuTextScreenWidthScale;
            sy = g_hudReferenceViewportHeight * g_menuTextAlternateScreenHeightScale;
        }
        metrics->m_ScaleX = sx;
        metrics->m_ScaleY = sy;
        break;
    case 2:
        first = *metrics;
        part = *text;
        part.type = 0;
        Menu_MeasureMenuText(&part, &first);
        second = *metrics;
        part = *text;
        part.type = 1;
        part.resource = 0;
        Menu_MeasureMenuText(&part, &second);
        third = *metrics;
        part = *text;
        part.type = 1;
        part.resource = 0;
        Menu_MeasureMenuText(&part, &third);
        width = second.width + third.width;
        if (width < first.width) {
            width = first.width;
        }
        metrics->width = width;
        metrics->height = first.height + second.height + (third.height - second.height) / 2;
        break;
    case 3:
        box = text->table;
        metrics->width = box->width * data->viewWidth / g_hudReferenceViewportWidth;
        metrics->height = box->height * data->viewHeight / g_hudReferenceViewportHeight;
        break;
    default:
        metrics->width = 1;
        metrics->height = 1;
        break;
    }
    x = text->x * g_hudReferenceViewportWidth / 284;
    if (!(text->flags & 0x8000)) {
        if (text->flags & 0x4000) {
            metrics->left = metrics->right + x;
        } else {
            metrics->left = x;
        }
    }
    metrics->right = metrics->left + metrics->width * metrics->m_ScaleX;
    y = text->y * g_hudReferenceViewportHeight / 222;
    if (!(text->flags & 0x20000)) {
        if (text->flags & 0x10000) {
            metrics->m_Top = metrics->m_Bottom + y;
        } else {
            metrics->m_Top = y;
        }
    }
    metrics->m_Bottom = metrics->m_Top + metrics->height * metrics->m_ScaleY;
}

const unsigned int k_MenuMeasuremenutextEncodedWords[6] = {
    0x3DDD67C9, 0x3F000000, 0x3B939A86, 0x3B939A86, 0x3B66C2B4, 0x3B939A86,
};

/* Menu_DrawStyledMenuText scales colours and the viewport by these named constants:
 * k_menuTextSelectedColorScale (1.25), k_menuTextDimColorScale (0.25),
 * k_menuTextViewportWidthScale and k_menuTextViewportHeightScale (reciprocals of the reference viewport),
 * k_menuTextAlphaMax (255.0) and k_menuTextDrawScale (1.0). g_hudReferenceViewportWidth and
 * g_hudReferenceViewportHeight are variables holding the reference viewport size. */








void Onscrn_SetupSpriteMode(s32);

/* unable to generate initializer: unknown type */

/**
 * Draws one line of menu text in the style its flags select, brightened when selected and faded with its menu.
 * @param option Text item that supplies the style and behaviour flags. MUST NOT be null.
 * @param entry Placed rectangle of the item: its entry index picks the highlight and its left and top (read through
 * the resource and selection fields) give the position.
 * @param unusedDirection Not read.
 * @param menu Menu block that supplies the selected index, alpha, fade and shadow switches. MUST NOT be null.
 * @param text Text to draw.
 * @param forceTileMode Nonzero uses render mode 6 whatever the font kind.
 * @behavior Clears menu->shadowEnabled in video mode 13 (flag 0x40000000) or on a 4 MB console (negative flags with
 * the local setting on), and draws both backing panels for flag 0x08000000 without a shadow. Sets up the text
 * pipeline when g_multiplayerItemRenderState differs, and may set g_creditsTextDrawingEnabled. Colours are scaled
 * by 1.25 if selected, else 0.9 with flag 0x01000000 or 0.25 without, then clamped to 255. Writes the text colours,
 * the HUD shadow offsets and text scale, and queues the text with alpha menu->openA * menu->openB * 255.
 */
void Menu_DrawStyledMenuText(MenuBuildEntry *option, MenuBuildEntry *entry, s32 unusedDirection, MenuBuildState *menu, void *text, s32 forceTileMode) {
    f32 colorScale;
    s32 scaledRed;
    s32 scaledGreen;
    s32 scaledBlue;
    s32 scaledShadowRed;
    s32 unusedScaledShadowGreen;
    s32 unusedScaledShadowBlue;
    s32 styleIndex;
    s32 red;
    s32 green;
    s32 blue;
    s32 shadowRed;
    s32 renderMode;
    u32 styleFlags;
    u8 shadowOffset;
    CMenuFontInfo *fontInfo;

    shadowOffset = 1;
    if ((SetN64_IsModeThirteen() != 0) && (option->flags & 0x40000000)) {
        menu->shadowEnabled = 0;
    } else if (g_frontendScreenStatus.settings.local != 0 && option->flags < 0 && Defs_GetMemorySize() == 0x400000) {
        menu->shadowEnabled = 0;
    }
    if (option->flags & 0x08000000) {
        if (menu->shadowSuppressed != 0) {
            menu->shadowEnabled = 0;
        }
        Menu_DrawMenuPanel(menu, option, 1);
        Menu_DrawMenuPanel(menu, option, 0);
        shadowOffset = 0;
    }
    if (menu->shadowEnabled == 0) {
        shadowOffset = 0;
    }
    styleFlags = option->flags & 0x3FE0;
    styleIndex = 0;
    switch (styleFlags) {
    case 32: styleIndex = 0; break;
    case 64: styleIndex = 1; break;
    case 128: styleIndex = 2; break;
    case 0x100: styleIndex = 3; break;
    case 0x200: styleIndex = 4; break;
    case 0x400: styleIndex = 5; break;
    case 0x800: styleIndex = 6; break;
    case 0x1000: styleIndex = 7; break;
    case 0x2000: styleIndex = 8; break;
    default: styleIndex = 0; break;
    }
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    styleIndex += g_languageIndex * 9;
#endif
    fontInfo = &g_menuFontStyles[styleIndex];
    renderMode = fontInfo->kind;
    if (forceTileMode != 0) {
        renderMode = 6;
    }
    if (g_multiplayerItemRenderState != renderMode) {
        switch (renderMode) {                           /* irregular */
        case 0:
            OnScreen_SetupTextRendering();
            break;
        case 1:
            OnScreen_SetupTextRendering();
            OnScreen_LoadTextTileModeOne();
            break;
        case 2:
            OnScreen_SetupTextRendering();
            OnScreen_LoadTextTileModeTwo();
            break;
        case 6:
            OnScreen_SetupTextRendering();
            OnScreen_LoadTextTileModeOne();
            g_creditsTextDrawingEnabled = 1;
            break;
        }
        g_multiplayerItemRenderState = renderMode;
    }
    if (entry->index == menu->selected) {
        colorScale = 1.25f;
    } else if (!(option->flags & 0x01000000)) {
        colorScale = 0.25f;
    } else {
        colorScale = 0.9f;
    }
    scaledRed = (s32) ((f32) fontInfo->color0 * colorScale);
    red = 0xFF;
    if (scaledRed < 256) {
        red = scaledRed;
    }
    scaledGreen = (s32) ((f32) fontInfo->color1 * colorScale);
    green = 0xFF;
    if (scaledGreen < 256) {
        green = scaledGreen;
    }
    scaledBlue = (s32) ((f32) fontInfo->color2 * colorScale);
    blue = 0xFF;
    if (scaledBlue < 256) {
        blue = scaledBlue;
    }
    scaledShadowRed = (s32) ((f32) fontInfo->color3 * colorScale);
    shadowRed = 0xFF;
    if (scaledShadowRed < 256) {
        shadowRed = scaledShadowRed;
    }
    OnScreen_SetTextColors(red, green, blue, shadowRed,
        (s32)((f32)fontInfo->color4 * colorScale) > 0xFF ? 0xFF : (s32)((f32)fontInfo->color4 * colorScale),
        (s32)((f32)fontInfo->color5 * colorScale) > 0xFF ? 0xFF : (s32)((f32)fontInfo->color5 * colorScale));
    g_gameSession.hud.shadowX = (s32) fontInfo->shadowOffset;
    g_gameSession.hud.shadowY = (s32) fontInfo->shadowOffset;
    OnScreen_SetTextScale(fontInfo->scaleX * (f32) (g_hudReferenceViewportWidth) * 0.0035211267f, fontInfo->scaleY * (f32) (g_hudReferenceViewportHeight) * 0.0045045046f);
    if (shadowOffset != 0) {
        shadowOffset = fontInfo->shadowOffset;
    }
    Onscrn_DrawText(text, entry->resource, entry->selection, (s32) (menu->openA * (menu->openB * 255.0f)), 0, (s32) shadowOffset, 1.0f, 1.0f);
}

/**
 * Draws the image of a menu item, or a plain translucent box where images are suppressed.
 * @param option Item that supplies the flags and the image resource id. MUST NOT be null.
 * @param box Placed rectangle of the item (position, size and scale).
 * @param dir Not read.
 * @param fadeState Menu block that supplies fade and alpha and receives the highlight flag. MUST NOT be null.
 * @behavior In video mode 13 (flag 0x40000000) or on a 4 MB console (negative flags with the local setting on) it
 * sets fadeState->shadowSuppressed, which makes later panel text drop its shadow, switches to fill mode and draws a
 * black box of alpha 128, 192 or 255. Otherwise it sets up sprite drawing when the render state changes and draws
 * image 0 of the resource at the box position with the box scale. Writes g_multiplayerItemRenderState and the
 * display list.
 * @note The sprite alpha (fade * alpha * g_menuSpriteAlphaScale) is applied only when the render state changes to
 * 3, so consecutive sprites reuse the first item's alpha.
 */
void Menu_DrawMenuOptionSprite(MenuBuildEntry *option, MenuOptionBox *box, s32 dir, MenuBuildState *fadeState) {
    s32 boxAlpha;
    f32 right;
    f32 bottom;
    f32 width;
    f32 height;
    s32 *active;

    if (((SetN64_IsModeThirteen() != 0) && (option->flags & 0x40000000)) || ((g_frontendScreenStatus.settings.local != 0) && (option->flags < 0) && (Defs_GetMemorySize() == 0x400000))) {
        fadeState->shadowSuppressed = 1;
        if (g_multiplayerItemRenderState != 3) {
            g_multiplayerItemRenderState = 3;
        }
        OnScreen_SetupFillMode();
        width = (f32)box->width * box->scaleX;
        height = (f32)box->height * box->scaleY;
        bottom = (f32)box->top;
        right = (f32)box->left;
        right += width;
        bottom += height;
        active = &g_frontendScreenStatus.status[7];
        if (*active != 0) {
            if (g_frontendScreenStatus.settings.local == 0) {
                boxAlpha = 128;
            } else if (option->flags < 0) {
                boxAlpha = 0xFF;
            } else {
                boxAlpha = 192;
            }
        } else {
            boxAlpha = 128;
        }
        OnScreen_DrawBevelBox(box->left, box->top, (s32)right, (s32)bottom, 1, 0, 0, 0, 0, boxAlpha);
        return;
    }
    if (g_multiplayerItemRenderState != 3) {
        g_multiplayerItemRenderState = 3;
        Onscrn_SetupSpriteMode((s32) (fadeState->openA * (fadeState->openB * g_menuSpriteAlphaScale)));
    }
    OnScreen_DrawSpriteResource(option->resource, 0, (s16)box->left, (s16)box->top, box->scaleX, box->scaleY, 1);
}

const float k_menuDrawMenuOptionSpriteByteMax[1] = {
    255.0f,
};


#if !(defined(VERSION_DE) || defined(VERSION_US_REV1))
/**
 * Draws a slider item: its label, then two copies of image resource 0, the second offset by the slider value.
 * @param source Slider item; spacing is its value in 0 to 255 and flag 1 centres it in the bounds. MUST NOT be
 * null.
 * @param position Placed rectangle of the item. MUST NOT be null and is modified.
 * @param bounds Bounds of the whole menu, used for the horizontal centre. MUST NOT be null.
 * @param flags Menu block, passed on as the fade and style panel despite its integer type.
 * @behavior Measures the label and the two images, draws the first image below the label at half an image width
 * in, draws the second on the same line at value / 256 of the image width from the start, then draws the label
 * text (the current language on European builds). Writes the display list and moves position.
 */
void Menu_DrawLayeredMenuText(MenuBuildEntry *source, MenuOptionBox *position, MenuOptionBox *bounds, int flags) {
    MenuBuildEntry current;
    TextLayerMetrics first, second, third;
    int center;
    MenuBuildEntry *draw;
    center = (bounds->left + bounds->right) / 2;
    current = *source;
    current.type = 0;
    Menu_MeasureMenuText(&current, &first);
    current = *source;
    current.type = 1;
    current.resource = 0;
    Menu_MeasureMenuText(&current, &second);
    current = *source;
    current.type = 1;
    current.resource = 0;
    Menu_MeasureMenuText(&current, &third);
    current = *source;
    current.resource = 0;
    position->top += first.height;
    if (source->flags & 1) {
        position->left = center - (second.width + third.width) / 2;
    }
    position->left += third.width / 2;
    Menu_DrawMenuOptionSprite(&current, position, bounds, flags);
    current = *source;
    current.resource = 0;
    position->left += (source->selection * second.width) / 256 - third.width / 2;
    position->top += second.height / 2 - third.height / 2;
    Menu_DrawMenuOptionSprite(&current, position, bounds, flags);
    current = *source;
    if (source->flags & 1) {
        position->left = center - first.width / 2;
    }
    draw = &current;
    Menu_DrawStyledMenuText(draw, position, bounds, flags, RW_LOCALIZED_TEXT(*draw->strings, draw->strings, draw->strings, g_languageIndex), 0);
}
#endif

#if defined(VERSION_DE) || defined(VERSION_US_REV1)
/**
 * Draws a slider item: its label, then two copies of image resource 0, the second offset by the slider value.
 * @param source Slider item; spacing is its value in 0 to 255 and flag 1 centres it in the bounds. MUST NOT be
 * null.
 * @param position Placed rectangle of the item. MUST NOT be null and is modified.
 * @param bounds Bounds of the whole menu, used for the horizontal centre. MUST NOT be null.
 * @param flags Menu block, passed on as the fade and style panel despite its integer type.
 * @behavior Measures the label and the two images, draws the first image below the label at half an image width
 * in, draws the second on the same line at value / 256 of the image width from the start, then draws the label
 * text (the current language on European builds). Writes the display list and moves position.
 */
void Menu_DrawLayeredMenuText(MenuBuildEntry *source, MenuOptionBox *position, MenuOptionBox *bounds, int flags) {
    MenuBuildEntry current;
    TextLayerMetrics first, second, third;
    int center;
    MenuBuildEntry *draw;
    center = (bounds->left + bounds->right) / 2;
    current = *source;
    current.type = 0;
    Menu_MeasureMenuText(&current, &first);
    current = *source;
    current.type = 1;
    current.resource = 0;
    Menu_MeasureMenuText(&current, &second);
    current = *source;
    current.type = 1;
    current.resource = 0;
    Menu_MeasureMenuText(&current, &third);
    current = *source;
    current.resource = 0;
    position->top += first.height;
    if (source->flags & 1) {
        position->left = center - (second.width + third.width) / 2;
    }
    position->left += third.width / 2;
    Menu_DrawMenuOptionSprite(&current, position, bounds, flags);
    current = *source;
    current.resource = 0;
    position->left += (source->selection * second.width) / 256 - third.width / 2;
    position->top += second.height / 2 - third.height / 2;
    Menu_DrawMenuOptionSprite(&current, position, bounds, flags);
    current = *source;
    if (source->flags & 1) {
        position->left = center - first.width / 2;
    }
    draw = &current;
    Menu_DrawStyledMenuText(draw, position, bounds, flags, RW_LOCALIZED_TEXT(*draw->strings, draw->strings, draw->strings, g_languageIndex), 0);
}
#endif

/**
 * Looks up an actor definition and stores a centred copy of it as the preview model of a menu entry.
 * @param entry Menu entry whose extra block is a MenuCharacterPreviewState; MUST have one.
 * @param id Actor definition kind to find, or -1 for any.
 * @param variant Definition character to match, or -1 for any.
 * @return Pointer to the preview model inside the entry's block, or null when no definition matches.
 * @behavior Searches g_world. On failure clears the preview active flag. On success records the kind, sets the
 * flag, copies the definition, zeroes its position and direction, sets its depth to 10240 and saves its size.
 */
static inline PreviewWidget *pakLoadModel_menuDrawmenumodel(MenuBuildEntry *entry, s32 id, s32 variant) {
    MenuCharacterPreviewState *owner = (MenuCharacterPreviewState *)entry->extra;
    PreviewWidget *source = (PreviewWidget *)Scene_FindActorDefinition(&g_world, id, variant);
    if (source == 0) {
        owner->active = 0;
        return 0;
    }
    owner->selection = id;
    owner->active = 1;
    owner->model = *source;
    owner->model.x = 0.0f;
    owner->model.y = 0.0f;
    owner->model.dx = 0.0f;
    owner->model.dy = 0.0f;
    owner->model.dz = 0.0f;
    owner->model.depth = 10240.0f;
    owner->size = owner->model.size;
    return &owner->model;
}
/* Draws a menu entry's 3D preview model: scales it to the menu screen, loads and places the model once, pulses the global opacity, picks the selected or idle update for the cursor's row, then draws it. */
/**
 * Head of the placed rectangle of a menu entry.
 * @behavior Preview drawing MUST highlight the entry whose index is selected.
 */
typedef struct PakMenuCursor {
    /** Entry index. @behavior MUST match the menu selection numbering. */
    s32 selection;
} PakMenuCursor;
/**
 * Draws the spinning 3D preview model of a menu entry, creating its actor on first use.
 * @param entry Menu entry with a preview block in extra and a MenuModelDefinition in table. Without an extra block
 * or an active preview nothing is drawn.
 * @param cursor Placed rectangle of the entry; only its entry index is read.
 * @param bounds Not read.
 * @param context Menu block that supplies the camera, selection and open fractions. MUST NOT be null.
 * @behavior Loads the projection matrix and scales the model to the camera view. Until entry flag 0x2000000 is set
 * it loads the model and initializes the actor, then sets the flag. Writes g_menuTintAlpha (pulsing, scaled by
 * openA * openB), selects the red or lit update routine by selection, may set the resource activity state, swaps
 * the model for preview kind 11, sets up the render mode, advances the yaw and draws the actor into the display
 * list.
 * @hazard A failed first load leaves the flag clear, so the lookup is retried on every frame while the preview
 * stays active.
 */
void Menu_DrawMenuModel(MenuBuildEntry *entry, PakMenuCursor *cursor, void *bounds, MenuBuildState *context) {
    CVector3 zero;
    CVector3 offset;
    CVector3 placed;
    CVector3 scaled;
    MenuCharacterPreviewState *widget, *selectedWidget;
    MenuModelDefinition *def;
    LevelActor *draw;
    PreviewWidget *link;
    f32 ratioX;
    f32 ratioY;
    f32 wobble, opacity;
    XPlus_FillMemory(&zero, 0, 12);
    selectedWidget = (MenuCharacterPreviewState *)entry->extra;
    if (selectedWidget == 0) return;
    widget = selectedWidget;
    def = (MenuModelDefinition *)entry->table;
    draw = &widget->actor;
    if (widget->active == 0) return;
    gSPMatrix(g_displayListCursor++, &((MenuModelScreen *)context->context)->matrices[g_lightingBufferIndex], G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    {
        MenuModelScreen *screen = (MenuModelScreen *)context->context;
        ratioX = screen->width / (f32)g_hudReferenceViewportWidth;
        ratioY = screen->height;
        scaled.x = def->scale.x * ratioX;
        scaled.z = def->scale.z * ratioX;
        ratioY /= (f32)g_hudReferenceViewportHeight;
        scaled.y = def->scale.y * ratioY;
    }
    widget->size = widget->model.size;
    link = 0;
    if (!(entry->flags & 0x2000000)) {
        link = pakLoadModel_menuDrawmenumodel(entry, def->model, def->variant);
    }
    offset = def->offset;
    offset.y = offset.y - widget->size * scaled.y * 0.8f;
    Graphu64_TransformPoint(&((MenuModelScreen *)context->context)->camera, &offset, &placed);
    if (link != 0 && !(entry->flags & 0x2000000)) {
        Gobjinst_InitializeActor(draw, -1, def->kind, g_defaultCameraSurfaceType, link, -1, 0,
                         ((MenuModelScreen *)context->context)->heading + RW_PI_F6, placed, 0,
                         def->scale, zero, 0);
        Gobjinst_DispatchActorTypeUpdate(draw);
        entry->flags |= 0x2000000;
    }
    wobble = Gu_Sinf((f32)(u32)((u32)g_gameLoopFrameCount * 10U) * (RW_PI_F6 / 180.0f)) + 1.0f;
    opacity = context->openA * context->openB;
    g_menuTintAlpha = (s32)(opacity * (wobble * 50.0f + 50.0f));
    if (context->selected == cursor->selection) {
        draw->update = (void *)((u32)Bound_DrawActorWithRedMenuEffect - 0x80000000U);
    } else {
        draw->update = (void *)((u32)Bound_DrawActorWithMenuLighting - 0x80000000U);
    }
    if (Cache_GetResourceActivityState() == 0) {
        Cache_SetResourceActivityState(1);
    }
    if (widget->selection == 11) {
        Scene_ChangeInstanceModel(&g_world, draw, g_characterModelIds[draw->definition->character], 1);
    }
    if (g_multiplayerItemRenderState != 4) {
        g_multiplayerItemRenderState = 4;
        gDPPipeSync(g_displayListCursor++);
        gDPSetCycleType(g_displayListCursor++, G_CYC_2CYCLE);
        gDPSetTexturePersp(g_displayListCursor++, G_TP_PERSP);
        gDPSetTextureFilter(g_displayListCursor++, G_TF_BILERP);
    }
    draw->scale = scaled;
    draw->position0 = placed;
    draw->referencePosition = placed;
    Gobjinst_RotatePoseMatrixBuffers(draw);
    draw->position0 = placed;
    draw->referencePosition = placed;
    Gobjinst_UpdateActorRootDisplacement(draw);
    draw->yaw = draw->yaw + def->rotationSpeed * literals_Scene_GetPlatformRoutePoint;
    draw->position0 = placed;
    draw->referencePosition = placed;
    Geometry_BeginModelBatch();
    Gobjinst_DrawVisibleCachedActor(draw, context->context);
    Geometry_FlushModelBatch();
}

/**
 * Gives the private block size a menu item needs; inline copy of Menu_GetMenuItemExtraSize.
 * @param definition Item definition; MUST NOT be null.
 * @return 1152 for item type 3, otherwise 0.
 * @behavior Reads only the item type.
 */
static inline s32 menuItemExtraSize_menuDrawmenumodel(MenuBuildItem *definition) {
    s32 size = 0;
    if (definition->type == 3) size = 1152;
    return size;
}
/**
 * Fills one live entry from its item definition and gives it the next private block.
 * @param entry Entry to fill; MUST NOT be null.
 * @param definition Item definition the entry copies; MUST NOT be null.
 * @param index Position of the entry in its menu.
 * @param menu Menu that owns the entry.
 * @param extra In and out cursor over the private blocks, advanced past the block taken.
 * @behavior Copies type, flags (with 0x1800000 added), position, colour bytes and resource, records the definition
 * and menu and sets selection to -1. A type 3 item takes 1152 bytes and has its preview marked active.
 */
static inline void initializeMenuEntry_menuDrawmenumodel(MenuBuildEntry *entry, MenuBuildItem *definition, s32 index, MenuBuildState *menu, u8 **extra) {
    entry->index = index;
    entry->type = definition->type;
    entry->flags = definition->flags | 0x1800000;
    entry->x = definition->x;
    entry->y = definition->y;
    entry->red = definition->red;
    entry->green = definition->green;
    entry->blue = definition->blue;
    entry->alpha = definition->alpha;
    entry->resource = definition->resource;
    entry->definition = definition;
    entry->selection = -1;
    entry->menu = menu;
    if (menuItemExtraSize_menuDrawmenumodel(definition) != 0) {
        entry->extra = *extra;
        if (definition->type == 3) ((struct MenuCharacterPreviewState *)*extra)->active = 1;
        *extra += menuItemExtraSize_menuDrawmenumodel(definition);
    }
}
/* Builds a menu in MENU's block from DEFINITION: copies the header, builds one entry per item with
   the private blocks packed after the entry array, stores the arguments, resets the eight highlight
   vertices of both banks from the default corner table, clears the input words, runs the definition's setup
   callback and then the setup callback of every entry whose item asks for one (flag 0x4000000). */
/**
 * Builds a menu in a preallocated block from its definition.
 * @param menu Block to fill; MUST hold the header, one entry per item and 1152 bytes per type 3 item.
 * @param allocation Cache node of the block, kept so the menu can be released.
 * @param definition Menu definition; MUST NOT be null and SHOULD outlive the menu.
 * @param returnDialog Dialog the menu returns to, stored in returnDialog; MAY be null.
 * @param player Player stored on the menu.
 * @param input Controller profile that drives the menu. MUST NOT be null; its button words are cleared.
 * @param extraArgument Value stored in extraArgument.
 * @param owner Message list of the camera that shows the menu; MUST NOT be null.
 * @behavior Copies selection, position and kind from the definition, builds the entries, resets fade, open state
 * and pulse, takes the list rotation as ownerSlot, builds both vertex banks from g_menuBoxCorners and clears the
 * input buttons, pressed buttons and second history word. It then starts the pulse, calls the definition initialize
 * callback and, for every entry whose item has flag 0x4000000, its activate callback. It does not link the menu
 * into the list.
 */
void Menu_InitializeMenu(MenuBuildState *menu, void **allocation, MenuBuildDefinition *definition, MenuBuildDefinition *returnDialog, struct Player *player, struct ControllerProfile *input, void *extraArgument, MessageList *owner) {
    u8 *extra;
    MenuBuildEntry *entry;
    s32 i, bank;
    menu->selected = definition->selected;
    menu->x = definition->x;
    menu->y = definition->y;
    menu->allocation = allocation;
    menu->entries = (MenuBuildEntry *)(menu + 1);
    menu->count = definition->count;
    /* Per-entry extra data follows the menu and its entry array in the same allocation. */
    extra = (u8 *)(menu + 1);
    extra += definition->count * sizeof(menu->entries[0]);
    i = 0;
    if (definition->count > 0) {
        do {
            initializeMenuEntry_menuDrawmenumodel(&menu->entries[i], &definition->items[i], i, menu, &extra);
        } while (++i < definition->count);
    }
    menu->definition = definition;
    menu->returnDialog = returnDialog;
    menu->player = player;
    menu->input = input;
    menu->extraArgument = extraArgument;
    menu->state = 0;
    menu->ownerSlot = owner->rotation;
    menu->fade = 0;
    menu->openA = 0;
    menu->openB = 0;
    menu->shadowEnabled = 1;
    menu->shadowSuppressed = 0;
    menu->context = Menu_GetListContext(owner);
    menu->owner = owner;
    for (bank = 0; bank < 2; bank++) {
        for (i = 0; i < 8; i++) {
            menu->vertices[bank][i].ob[0] = g_menuBoxCorners[i].x;
            menu->vertices[bank][i].ob[1] = g_menuBoxCorners[i].y;
            menu->vertices[bank][i].ob[2] = g_menuBoxCorners[i].z;
            menu->vertices[bank][i].cn[0] = g_menuBoxCorners[i].red;
            menu->vertices[bank][i].cn[1] = g_menuBoxCorners[i].green;
            menu->vertices[bank][i].cn[2] = g_menuBoxCorners[i].blue;
            menu->vertices[bank][i].cn[3] = 0xFF;
            menu->vertices[bank][i].tc[0] = 0;
            menu->vertices[bank][i].tc[1] = 0;
        }
    }
    input->buttons = 0;
    input->pressedButtons = 0;
    input->history[1] = 0;
    Menu_StopMenuPulse(menu);
    Menu_StartMenuPulse(menu);
    if (definition->initialize != 0) definition->initialize(menu, owner);
    i = menu->count;
    entry = menu->entries;
    while (--i != -1) {
        if (entry->definition->flags & 0x4000000) {
            if (entry->definition->activate != 0) entry->definition->activate(entry, menu, owner);
        }
        entry++;
    }
}

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)
const f32 g_pakMenuAnimationLimits[4] = {
    1.0f, 0.4f, 1.0f, 0.4f,
};
#endif

/* An entry stores its four neighbour steps in the colour bytes: red, green, blue and alpha hold the
   relative index to move to for directions 16, 17, 18 and 19. */
/**
 * Moves the selection along the current entry's direction link until it lands on a selectable entry.
 * @param menu Menu whose selection changes; MUST NOT be null.
 * @param dir Direction: 16 left, 17 right, 18 up, 19 down. Other values MUST NOT be passed.
 * @behavior Adds the signed offset stored in the entry's red, green, blue or alpha byte, wrapping to the other end
 * of the entry list. An entry reached with its 0x80000, 0x40000, 0x200000 or 0x100000 flag (matching left, right,
 * up, down) has its opposite link overwritten with the step back. Entries lacking flags 0x1800000 or an activate
 * callback are passed over.
 * @hazard Loops forever if the chain of links never reaches a selectable entry, for example through a zero link on
 * an unselectable one.
 */
void Menu_MoveMenuCursor(MenuBuildState *menu, u8 dir) {
    MenuBuildEntry *entry;
    s32 old;

    entry = &menu->entries[menu->selected];
    do {
        old = menu->selected;
        menu->selected += ((s8 *)&entry->red)[dir - 16];
        if (menu->selected < 0) {
            menu->selected = menu->count - 1;
        } else if (menu->selected >= menu->count) {
            menu->selected = 0;
        }
        entry = &menu->entries[menu->selected];
        old -= menu->selected;
        switch (dir) {
        case 16:
            if (entry->flags & 0x80000) {
                entry->green = old;
            }
            break;
        case 17:
            if (entry->flags & 0x40000) {
                entry->red = old;
            }
            break;
        case 18:
            if (entry->flags & 0x200000) {
                entry->alpha = old;
            }
            break;
        case 19:
            if (entry->flags & 0x100000) {
                entry->blue = old;
            }
            break;
        }
    } while ((entry->flags & 0x1800000) != 0x1800000 || entry->definition->activate == 0);
}

/* Update entry callbacks, animate opening/closing, and handle the selected entry. */
/**
 * Runs one frame of a menu: callbacks, open and close animation, controller input and activation.
 * @param menu Menu to update; MUST NOT be null.
 * @param context Value passed to the hold, update and activate callbacks (the owning list).
 * @return 1 once the closing animation has finished, otherwise 0.
 * @behavior Calls the definition hold callback and every entry update callback, advances fade and the pulse, and
 * steps state 0 (openA rises), 1 (openB rises), 2 (open), 3 (openB falls) and 4 (openA falls). In states 0 to 2 it
 * moves the cursor, or changes a type 2 slider by 2 within 0 to 255; in state 2 an A press, or left or right on a
 * flag 0x400000 entry, calls activate and starts closing unless it returns zero. An entry with flag 8 takes no
 * input.
 * @note A nonzero hold result jumps straight to state 4, skipping the openB fade. An entry without an activate
 * callback closes the menu when confirmed.
 */
s32 Menu_UpdateMenuEntries(MenuBuildState *menu, void *context) {
    s32 closeRequested = 0;
    MenuBuildEntry *entry;
    s32 i;
    s32 selectionFlags;
    s32 allowRepeat;
    s32 buttons;
    s32 state;
    MenuBuildItemCallback callback;
    MenuBuildHoldCallback hold = menu->definition->hold;
    if (hold != 0) {
        closeRequested = hold(menu, context);
    }
    i = menu->count;
    entry = menu->entries;
    while (--i != -1) {
        callback = entry->definition->update;
        if (callback != 0) {
            callback(entry, menu, context);
        }
        entry++;
    }
    entry = menu->entries + menu->selected;
    menu->fade += literals_Scene_GetPlatformRoutePoint;
    selectionFlags = entry->flags & 0x400000;
    Menu_StepSpriteFrame(menu);
    switch (menu->state) {
    case 0:
        menu->openA += literals_Scene_GetPlatformRoutePoint;
        if (menu->openA >= g_pakMenuAnimationLimits[0]) {
            menu->openA = g_pakMenuAnimationLimits[0];
            menu->state = 1;
        }
        break;
    case 1:
        menu->openB += literals_Scene_GetPlatformRoutePoint * g_menuPanelOpenRate;
        if (menu->openB >= g_menuPanelOpenLimit) {
            menu->openB = g_menuPanelOpenLimit;
            menu->state = 2;
        }
        break;
    case 3:
        menu->openB -= literals_Scene_GetPlatformRoutePoint * g_menuPanelCloseRate;
        if (menu->openB <= 0.0f) {
            menu->openB = 0.0f;
            menu->state = 4;
        }
        break;
    case 4:
        menu->openA -= literals_Scene_GetPlatformRoutePoint;
        if (menu->openA <= 0.0f) {
            menu->openA = 0.0f;
            return 1;
        }
        break;
    }
    state = menu->state;
    if (state >= 3) {
        return 0;
    }
    if (state < 0) {
        return 0;
    }
    if (closeRequested != 0) {
        menu->state = 4;
    }
    if (entry->flags & 8) {
        return 0;
    }
    allowRepeat = 1;
    if (entry->type == 2) {
        buttons = menu->input->buttons;
        if (buttons & 0x20202) {
            allowRepeat = 0;
            entry->selection -= 2;
            if (entry->selection < 0) {
                entry->selection = 0;
            }
        } else if (buttons & 0x40101) {
            entry->selection += 2;
            allowRepeat = 0;
            if (entry->selection >= 256) {
                entry->selection = 0xFF;
            }
        }
    }
    if (selectionFlags == 0) {
        if (Control_IsLeftPressed(menu->input) != 0) {
            Menu_MoveMenuCursor(menu, 16);
        }
        if (Control_IsRightPressed(menu->input) != 0) {
            Menu_MoveMenuCursor(menu, 17);
        }
    } else if (menu->input->buttons & 0x60303) {
        allowRepeat = 0;
    }
    if (allowRepeat != 0) {
        if (Control_IsNavUp(menu->input) != 0) {
            Menu_MoveMenuCursor(menu, 18);
        }
        if (Control_IsNavDown(menu->input) != 0) {
            Menu_MoveMenuCursor(menu, 19);
        }
    }
    if (menu->state != 2) {
        return 0;
    }
    if (Control_IsAButtonPressed(menu->input) != 0 ||
        (Control_IsLeftPressed(menu->input) != 0 && selectionFlags != 0) ||
        (Control_IsRightPressed(menu->input) != 0 && selectionFlags != 0)) {
        callback = entry->definition->activate;
        if (callback != 0 && callback(entry, menu, context) == 0) {
            return 0;
        }
        menu->state = 3;
    }
    return 0;
}

/* Lay out visible menu entries and draw their callbacks with a pulsing selection highlight. */
/**
 * Lays out the visible entries of a menu around the camera view centre and draws each through its draw callback.
 * @param menu Menu block; MUST NOT be null.
 * @param member Message list member of the camera that shows the menu.
 * @behavior Measures all entries with flag 0x800000 to find the block bounds, returning if they are empty. Each is
 * then placed relative to the block, except flag 0x20000000 entries which keep their own position at the view
 * origin, and flags 1, 2 and 4 centre, left-align or right-align it. The selected entry (unless kind 3 or flag 8)
 * gets a pulsing green box. Resets g_multiplayerItemRenderState and writes the display list.
 */
void Menu_DrawMenuEntries(struct MenuBuildState *menu, s8 *member) {
    CItemInfo bounds, metrics, placed;
    GameplayCamera *data;
    MenuBuildEntry *entry;
    s32 i;
    f32 centerX, centerY, top, bottom, alpha;

    data = Menu_GetListContext(member);
    bounds.left = 1024;
    bounds.right = -1024;
    bounds.m_Top = 1024;
    bounds.m_Bottom = -1024;
    metrics.width = 0;
    metrics.height = 0;
    metrics.left = 0;
    metrics.right = 0;
    metrics.m_Top = 0;
    metrics.m_Bottom = 0;
    for (i = 0; i < menu->count; i++) {
        entry = &menu->entries[i];
        if (entry->flags & 0x800000) {
            if (entry->flags & 0x20000000) {
                metrics.left = 1024;
                metrics.right = -1024;
                metrics.m_Top = 1024;
                metrics.m_Bottom = -1024;
                metrics.width = 0;
                metrics.height = 0;
            } else {
                Menu_MeasureMenuText(entry, &metrics);
            }
            bounds.left = bounds.left < metrics.left ? bounds.left : metrics.left;
            bounds.right = bounds.right > metrics.right ? bounds.right : metrics.right;
            bounds.m_Top = bounds.m_Top < metrics.m_Top ? bounds.m_Top : metrics.m_Top;
            bounds.m_Bottom = bounds.m_Bottom > metrics.m_Bottom ? bounds.m_Bottom : metrics.m_Bottom;
        }
    }
    bounds.width = bounds.right - bounds.left;
    bounds.height = bounds.m_Bottom - bounds.m_Top;
    if (bounds.width < 0 || bounds.height < 0) {
        return;
    }
    centerX = data->viewLeft + data->viewWidth * 0.5f + menu->x;
    centerY = data->viewTop + data->viewHeight * 0.5f + menu->y;
    bounds.left = centerX - bounds.width / 2;
    bounds.right = centerX + bounds.width / 2;
    bounds.m_Top = centerY - bounds.height / 2;
    bounds.m_Bottom = centerY + bounds.height / 2;
    metrics.width = 0;
    metrics.height = 0;
    metrics.left = 0;
    metrics.right = 0;
    metrics.m_Top = 0;
    metrics.m_Bottom = 0;
    g_multiplayerItemRenderState = -1;
    for (i = 0; i < menu->count; i++) {
        entry = &menu->entries[i];
        if (entry->flags & 0x800000) {
            metrics.entryIndex = i;
            if (entry->flags & 0x20000000) {
                Menu_MeasureMenuText(entry, &metrics);
                metrics.width = 0;
                metrics.height = 0;
                metrics.left = data->viewLeft;
                metrics.right = 0;
                metrics.m_Top = data->viewTop;
                metrics.m_Bottom = 0;
            } else {
                Menu_MeasureMenuText(entry, &metrics);
            }
            placed = metrics;
            if (!(entry->flags & 0x20000000)) {
                placed.left += bounds.left;
                placed.right += bounds.left;
                placed.m_Top += bounds.m_Top;
                placed.m_Bottom += bounds.m_Top;
            }
            if (entry->flags & 1) {
                placed.left = centerX - metrics.width / 2;
                placed.right = placed.left + metrics.width;
            }
            if (entry->flags & 2) {
                placed.left = bounds.left;
                placed.right = placed.left + metrics.width;
            }
            if (entry->flags & 4) {
                placed.right = bounds.right;
                placed.left = placed.right - metrics.width;
            }
            if (entry->flags & 0x800000) {
                if (menu->selected == i && entry->type != 3 && !(entry->flags & 8)) {
                    top = placed.m_Top;
                    bottom = placed.m_Bottom;
                    /* Preserve the highlight extent calculation and its float rounding. */
                    bottom = top + (bottom - top);
                    OnScreen_SetupFillMode();
                    alpha = menu->openA * menu->openB *
                        ((Gu_Sinf((f32)(u32)(g_gameLoopFrameCount * 10) * 0.017453294f) + 1.0f) * 50.0f + 50.0f);
                    if (entry->flags & 0x10) {
                        OnScreen_DrawBevelBox(placed.left - 4, top, placed.right + 4, bottom, 0, 0, 255, 0, 10, (u8)alpha);
                    } else {
                        OnScreen_DrawBevelBox(placed.left - 4, top, placed.right + 4, bottom, 0, 0, 255, 0, 10, (u8)alpha);
                    }
                    g_multiplayerItemRenderState = -1;
                }
                ((void (*)(MenuBuildEntry *, CItemInfo *, CItemInfo *, MenuBuildState *))entry->definition->resourceCallback)(entry, &placed, &bounds, menu);
            }
        }
    }
}

/**
 * Selects the font record for a text item's style bits, without the language offset.
 * @param text Text item whose flags bits 0x3FE0 pick the style; MUST NOT be null.
 * @return Pointer to g_menuFontStyles entry 0 to 8; no bit or more than one style bit selects entry 0.
 * @behavior Reads only the item flags.
 */
static __inline__ TextBoundsFont *textBoundsFont_pakMenuEntries(MenuBuildEntry *text) {
    s32 style = 0;
    switch ((u32)text->flags & 0x3FE0) {
    case 32: style = 0; break;
    case 64: style = 1; break;
    case 128: style = 2; break;
    case 0x100: style = 3; break;
    case 0x200: style = 4; break;
    case 0x400: style = 5; break;
    case 0x800: style = 6; break;
    case 0x1000: style = 7; break;
    case 0x2000: style = 8; break;
    default: style = 0; break;
    }
    return &g_menuFontStyles[style];
}
/* Draws the dark backing panel behind a menu: as wide as the screen, centred on the menu's anchor, and as
 * tall as a fraction of the screen height less a margin. The relative pass places it above the anchor, the
 * other below. Measures every entry first and draws nothing when the menu has no extent. */
/**
 * Draws a dark translucent band across the view behind a menu, at its bottom or at its top.
 * @param menu Menu block that supplies the entries, count, offsets, alpha and camera. MUST NOT be null.
 * @param text Item whose style picks a font that is then not used; MUST NOT be null.
 * @param relative Nonzero places the band at the bottom of the view, zero at the top.
 * @behavior Measures every entry and returns when the combined extent is negative. Otherwise it draws a box as wide
 * as the reference viewport, centred on the view plus menu->x, with a height of about 21.6 percent of the viewport
 * less 13 pixels (9 below 223 lines) and alpha menu->openA * 192. Writes the display list.
 */
void Menu_DrawMenuPanel(MenuBuildState *menu, MenuBuildEntry *text, s32 relative) {
    GameplayCamera *data = (GameplayCamera *)menu->context;
    TextBoundsFont *font = textBoundsFont_pakMenuEntries(text);
    CItemInfo panel;
    CItemInfo bounds;
    s32 i;
    f32 centerX;
    f32 height;
    s32 top;
    panel.left = 1024;
    panel.right = -1024;
    panel.m_Top = 1024;
    panel.m_Bottom = -1024;
    bounds.width = 0;
    bounds.height = 0;
    bounds.left = 0;
    bounds.right = 0;
    bounds.m_Top = 0;
    bounds.m_Bottom = 0;
    for (i = 0; i < menu->count; i++) {
        Menu_MeasureMenuText(&menu->entries[i], &bounds);
        panel.left = panel.left < bounds.left ? panel.left : bounds.left;
        panel.right = panel.right > bounds.right ? panel.right : bounds.right;
        panel.m_Top = panel.m_Top < bounds.m_Top ? panel.m_Top : bounds.m_Top;
        panel.m_Bottom = panel.m_Bottom > bounds.m_Bottom ? panel.m_Bottom : bounds.m_Bottom;
    }
    panel.width = panel.right - panel.left;
    panel.height = panel.m_Bottom - panel.m_Top;
    if (panel.width < 0 || panel.height < 0) {
        return;
    }
    centerX = data->viewLeft + data->viewWidth * 0.5f + menu->x;
    panel.width = SCREEN_WD;
    panel.left = centerX - panel.width / 2;
    panel.right = centerX + panel.width / 2;
    height = SCREEN_HT * 0.21621622f;
    if (SCREEN_HT >= 223) {
        height -= 13.0f;
    } else {
        height -= 9.0f;
    }
    if (relative != 0) {
        top = data->viewTop + (f32)SCREEN_HT + menu->y - height;
    } else {
        top = data->viewTop + menu->y;
    }
    panel.m_Top = top;
    panel.m_Bottom = top + height;
    panel.height = panel.m_Bottom - panel.m_Top;
    OnScreen_SetupFillMode();
    OnScreen_DrawBevelBox(panel.left, panel.m_Top, panel.right, panel.m_Bottom, 1, 0, 0, 0, 0, (u8)(u32)(menu->openA * 192.0f));
}

const char g_menuText[5] =
    "menu\000";

/* Loads a preview model into the widget state, resets its motion and remembers its original size. */






/**
 * Opens the dialog recorded in a menu, typically a menu's way back to its parent.
 * @param owner Message list that receives the menu; MUST NOT be null.
 * @param source Menu whose returnDialog is the dialog and whose player, input and extra argument are passed on; MUST
 * NOT be null.
 * @return The new menu, or null when the dialog is null or the allocation fails.
 * @behavior Allocates a cache block sized for the dialog's entries, builds the menu with the dialog's returnDialog,
 * prepends it to the list and advances the list rotation modulo 4.
 */
void *Menu_CreateMenuFromParameters(struct MessageList *owner, MenuBuildState *source) {
    MenuBuildDefinition *list = source->returnDialog;
    MenuBuildDefinition *returnDialog;
    struct Player *player;
    struct ControllerProfile *input;
    void *extraArgument;
    s32 size;
    s32 i;
    struct CacheResourceNode *block;
    void *first;

    if (list != 0) {
        returnDialog = list->returnDialog;
        player = source->player;
        input = source->input;
        extraArgument = source->extraArgument;
        size = list->count * 40 + 472;
        for (i = 0; i < list->count; i++) {
            s32 extra = 0;
            if (list->items[i].type == 3) {
                extra = 1152;
            }
            size += extra;
        }
        block = Cache_AllocateResource(0, size, 59, g_menuText);
        if (block == 0) {
            return 0;
        }
        first = block->data;
        if (first != 0) {
            Menu_InitializeMenu(first, (void **)block, list, returnDialog, player, input, extraArgument, owner);
            List_PrependIntrusive(owner, first);
            if (++owner->rotation >= 4) {
                owner->rotation = 0;
            }
            return first;
        }
    }
    return 0;
}

/**
 * Counts the characters in the first line of a menu item's text.
 * @param item Text item; MUST NOT be null.
 * @return Number of bytes before the first newline or terminator, or 0 when the text pointer is null.
 * @behavior Uses the run-time text for mode 5, otherwise the stored text (the current language entry on European
 * builds). Changes nothing itself.
 */
int Menu_CountLineChars(MenuBuildEntry *item) {
    u8 *p;
    int len;

    len = 0;
    if (item->type == 5) {
        p = Menu_GetDynamicItemText(item);
    } else {

#if defined(VERSION_EU) || defined(VERSION_EU_X)
p = item->strings[g_languageIndex];
#else
p = *item->strings;
#endif

    }
    while (p != 0 && *p != 0 && *p != '\n') {
        p++;
        len++;
    }
    return len;
}

/**
 * Draw callback for a menu item with a stored label.
 * @param object Item whose text field holds the string table; MUST NOT be null.
 * @param second Placed rectangle of the item, forwarded as entry.
 * @param third Bounds of the menu, forwarded and unused.
 * @param fourth Menu block, forwarded as the style panel.
 * @behavior Draws the label (the current language entry on European builds, otherwise the first) with
 * Menu_DrawStyledMenuText.
 */
void Menu_DrawMenuItemLabel(struct MenuBuildEntry *object, s32 second, s32 third, s32 fourth) {

#if defined(VERSION_EU) || defined(VERSION_EU_X)
Menu_DrawStyledMenuText(object, second, third, fourth, object->strings[g_languageIndex], 0);
#else
Menu_DrawStyledMenuText(object, second, third, fourth, *object->strings, 0);
#endif

}

/**
 * Draw callback for a menu item with per-language text; it does the same work as Menu_DrawMenuItemLabel.
 * @param object Item whose text field holds the string table; MUST NOT be null.
 * @param second Placed rectangle of the item, forwarded as entry.
 * @param third Bounds of the menu, forwarded and unused.
 * @param fourth Menu block, forwarded as the style panel.
 * @behavior Draws the text (the current language entry on European builds, otherwise the first) with
 * Menu_DrawStyledMenuText.
 */
void Menu_DrawLocalizedMenuItemText(struct MenuBuildEntry *object, s32 second, s32 third, s32 fourth) {

#if defined(VERSION_EU) || defined(VERSION_EU_X)
Menu_DrawStyledMenuText(object, second, third, fourth, object->strings[g_languageIndex], 0);
#else
Menu_DrawStyledMenuText(object, second, third, fourth, *object->strings, 0);
#endif

}

/**
 * Draw callback that shows the single character stored in a menu item.
 * @param object Item whose byte at offset 0x17, the low byte of the resource word, is the character.
 * @param second Placed rectangle of the item.
 * @param third Bounds of the menu, forwarded and unused.
 * @param fourth Menu block used as the style panel.
 * @behavior Builds a one-character string on the stack and draws it with Menu_DrawStyledMenuText.
 */
void Menu_DrawMenuCharacter(struct ObjectPakDrawMenuCharacter *object, s32 second, s32 third, s32 fourth) {
    u8 text[2];

    text[0] = object->character;
    text[1] = 0;
    Menu_DrawStyledMenuText(object, second, third, fourth, text, 0);
}

/**
 * Draw callback for a menu item whose text is produced at run time.
 * @param object Text item handed to the dynamic text lookup.
 * @param second Placed rectangle of the item.
 * @param third Bounds of the menu, forwarded and unused.
 * @param fourth Menu block used as the style panel.
 * @behavior Fetches the item's run-time text and draws it with Menu_DrawStyledMenuText in forced tile mode 6.
 */
void Menu_DrawDynamicMenuText(MenuBuildEntry *object, s32 second, s32 third, s32 fourth) {
#if defined(VERSION_DE)
    Menu_DrawStyledMenuText(object, second, third, fourth, Menu_GetDynamicItemText(object), 1);
#else
    Menu_DrawStyledMenuText(object, second, third, fourth,
#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
Menu_GetDynamicItemText
#else
Menu_GetGermanDynamicItemText
#endif
(object), 1);
#endif
}

/**
 * Changes which actor definition a preview entry shows.
 * @param widget Menu entry whose extra block is a MenuCharacterPreviewState; MUST NOT be null and MUST have one
 * (not checked).
 * @param selection Actor definition kind, or -1 for any.
 * @param kind Definition character, or -1 for any.
 * @return Pointer to the preview model in the entry's block, or null when no definition matches.
 * @behavior On failure clears the preview active flag. Otherwise it records the selection, sets the flag, copies
 * the definition with position and direction zeroed and depth 10240, and saves its size.
 */
PreviewWidget *Menu_SelectPreviewModel(MenuBuildEntry *widget,int selection,int kind) {
 MenuCharacterPreviewState *state=(MenuCharacterPreviewState *)widget->extra;
 PreviewWidget *model=Scene_FindActorDefinition(&g_world,selection,kind);
 if(!model){state->active=0;return 0;}
 state->selection=selection;
 state->active=1;
 state->model=*model;
 state->model.x=0;state->model.y=0;
 state->model.dx=0;state->model.dy=0;state->model.dz=0;
 state->model.depth=(10240.0f);
 state->size=state->model.size;
 return &state->model;
}

/* Returns the address sizeof(Profile) bytes into the block in an object, or null when the
   object has no block. */

/**
 * Locates the data that follows a Profile-sized region in a menu entry's private block.
 * @param object Menu entry; MUST NOT be null.
 * @return extra plus sizeof(Profile), or null when the entry has no private block.
 * @behavior Reads only object->extra.
 */
char *Menu_GetObjectDetailData(struct MenuBuildEntry *object) {
    char *result = 0;

    if (object->extra != 0) {
        result = (char *)object->extra + sizeof(Profile);
    }
    return result;
}

/* Computes a glyph advance using character widths and special spacing before T. */
/**
 * Gives the horizontal advance of one glyph, narrowing or widening particular letters.
 * @param ch Glyph code; only the low byte is used.
 * @param nextCh Following character, used to tighten L and A before t or T.
 * @param scale Base advance in pixels.
 * @param specialAdvance Advance in pixels for '$', '&' and '~'.
 * @return specialAdvance for those three glyphs, otherwise scale times 0.5 (I), 0.7 (L before T), 0.8 (A before T),
 * 1.2 (M), 0.4 (! and .) or 1.0; letters match in both cases.
 * @behavior Pure function with no side effects.
 */
f32 Menu_GetGlyphAdvance(s32 ch, u8 nextCh, f32 scale, f32 specialAdvance) {
    f32 factor;
    s32 cur;
    s32 nextA;
    s32 nextB;

    cur = ch & 0xFF;
    factor = 1.0f;
    switch (cur) {
    case 36:
    case 38:
    case 126:
        return specialAdvance;
    case 73:
    case 105:
        factor = 0.5f;
    default:
        break;
    case 76:
    case 108:
        nextA = nextCh & 0xFF;
        if ((nextA == 116) || (nextA == 84)) {
            factor = 0.7f;
        }
        break;
    case 65:
    case 97:
        nextB = nextCh & 0xFF;
        if ((nextB == 116) || (nextB == 84)) {
            factor = 0.8f;
        }
        break;
    case 77:
    case 109:
        factor = 1.2f;
        break;
    case 33:
    case 46:
        factor = 0.4f;
        break;
    }
    return factor * scale;
}

/* Sums the glyph advances that Menu_GetGlyphAdvance returns for each character pair of a string at the given scales, stopping at a newline, the end of the string or a null pointer. */
/**
 * Measures the pixel width of the first line of a string.
 * @param p String; may be null.
 * @param sx Base glyph advance in pixels.
 * @param sy Advance for the special glyphs '$', '&' and '~'.
 * @return Sum of glyph advances up to the terminator or newline, 0 for a null or empty string.
 * @behavior Reads the string only.
 */
f32 Menu_MeasureLine(u8 *p, f32 sx, f32 sy) {
    f32 total;
    u8 c;

    total = 0.0f;
    while (p != 0 && (c = *p) != 0 && c != '\n') {
        p++;
        total += Menu_GetGlyphAdvance(c, *p, sx, sy);
    }
    return total;
}

/* Returns whether Menu_CreateMenuFromParameters gives a non-zero answer for the third argument. */
/**
 * Activate callback that opens the dialog a menu has recorded and reports whether it did.
 * @param first Not read.
 * @param second Current menu, holding the recorded dialog.
 * @param third Message list that receives the new menu.
 * @return 1 when a menu was created (which closes the caller's menu), otherwise 0.
 * @behavior Calls Menu_CreateMenuFromParameters with the list and the menu.
 */
s32 Menu_TryCreateMenu(void *first, void *second, void *third) {
    return Menu_CreateMenuFromParameters(third, second) != 0;
}

/**
 * Callback stub that always reports zero.
 * @return 0.
 * @behavior Has no side effects.
 */
s32 Menu_ReturnZeroTemplateHook(void) {
    return 0;
}

/**
 * Reads the lock count word of the rules object wrapped by an outer record.
 * @param outer Record pointing at the rules object; it and its inner pointer MUST NOT be null.
 * @return The inner object's locked word.
 * @behavior Reads only.
 */
s32 Menu_GetInnerMenuLock(struct Outer *outer) {
    return outer->inner->locked;
}

/**
 * Moves a setting by one step according to the menu's controller input.
 * @param menu Menu whose input is tested; MUST NOT be null.
 * @param value Current value.
 * @param step Amount added or subtracted.
 * @param minimum Lowest allowed value.
 * @param maximum Highest allowed value.
 * @param wrap Nonzero jumps to the opposite end when the range is left, zero clamps.
 * @return The adjusted value within the range.
 * @behavior Left subtracts step, right or A adds it; both can apply in one call. The range check is applied even
 * without input. No memory is written.
 */
s32 Menu_AdjustValue(MenuBuildState *menu,s32 value,s32 step,s32 minimum,s32 maximum,s32 wrap) {
 if(((s32 (*)(s32))Control_IsLeftPressed)((s32)menu->input))value-=step;
 if(((s32 (*)(s32))Control_IsRightPressed)((s32)menu->input)||Control_IsAButtonPressed((s32)menu->input))value+=step;
 if(value<minimum) {
  value=minimum;if(wrap)value=maximum;
 } else if(value>maximum) {
  value=maximum;if(wrap)value=minimum;
 }
 return value;
}

/* Steps a menu value left or right with optional range wrapping. */

/**
 * Moves a setting left or right according to the menu's controller input.
 * @param menu Menu whose input is tested; MUST NOT be null.
 * @param value Current value.
 * @param step Amount added or subtracted.
 * @param minimum Lowest allowed value.
 * @param maximum Highest allowed value.
 * @param wrap Nonzero jumps to the opposite end when the range is left, zero clamps.
 * @return The new value.
 * @behavior Left subtracts step and then checks only the minimum; right adds step and then checks only the maximum.
 * Without input the value is returned unchanged even if out of range. No memory is written.
 */
s32 Menu_StepValue(MenuBuildState *menu, s32 value, s32 step, s32 minimum, s32 maximum, s32 wrap) {
    s32 stepped;
    s32 current;
    s32 result;

    current = value;
    if (((s32 (*)(s32))Control_IsLeftPressed)((s32)menu->input) != 0) {
        current -= step;
        if (current < minimum) {
            current = minimum;
            if (wrap != 0) {
                current = maximum;
            }
        }
    }
    result = current;
    if (((s32 (*)(s32))Control_IsRightPressed)((s32)menu->input) != 0) {
        stepped = current + step;
        result = stepped;
        if (maximum < stepped) {
            current = maximum;
            if (wrap != 0) {
                current = minimum;
            }
            result = current;
        }
    }
    return result;
}

/**
 * Initializes an empty menu list.
 * @param object MessageList to initialize; MUST NOT be null.
 * @behavior Empties the intrusive list with the previous link at node offset 0x1D0 and the next link at 0x1D4, and
 * zeroes the rotation.
 */
void Menu_InitMenuMessageList(void *object) {
    List_InitializeIntrusive(object, 464, 468);
    ((MessageList *)object)->rotation = 0;
}

/* Allocates a block sized for the entries of a list through Cache_AllocateResource, builds it with Menu_InitializeMenu from a zero and three arguments, registers it with List_PrependIntrusive and advances the owner's rotating counter below four, returning the block or zero. */
/**
 * Creates a menu from a definition and adds it to a message list.
 * @param parent Message list that receives the menu; MUST NOT be null.
 * @param list Menu definition; MUST NOT be null.
 * @param player Player stored on the menu.
 * @param controller Address of the controller profile that drives the menu.
 * @param extraArgument Stored on the menu.
 * @return The new menu, or null when the allocation fails.
 * @behavior Allocates a cache block sized for the entries, builds the menu with no return dialog, prepends it to
 * the list and advances the list rotation modulo 4.
 */
MenuBuildState *Menu_OpenDialog(void *parent, MenuBuildDefinition *list, struct Player *player, struct ControllerProfile *controller, void *extraArgument) {
    struct MessageList *owner;
    s32 size = list->count * sizeof(MenuBuildEntry) + sizeof(MenuBuildState);
    s32 i;
    struct CacheResourceNode *block;
    MenuBuildState *first;

    for (i = 0; i < list->count; i++) {
        s32 extra = 0;
        if (list->items[i].type == 3) {
            extra = 1152;
        }
        size += extra;
    }
    block = Cache_AllocateResource(0, size, 59, g_menuText);
    if (block == 0) {
        return 0;
    }
    first = block->data;
    if (first == 0) {
        return 0;
    }
    Menu_InitializeMenu(first, (void **)block, list, 0, player, controller, extraArgument, parent);
    List_PrependIntrusive(parent, first);
    owner = parent;
    if (++owner->rotation >= 4) {
        owner->rotation = 0;
    }
    return first;
}

/* Allocates a block sized for the entries of a list (forty bytes each plus 0x480 for every entry of type three, over a 0x1D8 header) through Cache_AllocateResource, builds it with Menu_InitializeMenu from four parameters, registers it with List_PrependIntrusive and advances the owner's rotating counter below four, returning the block or zero. */

/**
 * Creates a menu that inherits the return dialog, player, controller and extra argument from another menu.
 * @param owner Message list that receives the menu; MUST NOT be null.
 * @param source Menu whose return dialog, player, input and extra argument are inherited; MUST NOT be null.
 * @param list Menu definition; MUST NOT be null.
 * @return The new menu, or null when the allocation fails.
 * @behavior Allocates a cache block sized for the entries, builds the menu, prepends it to the list and advances
 * the list rotation modulo 4.
 */
MenuBuildState *Menu_CreateMenuFromTemplate(struct MessageList *owner, MenuBuildState *source, MenuBuildDefinition *list) {
    MenuBuildDefinition *returnDialog = source->returnDialog;
    struct Player *player = source->player;
    struct ControllerProfile *input = source->input;
    void *extraArgument = source->extraArgument;
    s32 size = list->count * sizeof(MenuBuildEntry) + sizeof(MenuBuildState);
    s32 i;
    struct CacheResourceNode *block;
    MenuBuildState *first;

    for (i = 0; i < list->count; i++) {
        s32 extra = 0;
        if (list->items[i].type == 3) {
            extra = 1152;
        }
        size += extra;
    }
    block = Cache_AllocateResource(0, size, 59, g_menuText);
    if (block == 0) {
        return 0;
    }
    first = block->data;
    if (first == 0) {
        return 0;
    }
    Menu_InitializeMenu(first, (void **)block, list, returnDialog, player, input, extraArgument, owner);
    List_PrependIntrusive(owner, first);
    if (++owner->rotation >= 4) {
        owner->rotation = 0;
    }
    return first;
}

/* Allocates a block sized for the entries of a list through Cache_AllocateResource, builds it with Menu_InitializeMenu from four parameters, registers it with List_PrependIntrusive and advances the owner's rotating counter below four, returning the block or zero. Adapted from Menu_CreateMenuFromTemplate with the return dialog taken from the source menu's definition. */

/**
 * Creates a child menu that records the parent's definition as its return dialog, so it can reopen the parent.
 * @param owner Message list that receives the menu; MUST NOT be null.
 * @param source Parent menu, whose definition, player, input and extra argument are read; MUST NOT be null.
 * @param list Menu definition; MUST NOT be null.
 * @return The new menu, or null when the allocation fails.
 * @behavior Allocates a cache block sized for the entries, builds the menu, prepends it to the list and advances
 * the list rotation modulo 4.
 */
MenuBuildState *Menu_AllocateMenu(struct MessageList *owner, MenuBuildState *source, MenuBuildDefinition *list) {
    MenuBuildDefinition *returnDialog = source->definition;
    struct Player *player = source->player;
    struct ControllerProfile *input = source->input;
    void *extraArgument = source->extraArgument;
    s32 size = list->count * sizeof(MenuBuildEntry) + sizeof(MenuBuildState);
    s32 i;
    struct CacheResourceNode *block;
    MenuBuildState *first;

    for (i = 0; i < list->count; i++) {
        s32 extra = 0;
        if (list->items[i].type == 3) {
            extra = 1152;
        }
        size += extra;
    }
    block = Cache_AllocateResource(0, size, 59, g_menuText);
    if (block == 0) {
        return 0;
    }
    first = block->data;
    if (first == 0) {
        return 0;
    }
    Menu_InitializeMenu(first, (void **)block, list, returnDialog, player, input, extraArgument, owner);
    List_PrependIntrusive(owner, first);
    if (++owner->rotation >= 4) {
        owner->rotation = 0;
    }
    return first;
}

/* Tears down every node of one list: walks it from the head, remembering each node's successor first,
   skips nodes in state 2 unless the list is the global one at g_matchEndingTeamWheelClose or the global list's flag is clear,
   and for each remaining node asks Menu_UpdateMenuEntries whether it may go. A node that may go has its
   optional finalize handler called, its input button state cleared, and is unlinked with List_RemoveIntrusive and
   its allocation released through Cache_ReleaseResource. */
/**
 * Updates every menu of a list and destroys those that have finished closing.
 * @param list Menu list; MUST NOT be null.
 * @behavior While g_matchEndingTeamWheelClose holds any menu, fully open (state 2) menus of other lists are not
 * updated. A menu whose update returns nonzero has its finalize callback run, its controller buttons cleared, is
 * unlinked and its cache block is released.
 */
void Menu_UpdateDialogList(MessageList *list) {
    MenuBuildState *node;
    MenuBuildState *next;
    struct ControllerProfile *state;

    node = (MenuBuildState *)list->head;
    while (node != 0) {
        next = node->next;
        if (!((node->state == 2) && (list != &g_matchEndingTeamWheelClose) && (g_matchEndingTeamWheelClose.flag != 0))) {
            if (Menu_UpdateMenuEntries(node, list) != 0) {
                if (node->definition->finalize != 0) {
                    node->definition->finalize(node, list);
                }
                state = node->input;
                state->buttons = 0;
                state->pressedButtons = 0;
                state->history[1] = 0;
                List_RemoveIntrusive(list, node);
                Cache_ReleaseResource(0, node->allocation);
            }
        }
        node = next;
    }
}

/**
 * Draws every menu of a list, oldest first, through each definition's draw callback.
 * @param owner Message list viewed so that head is its tail pointer; MUST NOT be null.
 * @behavior Starting at the oldest menu and following the previous links to the newest, calls the fifth word of
 * each menu's definition (the draw callback) with the menu and the list. The callback MUST be non-null.
 */
void Menu_DispatchMenuListCallback(struct MenuCallbackListOwner *owner) {
    struct MenuBuildState *node = owner->head;

    while (node != 0) {
        ((void (*)(struct MenuBuildState *, struct MenuCallbackListOwner *))node->definition->drawCallback)(node, owner);
        node = node->previous;
    }
}

/**
 * Counts the menus of a list that are not in their final closing state.
 * @param head Address of the list's head pointer; MUST NOT be null.
 * @return Number of menus whose state is not 4.
 * @behavior Walks the next links and changes nothing.
 */
int Menu_CountLiveNodes(struct CMenu_t **head) {
    MenuBuildState *node = (MenuBuildState *)*head;
    int count = 0;
    while (node != 0) {
        if (node->state != 4) {
            count++;
        }
        node = node->next;
    }
    return count;
}

/* Removes every item from a list until its head is null, running each item's optional callback, clearing three words of its state, unlinking it through List_RemoveIntrusive and releasing its resource through Cache_ReleaseResource. */

/* Returns the GameplayCamera that contains the given messageList member: callers pass the
   address of that member and get back the start of the enclosing structure. */
/**
 * Recovers the camera that embeds a message list.
 * @param member Address of the messageList member of a GameplayCamera.
 * @return Address of the enclosing GameplayCamera.
 * @behavior Subtracts the member offset; no memory is accessed.
 */
void *Menu_GetListContext(void *member) {
    return (char *)member - MEMBER_OFFSET(GameplayCamera, messageList);
}

/**
 * Destroys every menu in a list at once, without closing animations.
 * @param list Menu list; MUST NOT be null.
 * @behavior Repeatedly takes the head menu, runs its finalize callback, clears its controller buttons, unlinks it
 * and releases its cache block until the list is empty.
 */
void Menu_ClearMenuItemList(struct ListPakClearMenuItemList *list) {
    struct MenuBuildState *item;
    struct ControllerProfile *state;

next_item:
    {
        item = list->head;
        if (item == 0) {
            return;
        }
        if (item->definition->finalize != 0) {
            item->definition->finalize(item, (struct MessageList *)list);
        }
        state = item->input;
        state->buttons = 0;
        state->pressedButtons = 0;
        state->history[1] = 0;
        List_RemoveIntrusive(list, item);
        Cache_ReleaseResource(0, item->allocation);
        goto next_item;
    }
}

/**
 * Measures an entry's text line and discards the result.
 * @param object Menu entry with text in resource, or run-time text when its type is 5; MUST NOT be null.
 * @param scale Advance used for both normal and special glyphs.
 * @behavior Obtains the string (the current language entry on European builds) and calls Menu_MeasureLine. Nothing
 * is stored.
 * @note The measured width is thrown away, so the call has no lasting effect beyond the run-time text lookup.
 */
void Menu_MeasureMenuItemText(MenuBuildEntry *object, f32 scale) {
    void *target;

    if (object->type == 5) {
        target =
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
Menu_GetDynamicItemText
#else
Menu_GetGermanDynamicItemText
#endif
(object);
    } else {

#if defined(VERSION_EU) || defined(VERSION_EU_X)
        target = ((void **)object->resource)[g_languageIndex];
#else
        target = *(void **)object->resource;
#endif
    }
    Menu_MeasureLine(target, scale, scale);
}

/* Clears the pulse frame and the pulse-active flag of a menu entry; Menu_StartMenuPulse tests the flag. */
/**
 * Cancels the pulse animation of a menu.
 * @param object Menu; MUST NOT be null.
 * @behavior Zeroes pulseActive and pulseFrame.
 */
void Menu_StopMenuPulse(MenuBuildState *object) {
    object->pulseActive = 0;
    object->pulseFrame = 0;
}

/**
 * Starts the one-shot pulse animation of a menu.
 * @param object Menu; MUST NOT be null.
 * @behavior Sets pulseActive to 1 and pulseFrame to 0 unless a pulse is already running.
 */
void Menu_StartMenuPulse(MenuBuildState *object) {
    if (object->pulseActive == 0) {
        object->pulseActive = 1;
        object->pulseFrame = 0;
    }
}

/* Advances the pulse frame by the pulse-active step and clears both fields once the frame
   reaches 0x30. */
/**
 * Advances the pulse animation of a menu by one frame.
 * @param object Menu; MUST NOT be null.
 * @behavior Adds pulseActive to pulseFrame and clears both when the frame reaches 48.
 */
void Menu_StepSpriteFrame(MenuBuildState *object) {
    object->pulseFrame += object->pulseActive;
    if (object->pulseFrame >= 48) {
        object->pulseFrame = 0;
        object->pulseActive = 0;
    }
}

/* Folds the counter in an object into a triangle wave: values below 0x18 are
   returned as they are and the rest as 0x2F less the value. */
/**
 * Folds the pulse frame into a rising and falling ramp.
 * @param object Menu; MUST NOT be null.
 * @return pulseFrame when below 24, otherwise 47 minus pulseFrame.
 * @behavior Reads only.
 */
s32 Menu_GetMirroredMenuFrame(MenuBuildState *object) {
    s32 count = object->pulseFrame;

    if (count < 24) {
        return count;
    }
    return 47 - count;
}

/**
 * Draws the red pulse sprite of a menu at the top left of its camera view while the pulse runs.
 * @param e Menu whose context is a GameplayCamera; MUST NOT be null.
 * @behavior When pulseActive is nonzero, sets up sprite drawing with red colours and draws the mirrored frame of
 * resource 103, scaled by the view size over the reference viewport times 5 horizontally and 4 vertically. Writes
 * the display list.
 */
void Menu_DrawAnimatedMenuSprite(MenuBuildState *e) {
    s32 frame;
    Gfx *gfx;
    GameplayCamera *o;
    f32 w;
    f32 h;

    if (e->pulseActive != 0) {
        if (e->pulseFrame < 24) {
            frame = e->pulseFrame;
        } else {
            frame = 47 - e->pulseFrame;
        }
        OnScreen_SetupTextRendering();
        Geometry_SetModePreset(21);
        o = e->context;
        gfx = g_displayListCursor++;
        w = o->viewWidth;
        h = o->viewHeight;
        gDPSetEnvColor(gfx, 255, 0, 0, 255);
        gfx = g_displayListCursor++;
        gDPSetPrimColor(gfx, 0, 0, 224, 0, 0, 255);
        OnScreen_DrawSpriteResource(103, frame, ((GameplayCamera *)e->context)->viewLeft, ((GameplayCamera *)e->context)->viewTop,
                      w / (f32)g_hudReferenceViewportWidth * 5.0f, h / (f32)g_hudReferenceViewportHeight * 4.0f, 1);
    }
}

/* Returns 0x480 when the halfword a record starts with is 3, otherwise zero. */
/**
 * Gives the private block size that a menu item type needs.
 * @param record Address of the item type halfword; MUST NOT be null.
 * @return 1152 for type 3, otherwise 0.
 * @behavior Reads only.
 */
s32 Menu_GetMenuItemExtraSize(s16 *record) {
    if (*record == 3) {
        return 1152;
    }
    return 0;
}

/* Sets a field of the second argument when the halfword the first starts with
   is 3. */
/**
 * Marks the preview block of a type 3 menu item active.
 * @param record Address of the item type halfword; MUST NOT be null.
 * @param object Preview block; MUST NOT be null when the type is 3.
 * @behavior Sets object->active to 1 for type 3 and otherwise does nothing.
 */
void Menu_EnableMenuItemExtra(s16 *record, struct MenuCharacterPreviewState *object) {
    if (*record == 3) {
        object->active = 1;
    }
}

/**
 * Fills one menu item from its descriptor and reserves its private block.
 * @param w Item to fill; MUST NOT be null.
 * @param d Descriptor to copy; MUST NOT be null.
 * @param arena In and out cursor over private blocks, advanced by 1152 for type 3.
 * @param id Index of the item in its menu.
 * @param arg Owning menu, stored as an integer.
 * @behavior Copies type, flags (with 0x1800000 added), position, colour and value, records the descriptor, sets
 * index to -1 and, for type 3, assigns the block at the cursor and marks its preview active.
 */
void Menu_InitMenuItemFromDescriptor(CMenuItem *w, WidgetDescriptor *d, char **arena, int id, int arg) {
 int size; char *extra;
 w->id=id; w->type=d->type; w->flags=d->flags|0x1800000;
 w->x=d->x; w->y=d->y; w->r=d->r; w->g=d->g; w->b=d->b; w->a=d->a;
 w->value=d->value; w->desc=d; w->index=-1; w->m_pMenu=arg;
 size=0; if(d->type==3) size=1152;
 if(size) {
 w->extra=*arena;
 extra=*arena; if(d->type==3) ((struct MenuCharacterPreviewState *)(extra))->active=1;
 { int step=0; if(d->type==3) step=1152;
 *arena+=step; }
 }
}

/* The name and encoded-text cursors pass zero in the second slot.
 * The style index comes from the widget flags. */
/**
 * Selects the font style record for a menu entry's style bits.
 * @param widget Entry whose flags bits 0x3FE0 pick the style; MUST NOT be null.
 * @param unused Not read.
 * @return Pointer into g_menuFontStyles at style 0 to 8 (0 when none or several bits are set), plus g_languageIndex
 * * 9 on European builds.
 * @behavior Reads only.
 */
struct CMenuFontInfo_t *Menu_GetWidgetStyle(MenuBuildEntry *widget, s32 unused) {
 s32 index=0;
 switch((u32)widget->flags & 0x3fe0) {
 case 32: break;
 case 64: index=1; break;
 case 128: index=2; break;
 case 0x100: index=3; break;
 case 0x200: index=4; break;
 case 0x400: index=5; break;
 case 0x800: index=6; break;
 case 0x1000: index=7; break;
 case 0x2000: index=8; break;
 default: index=0; break;
 }
#if defined(VERSION_EU) || defined(VERSION_EU_X)
 index += g_languageIndex * 9;
#endif
 return &g_menuFontStyles[index];
}

#if defined(VERSION_US_REV1)
const float k_MenuPakFloatPairs[4] = {
    1.0f, 0.4f, 1.0f, 0.4f,
};
#endif
