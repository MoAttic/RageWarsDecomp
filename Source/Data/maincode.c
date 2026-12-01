#include "Data/rest_source_records.h"

/* Low-address targets for debugger Break codes 0x400 through 0x408.
 * The exception handler reads these words through jtbl_TrwExceptionBreakCodes. */
MaincodeEncodedWordsLayout k_Maincode = {
    { 2107448, 2107532, 2107544, 2106892, 2107556, 2107564, 2107708, 2107720, 2107748 }
};
