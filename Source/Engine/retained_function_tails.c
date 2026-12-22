#if defined(VERSION_EU)
#include "Common/packed_callback_symbols.h"

/* Single words between a return delay slot and the next prologue.
 * The packed menu address is the one in the EU retail map. */
const char *const g_retainedMenuLabelAddress = addrLow_Menu_DrawMenuItemLabel;
const char g_retainedAnnoTag[4] = "ANNO";
#endif
