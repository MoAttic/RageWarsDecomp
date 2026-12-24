#ifndef COMMON_RG_H
#define COMMON_RG_H
#include "types.h"
struct MenuOptionLabel;
/**
 * A menu entry read for its flags and its text.
 * @behavior Option rows MUST change their label and availability through this layout.
 */
struct MenuOptionLabel {
    /** Index of the entry. @behavior The menu builder MUST set it. */
    s32 index;
    /** Entry type. @behavior Builders MUST copy it from the item. */
    s16 type;
    /** Draw and selection flags. @behavior Rows MUST be lit or dimmed through them. */
    s32 flags;
    /** Horizontal position. @behavior Drawing MUST place the entry with it. */
    s16 x;
    /** Vertical position. @behavior Drawing MUST place the entry with it. */
    s16 y;
    /** Red, green, blue and alpha. @behavior Drawing MUST tint the entry with them. */
    u8 color[4];
    /** Text slot of the label. @behavior Option rows MUST point it at the label to show. */
    s32 *text;
};


extern char *g_menuToggleChargeDartRifleEnabledText;
extern char *g_menuToggleChargeDartRifleDisabledText;
extern char *g_menuToggleFirestormEnabledText;
extern char *g_menuToggleFirestormDisabledText;
extern char *g_menuToggleAssaultRifleEnabledText;
extern char *g_menuToggleAssaultRifleDisabledText;
extern char *g_menuTogglePlasmaRifleEnabledText;
extern char *g_menuTogglePlasmaRifleDisabledText;
extern char *g_menuToggleCerebralBoreEnabledText;
extern char *g_menuToggleCerebralBoreDisabledText;
extern char *g_menuToggleGrenadeLauncherEnabledText;
extern char *g_menuToggleGrenadeLauncherDisabledText;
extern char *g_menuToggleScorpionLauncherEnabledText;
extern char *g_menuToggleScorpionLauncherDisabledText;
extern char *g_menuToggleTorpedoLauncherEnabledText;
extern char *g_menuToggleTorpedoLauncherDisabledText;
#endif
