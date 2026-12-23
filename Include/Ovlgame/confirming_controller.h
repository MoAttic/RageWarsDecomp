#ifndef OVLGAME_CONFIRMING_CONTROLLER_H
#define OVLGAME_CONFIRMING_CONTROLLER_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Ai/Player/player_placeplayerforround.h"

struct MenuBuildEntry;
struct Holder;

struct ConfirmingControllerStatusView;
typedef struct ConfirmingControllerStatusView ConfirmingControllerStatusView;

extern void Confirming_SelectConfirmingController(struct MenuBuildEntry *menuOwner);

struct ConfirmingControllerStatusView;
/**
 * Player settings field that holds the confirmed flag.
 * @behavior The confirming controller step reads and clears the confirmed flag through this layout.
 */
struct ConfirmingControllerStatusView {
    char pad0[0x148];
    s8 confirmed;
};


#endif
