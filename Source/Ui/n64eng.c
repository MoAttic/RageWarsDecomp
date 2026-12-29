#include "Common/record.h"
#include "Common/texture.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Ui/XFiles/x_stdio.h"
#include "N64eng/n64eng.h"
#include "Frontend/node.h"

void N64Eng_SetNumericWidgetValue(RecordN64EngCreateNumericWidget *widget, s32 value);

/**
 * Replaces a widget of the current screen with a numeric widget that displays its value through a child text
 * widget.
 * @behavior Allocates and zeroes 108 bytes, copies the source widget's header, sets kind 2917, points the child's
 *   text at the value buffer, starts at the minimum, puts the new widget in the source's place with the source as
 *   its child, sets the source's replacedMarker to -1 and redirects tree references to the new widget.
 * @param sourceResourceId Resource id of the widget to replace; low 16 bits used, MUST exist on the screen.
 * @param childResourceId Resource id of the text widget; low 16 bits used, MUST exist.
 * @param minimumValue Lowest value and the starting value.
 * @param maximumValue Highest value.
 * @param wrapEnabled Stored as the wrap flag used when the value is stepped.
 * @return The new numeric widget.
 * @hazard The allocation and both lookups are not checked for null.
 */
RecordN64EngCreateNumericWidget *N64Eng_CreateNumericWidget(s32 sourceResourceId, s32 childResourceId, s32 minimumValue, s32 maximumValue, s32 wrapEnabled) {
    RecordN64EngCreateNumericWidget *source;
    s32 context;
    RecordN64EngCreateNumericWidget *result;
    RecordN64EngCreateNumericWidget *child;

    source = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), sourceResourceId & 0xFFFF);
    context = Node_GetScreenData(GetMenuScreenOwner());
    result = Cache_AllocateMemory(108);
    XPlus_FillBytes(result, 0, 108);
    *(Header44 *)result = *(Header44 *)source;
    result->classId = 2917;
    *(InstanceHdr *)&result->fields_2C = *(InstanceHdr *)&source->fields_2C;
    child = Node_FindWidgetByResourceId((void*)context, childResourceId & 0xFFFF);
    result->childWidget = child;
    child->fields_2C[3] = (intptr_t)&result->valueText;
    result->maximumValue = maximumValue;
    result->minimumValue = minimumValue;
    result->value = 0;
    result->repeatCount = 0;
    result->wrapEnabled = wrapEnabled;
    N64Eng_SetNumericWidgetValue(result, minimumValue);
    result->stepState = 2;
    Node_WrapNodeInParent(source, result);
    source->replacedMarker = -1;
    Node_ReplaceNodeRefs(context, source, result);
    return result;
}

/**
 * Reads the value of a numeric widget.
 * @behavior No side effects.
 * @param object Numeric widget, MUST NOT be null.
 * @return The stored value.
 */
int N64Eng_GetNumericWidgetValue(void *object) {
    RecordN64EngCreateNumericWidget *record = object;
    return record->value;
}

/**
 * Sets the value of a numeric widget and updates its text.
 * @behavior Writes value and formats it as a decimal into valueText.
 * @param widget Numeric widget, MUST NOT be null.
 * @param value New value; not clamped to the widget's limits.
 */
void N64Eng_SetNumericWidgetValue(RecordN64EngCreateNumericWidget *widget, s32 value) {
    widget->value = value;
    XStdio_FormatBuffer(widget->valueText, g_numericWidgetValueFormat, value);
}

#if !(defined(VERSION_US_REV1))
#if defined(VERSION_DE)
const char g_numericWidgetValueFormat_N64eng[4] =
    "%d\000D";
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)
const unsigned char g_numericWidgetValueFormat_N64eng[] = {
    0x25, 0x64, 0x00,
#if defined(VERSION_US)
    /* Retained suffix 800C5CC3..800C5CD0 in the same object. */
    0x08, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x73, 0x5F, 0x43, 0x43,
#endif
#if defined(VERSION_EU)
    /* Retained suffix 800C6033..800C6040 in the same object. */
    0x08, 0x27, 0xBD, 0x00, 0x18, 0x44, 0x00, 0x00, 0x00, 0xBF, 0x80, 0x00, 0x00,
#endif
};
#endif
#endif

#if defined(VERSION_EU_X)
char s_NEngWEPURLINText[13] =
    "WE - PURLIN\000\000";
#endif

#if defined(VERSION_US_REV1)
const char k_N64engData[4] =
    "%d\000R";
#endif

#if defined(VERSION_DE)

__attribute__((section(".data.g_N64engData"))) char g_N64engData[12] = "ATA\\TScredDa";
#endif
