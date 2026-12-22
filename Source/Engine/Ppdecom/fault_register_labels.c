/* Register names in the embedded fault display occupy four bytes each.
 * The other European image supplies some of the slots from asset sections. */
#if defined(VERSION_EU)
const char g_faultExtendedModes[2][4] = { "UX", "SX" };
const char g_faultTlbShutdown[4] = "TS";
const char g_faultReverseEndian[4] = "RE";
const char g_faultReducedPower[4] = "RP";
const char g_faultRoundingModes[3][4] = { "RM", "RZ", "RN" };
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char g_faultMaskLabels[11][4] = {
    "KX", "IM1", "IM2", "IM3", "IM4", "IM5", "IM6", "IM7", "IM8", "DE", "CE"
};
const char g_faultCacheAndReset[2][4] = { "CH", "SR" };
const char g_faultBootVectors[4] = "BEV";
const char g_faultRegisterMode[4] = "FR";
const char g_faultCoprocessors[4][4] = { "CU0", "CU1", "CU2", "CU3" };

const struct {
    char flags[5][4];
    char enables[5][4];
    char inexact[20];
    char underflow[12];
    char overflow[12];
    char divisionByZero[20];
    char invalid[20];
    char unimplemented[24];
    char labels[7][4];
} g_faultFloatDiagnostics = {
    { "FI", "FU", "FO", "FZ", "FV" },
    { "EI", "EU", "EO", "EZ", "EV" },
    "Inexact operation", "Underflow", "Overflow", "Division by zero",
    "Invalid operation", "Unimplemented operation",
    { "C", "FS", ": ", "<", ",", ">\n", "   " }
};
#endif
