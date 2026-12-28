#include "saturn/cpk.h"

Sint32 CPK_PreloadHeader(CpkHn hn)
{
    Sint32 size, loaded;

    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return 0;
    }
    size = 2048;
    loaded = (*hn)->fn_preload(hn, size);
    if (loaded <= 0) {
        return loaded;
    }
    size = (cpk_mng_get_header(hn)->header_size >> 4) - size;
    size = (size + 2047) / 2048 * 2048;
    loaded += (*hn)->fn_preload(hn, size);
    return loaded;
}
