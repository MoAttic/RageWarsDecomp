#ifndef ACHIEVE_ACHIEVE_ADVANCERESULTMODELPREVIEW_H
#define ACHIEVE_ACHIEVE_ADVANCERESULTMODELPREVIEW_H
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Common/frontend_clock_state.h"
#include "Common/menulistscreen.h"
#include "Common/runtime_declarations.h"
/**
 * Selection message screen of the results preview.
 * @behavior The results preview reads and writes its menu rules, started flag, reply counters and busy flag through this layout.
 */
struct SelectionMessageScreen {
    union ModelPreviewScreen preview;
};
extern void Achieve_AdvanceResultModelPreview(void);
#endif
