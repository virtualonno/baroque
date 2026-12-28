#include "saturn/cpk.h"

/* A row strictly inside the ring needs no wrap checks. A row ending at
 * the boundary takes the slow path so the next row starts at ring_start. */
Sint32 cpk_copy_raw_frame(Uint8 *src, void *dst, Sint32 line_size, Uint32 in_depth,
                          Sint32 out_depth, Uint32 height, Uint32 width, Uint8 *ring_start,
                          Uint8 *ring_end)
{
    Uint32 x, y, skip, pixel;

    if (!dst) {
        return 0;
    }
    if ((Uint8)in_depth == 24) {
        if (out_depth == 8) {
            Uint8 *out = dst;

            skip = line_size - width;
            for (y = 0; y < height; y++) {
                if (src + width * 3 < ring_end) {
                    for (x = 0; x < width; x++) {
                        src++;
                        pixel = *src++ * 2;
                        pixel += *src++;
                        *out++ = pixel >> 2;
                    }
                } else {
                    for (x = 0; x < width; x++) {
                        src++;
                        if (src >= ring_end) {
                            src = ring_start;
                        }
                        pixel = *src++ * 2;
                        if (src >= ring_end) {
                            src = ring_start;
                        }
                        pixel += *src++;
                        if (src >= ring_end) {
                            src = ring_start;
                        }
                        *out++ = pixel >> 2;
                    }
                }
                out += skip;
            }
        } else if (out_depth == 15) {
            Uint16 *out = dst;

            skip = (line_size - width * 2) / 2;
            for (y = 0; y < height; y++) {
                if (src + width * 3 < ring_end) {
                    for (x = 0; x < width; x++) {
                        pixel = 0x8000;
                        pixel |= (*src++ >> 3);
                        pixel |= (*src++ >> 3) << 5;
                        pixel |= (*src++ >> 3) << 10;
                        *out++ = pixel;
                    }
                } else {
                    for (x = 0; x < width; x++) {
                        pixel = 0x8000;
                        pixel |= (*src++ >> 3);
                        if (src >= ring_end) {
                            src = ring_start;
                        }
                        pixel |= (*src++ >> 3) << 5;
                        if (src >= ring_end) {
                            src = ring_start;
                        }
                        pixel |= (*src++ >> 3) << 10;
                        if (src >= ring_end) {
                            src = ring_start;
                        }
                        *out++ = pixel;
                    }
                }
                out += skip;
            }
        } else {
            Uint32 *out = dst;

            skip = (line_size - width * 4) / 4;
            for (y = 0; y < height; y++) {
                if (src + width * 3 < ring_end) {
                    for (x = 0; x < width; x++) {
                        pixel = 0x80000000UL;
                        pixel |= *src++;
                        pixel |= *src++ << 8;
                        pixel |= *src++ << 16;
                        *out++ = pixel;
                    }
                } else {
                    for (x = 0; x < width; x++) {
                        pixel = 0x80000000UL;
                        pixel |= *src++;
                        if (src >= ring_end) {
                            src = ring_start;
                        }
                        pixel |= *src++ << 8;
                        if (src >= ring_end) {
                            src = ring_start;
                        }
                        pixel |= *src++ << 16;
                        if (src >= ring_end) {
                            src = ring_start;
                        }
                        *out++ = pixel;
                    }
                }
                out += skip;
            }
        }
    } else if ((Uint8)in_depth == 15) {
        Uint16 *out = dst;
        Sint32 sample;
        Uint16 color;

        skip = (line_size - width * 2) / 2;
        for (y = 0; y < height; y++) {
            if (src + width * 2 < ring_end) {
                for (x = 0; x < width; x++) {
                    sample = *(SaturnUint16Alias *)src;
                    color = sample;
                    sample = color | (Sint16)0x8000;
                    *out++ = sample;
                    src += 2;
                }
            } else {
                for (x = 0; x < width; x++) {
                    sample = *(SaturnUint16Alias *)src;
                    color = sample | 0x8000;
                    *out++ = color;
                    src += 2;
                    if (src >= ring_end) {
                        src = ring_start;
                    }
                }
            }
            out += skip;
        }
    } else if ((Uint8)in_depth == 8) {
        Uint8 *out = dst;

        skip = line_size - width;
        for (y = 0; y < height; y++) {
            if (src + width < ring_end) {
                for (x = 0; x < width; x++) {
                    *out++ = *src++;
                }
            } else {
                for (x = 0; x < width; x++) {
                    *out++ = *src++;
                    if (src >= ring_end) {
                        src = ring_start;
                    }
                }
            }
            out += skip;
        }
    }
    return 0;
}
