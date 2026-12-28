#include "video_data.h"
#include "saturn/scl.h"
#include "saturn/dma.h"

void SCL_CopyPlane(Uint16 surface, Uint16 plane, const void *src, Uint32 bytes)
{
    void *dst = SCL_GetPlaneAddress(surface, plane);

    DMA_ScuCopy(dst, src, bytes);
    while (DMA_ScuCopyResult() == DMA_CPU_BUSY) {
    }
}

void SCL_CopyPlaneData(Uint16 surface, Uint16 plane, const Uint16 *src)
{
    Uint32 offset;
    Uint16 count = 0;
    Uint16 updated = 0;
    Uint16 *dst;
    Uint16 base;
    Uint16 character;
    Sint16 pattern;
    Uint32 *out;
    const Uint32 *in;

    offset = (Uint32)SCL_GetPlaneAddress(surface, plane);
    offset = (offset - VDP2_VRAM_BASE) >> 5;
    switch (SCL_GetPlaneSize(surface)) {
    case SCL_PAGE_SIZE_1: count = 4096; break;
    case SCL_PAGE_SIZE_2: count = 8192; break;
    case SCL_PAGE_SIZE_8: count = 16384; break;
    }

    if (SCL_GetPatternSize(surface)) {
        const Uint16 *in16 = src;
        dst = (Uint16 *)SCL_GetSecondPlane(surface, plane);
        if (SCL_GetCharSize(surface)) {
            base = SCL_GetCharacterBase(surface) & 3;
            base |= (SCL_GetCharacterBase(surface) & 0x1C) << 10;
            if (SCL_GetFlipMode(surface))
                base &= 0x4003;
        } else {
            base = SCL_GetCharacterBase(surface) << 10;
            if (SCL_GetFlipMode(surface))
                base &= 0x7000;
        }

        do {
            /* Expand the character number before adding the plane offset.
             * Keep the base merge in each mode: sh-96q3 shares those tails. */
            if (SCL_GetCharSize(surface)) {
                if (SCL_GetFlipMode(surface)) {
                    character = 0xFFF & *in16;
                    character <<= 2;
                    character |= base;
                } else {
                    {
                        const volatile Uint16 *vsrc = in16;
                        pattern = *vsrc;
                    }
                    character = pattern & 0x3FF;
                    character <<= 2;
                    character |= base;
                }
            } else {
                if (SCL_GetFlipMode(surface)) {
                    character = 0xFFF & *in16;
                    character |= base;
                } else {
                    {
                        const volatile Uint16 *vsrc = in16;
                        pattern = *vsrc;
                    }
                    character = pattern & 0x3FF;
                    character |= base;
                }
            }
            character += offset;

            /* Preserve palette and flip bits when repacking the pattern. */
            if (SCL_GetCharSize(surface)) {
                if (SCL_GetFlipMode(surface))
                    *dst = (*in16 & 0xF000) | ((character >> 2) & 0xFFF);
                else
                    *dst = (*in16 & 0xFC00) | ((character >> 2) & 0x3FF);
            } else {
                if (SCL_GetFlipMode(surface))
                    *dst = (*in16 & 0xF000) | (character & 0xFFF);
                else
                    *dst = (*in16 & 0xFC00) | (character & 0x3FF);
            }

            /* Only the first pattern sets the shared upper bits. */
            if (!updated) {
                if (SCL_GetCharSize(surface)) {
                    if (SCL_GetFlipMode(surface))
                        character &= 0x4003;
                    character = ((character >> 10) & 0x1C) | (character & 3);
                } else {
                    if (SCL_GetFlipMode(surface))
                        character &= 0x7000;
                    character >>= 10;
                }
                SCL_SetCharacterBase(surface, character);
                updated++;
            }

            dst++;
            in16++;
        } while (--count);
    } else {
        /* Two-word patterns already carry the full character number. */
        out = (Uint32 *)SCL_GetSecondPlane(surface, plane);
        in = (const Uint32 *)src;
        do {
            *out++ = *in++ + offset;
        } while (--count);
    }
}
