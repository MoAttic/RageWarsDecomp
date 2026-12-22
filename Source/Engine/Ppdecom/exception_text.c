/* The alternate build splits the player check between the diagnostics and
 * the asset segment. Its three four byte slices read "CIns", "Play", "CIns". */
#if defined(VERSION_EU)
const char g_particlePlayerCheck[64] = "CInstanceHdr__IsPlayer((CInstanceHdr *) pParticle->m_pSource)\000R_";
#elif defined(VERSION_EU_X)
const char g_particlePlayerCheck[4] = "CIns";
const char g_playerCheckPredicate[4] = "Play";
const char g_playerCheckCast[4] = "CIns";
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const struct {
    char sourcePath[48];
    char falseAssertion[6];
    char multiplayerSuffix[14];
    char dataCoherency[48];
    char watchpoint[24];
    char floatingPoint[40];
    char instructionCoherency[48];
    char trap[16];
    char overflow[32];
    char coprocessor[32];
    char reservedInstruction[32];
    char breakpoint[24];
    char systemCall[24];
    char dataBus[40];
    char instructionBus[44];
    char storeAddress[24];
    char loadAddress[44];
    char tlbStore[24];
    char tlbLoad[44];
    char tlbModification[28];
    char interrupt[12];
    char pendingInterrupts[8][4];
    char causeAndStatus[7][4];
} g_cpuExceptionText = {
    "C:/Projects/DM/n64/Source/Engine/ppdecom.cpp",
    "FALSE", "ON_MPLAYER",
    "Virtual coherency exception on data reference",
    "Watchpoint exception",
    "Floating point exception (see fpcsr)",
    "Virtual coherency exception on intruction fetch",
    "Trap exception",
    "Arithmetic overflow exception",
    "Coprocessor unusable exception",
    "Reserved instruction exception",
    "Breakpoint exception",
    "System call exception",
    "Bus error exception on data reference",
    "Bus error exception on instruction fetch",
    "Address error on store",
    "Address error on load or instruction fetch",
    "TLB exception on store",
    "TLB exception on load or instruction fetch",
    "TLB modification exception",
    "Interrupt",
    { "IP1", "IP2", "IP3", "IP4", "IP5", "IP6", "IP7", "IP8" },
    { "BD", "IE", "EXL", "ERL", "KER", "SUP", "USR" }
};
#endif
