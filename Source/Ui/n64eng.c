#include "Common/record.h"
#include "Common/texture.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Ui/XFiles/x_stdio.h"
#include "N64eng/n64eng.h"

void N64Eng_SetNumericWidgetValue(RecordN64EngCreateNumericWidget *widget, s32 value);

/**
 * Replaces a widget with a numeric widget of kind 2917 that shows its value in a child text widget, within a minimum and maximum, optionally wrapping.
 * @param sourceResourceId resource id of the widget replaced.
 * @param childResourceId resource id of the child widget that shows the value.
 * @param minimumValue lowest value.
 * @param maximumValue highest value.
 * @param wrapEnabled nonzero wraps at the ends.
 * @return the new numeric widget.
 * @behavior Swaps the source widget for a new numeric widget that starts at the minimum and drives the child text widget. The new widget takes the source's place in the screen tree.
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
 * Returns the current value of a numeric widget.
 * @param object numeric widget.
 * @return the value.
 * @behavior Reports the number the widget currently holds without changing it.
 */
int N64Eng_GetNumericWidgetValue(void *object) {
    RecordN64EngCreateNumericWidget *record = object;
    return record->value;
}

/**
 * Stores a numeric widget's value and formats it into its text buffer.
 * @param widget numeric widget.
 * @param value value to store.
 * @behavior Changes the number the widget holds and refreshes the text it shows to match.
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
