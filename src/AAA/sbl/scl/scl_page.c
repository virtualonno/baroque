#include "video_data.h"
#include "saturn/scl.h"
#include "saturn/dma.h"

/* Whole pages can use DMA. A partial page keeps the source and VRAM
 * row strides independent. */
#define PAGE_SIZE(type, side) \
    offset = page * (side) * (side) * sizeof(type); \
    if (width == (side) && height == (side) && src_width == (side) && src_height == (side)) { \
        DMA_ScuCopy(dst + offset, src, (side) * (side) * sizeof(type)); \
        while (DMA_ScuCopyResult() == DMA_CPU_BUSY) { \
        } \
        return; \
    } \
    stride = (side)

#define COPY_PAGE(type) \
    type *row; \
    const type *source; \
    if (SCL_GetCharSize(surface)) { \
        PAGE_SIZE(type, 32); \
    } else { \
        PAGE_SIZE(type, 64); \
    } \
    row = (type *)(dst + offset); \
    source = src; \
    for (y = 0; y < height; y++) { \
        for (x = 0; x < width; x++) \
            row[x] = source[y * src_width + x]; \
        row += stride; \
    }

void SCL_CopyVram(void *dst, const void *src, Uint32 bytes)
{
    DMA_ScuCopy(dst, src, bytes);
    while (DMA_ScuCopyResult() == DMA_CPU_BUSY) {
    }
}

void SCL_CopyPageRect(Uint8 *dst, const void *src, Uint16 width, Uint16 height,
                  Uint16 src_width, Uint16 src_height, Uint16 surface, Uint16 page)
{
    Uint16 x, y, stride;
    Uint32 offset;

    switch (SCL_GetPlaneSize(surface)) {
    case SCL_PAGE_SIZE_1:
        if (page > 0)
            return;
        break;
    case SCL_PAGE_SIZE_2:
        if (page > 1)
            return;
        break;
    case SCL_PAGE_SIZE_4:
        return;
    case SCL_PAGE_SIZE_8:
        if (page > 3)
            return;
        break;
    default:
        return;
    }
    if (SCL_GetPatternSize(surface)) {
        COPY_PAGE(Uint16);
    } else {
        COPY_PAGE(Uint32);
    }
}
