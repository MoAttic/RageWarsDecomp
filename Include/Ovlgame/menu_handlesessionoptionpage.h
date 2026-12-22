#ifndef OVLGAME_MENU_HANDLESESSIONOPTIONPAGE_H
#define OVLGAME_MENU_HANDLESESSIONOPTIONPAGE_H
#include "Ovlgame/confirming_controller.h"
struct Holder;
struct Holder {
    char pad[0x1C];
    struct MusicPreviewOwnerView *owner;
};

#include "Menu/sessionoptions.h"
#endif
