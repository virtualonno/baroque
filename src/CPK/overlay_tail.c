#include "saturn/types.h"

/* Unreferenced fill between the end of __mulsi3 and the overlay's
 * 32-byte-aligned initialized data. It is not zeroed in CPK.BIN. */
const Uint32 g_cpk_text_alignment[3] = { 0x753c83c6, 0x02803e09, 0x750d8d56 };
