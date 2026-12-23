#ifndef MENU_BOUND_H
#define MENU_BOUND_H
#include "types.h"
#include "Common/particle_lighting.h"
#include "Menu/built_menu.h"
/**
 * Partial view of an actor object whose lighting record starts at offset 0x140.
 * @behavior Gives the red menu effect draw the lighting it replaces while the actor draws.
 */
struct ObjectItemsDrawActorWithRedMenuEffect {
    char pad[0x140];
    Shared_ParticleLighting view[1];
};
typedef struct ObjectItemsDrawActorWithRedMenuEffect ObjectItemsDrawActorWithRedMenuEffect;
extern void Bound_DrawActorWithMenuLighting(void *first, void *second, void *third);
extern void Bound_DrawActorWithRedMenuEffect(struct ObjectItemsDrawActorWithRedMenuEffect *object, void *context, void *lookup);
#endif
