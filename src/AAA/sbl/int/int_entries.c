#include "saturn/int.h"

/* The BIOS vector table addresses three-instruction stubs, not the user
 * callbacks. Each stub supplies its index to the shared SCU dispatcher. */
#include "saturn/int.h"

#define ENTRIES_4(n) INT_ScuEntries[n], INT_ScuEntries[(n) + 1], \
                     INT_ScuEntries[(n) + 2], INT_ScuEntries[(n) + 3]
#define ENTRIES_16(n) ENTRIES_4(n), ENTRIES_4((n) + 4), \
                      ENTRIES_4((n) + 8), ENTRIES_4((n) + 12)

const Uint16 *const g_scu_entry_table[256] = {
    ENTRIES_16(0x00), ENTRIES_16(0x10), ENTRIES_16(0x20), ENTRIES_16(0x30),
    ENTRIES_16(0x40), ENTRIES_16(0x50), ENTRIES_16(0x60), ENTRIES_16(0x70),
    ENTRIES_16(0x80), ENTRIES_16(0x90), ENTRIES_16(0xA0), ENTRIES_16(0xB0),
    ENTRIES_16(0xC0), ENTRIES_16(0xD0), ENTRIES_16(0xE0), ENTRIES_16(0xF0)
};
