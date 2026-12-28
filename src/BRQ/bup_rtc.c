#include "saturn/types.h"
#include "baroque/sys.h"

unsigned int brq_save_checksum(const unsigned char *data, unsigned int size)
{
    unsigned int sum;

    data += 4;
    size -= 4;
    sum = 0;
    while (size != 0) {
        sum += *data++;
        size--;
    }
    return sum;
}

Uint32 bup_set_date_from_rtc(void)
{
    return bup_set_date_from_rtc_impl();
}
