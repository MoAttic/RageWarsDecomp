#include "Multi/initial.h"
#include "../../Sdk/Include/Audio/sprintf.H"

/**
 * Reads the variable's value by its runtime type, scales it and formats it with the optional name.
 * @param widget Debug widget whose field supplies the getter, type, scale and name.
 * @return The shared label buffer holding the formatted text.
 * @behavior The label of a debug variable shows its current value, scaled, with its name when it has one.
 */
char *Multi_FormatTypedMenuVariable(Shared_DebugWidget *widget) {
    Shared_DebugField *field = widget->field;
    void *value = field->get();
    f32 number;
    switch (field->type) {
    default: number = 0.0f; break;
    case 0: { f32 *p = value; number = *p; break; }
    case 3: { s8 *p = value; number = *p; break; }
    case 4: { s16 *p = value; number = *p; break; }
    case 1:
    case 2:
    case 5: { s32 *p = value; number = *p; break; }
    case 6: { u8 *p = value; number = *p; break; }
    case 7: { u16 *p = value; number = *p; break; }
    case 8: { u32 *p = value; number = (f64)*p; break; }
    }
    number /= field->scale;
    Libc_FormatString(g_debugVariableValueBuffer, g_debugVariableValueFormat, (f64)number);
    if (field->name != 0) {
        Libc_FormatString(g_debugVariableLabelBuffer, g_debugVariableNamedFormat, field->name, g_debugVariableValueBuffer);
    } else {
        Libc_FormatString(g_debugVariableLabelBuffer, g_debugVariableUnnamedFormat, g_debugVariableValueBuffer);
    }
    return g_debugVariableLabelBuffer;
}

/**
 * Steps the variable by its step on left or right input, clamps it to its range and stores it back by type.
 * @param widget Menu variable view holding the variable descriptor.
 * @param menuInput Menu input whose buttons select the direction.
 * @return Always 0.
 * @behavior Left and right presses change the debug variable by its step within its limits.
 */
s32 Multi_AdjustTypedMenuVariable(struct MenuBuildEntry *widget, Shared_MenuInput *menuInput) {
    void *writeValue;
    void *readValue;
    f32 unusedFloatValue;
    f32 unusedFloatResult;
    f32 adjustedValue;
    f64 unusedDoubleValue;
    s32 unusedComparison;
    u32 readValueType;
    u32 writeValueType;
    struct Variable *readDescriptor;
    struct Variable *writeDescriptor;

    readDescriptor = widget->variable;
    readValue = readDescriptor->accessor();
    readValueType = readDescriptor->valueType;
    switch (readValueType) {
    default:
        adjustedValue = 0.0f;
        break;
    case 0:
        adjustedValue = *(float *)readValue;
        break;
    case 3:
        adjustedValue = (f32) *(signed char *)readValue;
        break;
    case 4:
        adjustedValue = (f32) *(short *)readValue;
        break;
    case 1:
    case 2:
    case 5:
        adjustedValue = (f32) *(int *)readValue;
        break;
    case 6:
        adjustedValue = (f32) *(unsigned char *)readValue;
        break;
    case 7:
        adjustedValue = (f32) *(unsigned short *)readValue;
        break;
    case 8:
        adjustedValue = (float)*(unsigned int *)readValue;
        break;
    }
    if (((s32 (*)(s32))Control_IsLeftPressed)(menuInput->buttons) != 0) {
        adjustedValue -= readDescriptor->step;
        if (adjustedValue < readDescriptor->minimum) adjustedValue = readDescriptor->minimum;
    } else if (((s32 (*)(s32))Control_IsRightPressed)(menuInput->buttons) != 0) {
        adjustedValue += readDescriptor->step;
        if (adjustedValue > readDescriptor->maximum) adjustedValue = readDescriptor->maximum;
    }
    writeDescriptor = widget->variable;
    writeValue = writeDescriptor->accessor(widget);
    writeValueType = writeDescriptor->valueType;
    switch (writeValueType) {
    case 0: *(float *)writeValue = adjustedValue; break;
    case 3: *(signed char *)writeValue = (int)adjustedValue; break;
    case 4: *(short *)writeValue = (int)adjustedValue; break;
    case 1: case 2: case 5: *(int *)writeValue = adjustedValue; break;
    case 6: *(unsigned char *)writeValue = (unsigned int)adjustedValue; break;
    case 7: *(unsigned short *)writeValue = (unsigned int)adjustedValue; break;
    case 8: *(unsigned int *)writeValue = adjustedValue; break;
    }
    return 0;
}

const char g_debugVariableValueFormat[] = "%3.2f";
char g_debugVariableNamedFormat[] = "%s %s";
#if defined(VERSION_EU) || defined(VERSION_US)
const char g_debugVariableUnnamedFormat[4] = "%s";
#else
const char g_debugVariableUnnamedFormat[] = "%s";
#endif
