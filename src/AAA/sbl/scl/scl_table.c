#include "saturn/scl.h"

#include "video_data.h"

void SCL_EnableAutoCopy(void)
{
    g_aaa_scl_process |= 0x8000;
}

void SCL_DisableAutoCopy(void)
{
    g_aaa_scl_process &= 0x7FFF;
}
