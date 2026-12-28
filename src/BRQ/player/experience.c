#include "baroque/sys.h"

/* 060635b8 */
Uint32 brq_experience_threshold(Uint16 level)
{
    Uint32 total;
    Uint16 i;

    if (level == 99)
        return 99999999;

    total = 0;
    i = 2;
    do {
        total += (Uint32)i * (i + i + i);
        i++;
    } while (--level);
    return total;
}
