#include "Menu/bound.h"
#include "Render/material_color_and_fog_views.h"
#include "Engine/Cinema/cinema.h"
#include "Menu/Pak/profile.h"
#include "Engine/Cache/list.h"
#include "Gobjinst/gobjinst_buildactortransform.h"
#include "Gobjinst/player_drawtintedplayer_data.h"
#include "Common/cache_allocateresource.h"
#include "Menu/menu.h"
#include "Menu/pak_load.h"
#include "Cache/cache_allocateresourceat.h"
#include "Menu/items.h"

#if defined(VERSION_DE) || defined(VERSION_US)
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
#if defined(VERSION_DE) || defined(VERSION_US)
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

#if defined(VERSION_DE) || defined(VERSION_US)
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
#if defined(VERSION_US)
char k_BoundEncodedWords[4] =
    "quR";
#endif
#if defined(VERSION_DE)
unsigned int k_boundFragment[1] = {
    0x00443518,
};
#endif

/**
 * Runs a menu's finalize callback, if any, then clears its controller's button state.
 * @param object Menu whose definition and input controller MUST be valid.
 * @behavior Calls definition->finalize(object) when set, then zeroes the controller's buttons, pressedButtons and
 * history[1]. The menu is not removed or released.
 */
void Items_InvokeHandlerAndClearItemState(struct MenuBuildState *object) {
    struct ControllerProfile *state;

    if (object->definition->finalize != 0) {
        ((void (*)(struct MenuBuildState *))object->definition->finalize)(object);
    }
    state = object->input;
    state->buttons = 0;
    state->pressedButtons = 0;
    state->history[1] = 0;
}



/**
 * Allocates a menu sized for a definition, initializes it and prepends it to a message list.
 * @param owner Message list that will own the menu.
 * @param list Dialog definition giving the entry count and entry types.
 * @param returnDialog Dialog the menu returns to; MAY be null.
 * @param b Player value stored in the menu.
 * @param c Controller profile address stored as the menu's input.
 * @param d Extra argument stored in the menu.
 * @return The new menu, or 0 when the allocation or its data pointer is null.
 * @behavior Allocates 472 bytes plus 40 per entry, plus 1152 per entry of type 3, from the resource cache; calls
 * Menu_InitializeMenu, links it into owner and advances owner->rotation modulo 4.
 */
void *Items_CreateMenu(struct MessageList *owner, MenuBuildDefinition *list, MenuBuildDefinition *returnDialog, struct Player *b, struct ControllerProfile *c, void *d) {
    s32 size = list->count * 40 + 472;
    s32 i;
    struct CacheResourceNode *block;
    void *first;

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
    Menu_InitializeMenu(first, (void **)block, list, returnDialog, b, c, d, owner);
    List_PrependIntrusive(owner, first);
    if (++owner->rotation >= 4) {
        owner->rotation = 0;
    }
    return first;
}

/**
 * Runs a menu's finalize callback, clears its controller's buttons, unlinks the menu and releases it.
 * @param list Message list that holds the menu.
 * @param item Menu to destroy; it MUST NOT be used after this call.
 * @behavior Calls definition->finalize(item, list) when set, zeroes the controller's buttons, pressedButtons and
 * history[1], removes the menu from list and releases its cache allocation.
 */
void Items_DestroyMenu(void *list, struct MenuBuildState *item) {
    struct ControllerProfile *state;

    if (item->definition->finalize != 0) {
        item->definition->finalize(item, list);
    }
    state = item->input;
    state->buttons = 0;
    state->pressedButtons = 0;
    state->history[1] = 0;
    List_RemoveIntrusive(list, item);
    Cache_ReleaseResource(0, item->allocation);
}

#if defined(VERSION_US_REV1)
/* Does nothing. Nothing in the cartridge image calls it or stores its address as a word. */
/**
 * Empty menu creation hook present in the US revision 1 build.
 * @behavior Does nothing.
 */
void Items_MenuCreationNoOpUsRevisionOne(void) {
}
#endif
