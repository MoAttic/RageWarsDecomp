#ifndef FX_H
#define FX_H
#include "types.h"
#include "Common/effectcontribution.h"
#include "Render/ribbon_draw.h"
#include "Render/animation_frame_and_ribbon_views.h"
#include "Common/hud_effects.h"
#include "System/timed_effect_and_item_menu_views.h"

struct GameImage;
struct GameSprite;
struct Morph;
struct RibbonSegment;
/**
 * Scratch space with a seven float matrix.
 * @behavior The effect drawing builds its matrix in the scratch after a leading gap.
 */
typedef struct {
    char padding[144]; /* leading stack space that no code reads or writes */
    f32 matrix[7]; /* floats the red particle quad draw sets and never reads back */
} DrawMatrixScratch;

extern void Fx_ApplyEffectContribution(struct Animator *effectContribution);
extern void Fx_SetAnimatorScript(void *animator, int scriptAddress);

void Linked_BuildColoredRibbonVertices(struct RibbonActor *actor, struct RibbonSegment *clock, Vtx *vertices, struct Morph *morph);

extern void Fx_ConfigureSpriteImage(struct GameImage * image, struct GameImage * texture, struct GameSprite * GameSprite);
/**
 * Game image with its header and data.
 * @behavior The sprite code reads the header, the two data pointers and the flags of an image through this layout.
 */
typedef struct GameImage {
    u8 pad0[8]; /* 0x00: not read by the sprite code */
    struct ImageHeader *header; /* 0x08: image header with the pixel data behind it */
    s32 primaryData; /* 0x0C: address of the first image plane */
    s32 secondaryData; /* 0x10: address of the second image plane */
    u8 pad14[0x3C - 0x14]; /* 0x14: not read by the sprite code */
    s32 flags; /* 0x3C: bit 1 is set when the second plane is separate */
} GameImage;

struct RibbonActor;
struct CROMSwoosh_t;
extern s32 Fx_SelectAnimationFrame(struct RibbonActor *state, struct CROMSwoosh_t *definition, s32 *frame_count);
#endif
