#include "saturn/types.h"
#include "baroque/sys.h"

Uint32 bup_set_date_from_rtc(void)
{
    return bup_set_date_from_rtc_impl();
}
