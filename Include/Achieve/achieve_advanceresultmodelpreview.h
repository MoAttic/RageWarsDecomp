#ifndef ACHIEVE_ACHIEVE_ADVANCERESULTMODELPREVIEW_H
#define ACHIEVE_ACHIEVE_ADVANCERESULTMODELPREVIEW_H
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Common/frontend_clock_state.h"
#include "Common/menulistscreen.h"
#include "Common/runtime_declarations.h"

/**
 * Results preview screen read through its selection message fields.
 * @behavior Handlers MUST reset the first two rows and the selection when the message starts over.
 */
struct SelectionMessageScreen {
    union ModelPreviewScreen preview; /* the whole results preview allocation */
};
extern void Achieve_AdvanceResultModelPreview(void);
#endif
