#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"

#define SHADE_INDEX 0x3f0000UL
#define SHADE_BLEND 0x400000UL
#define SHADE_DIRTY 0x800000UL

/* 06071f88 */
void brq_reset_shade_cache(void)
{
    g_brq_shade_cache[0].complete = g_brq_shade_cache[0].pending =
        g_brq_shade_cache[1].complete = g_brq_shade_cache[1].pending = 0;
}

/* 06071fa0 */
void brq_set_lighting(Uint16 enabled)
{
    if (enabled) {
        g_brq_lighting_phase = 0xa000;
    } else {
        g_brq_lighting_phase = 0;
    }
}

/* 06071fc4 */
void brq_toggle_lighting(void)
{
    Uint32 *cell;

    g_brq_lighting_phase ^= 0x8000;
    cell = g_brq_floor_grid;
    do {
        if ((*cell & 0xff0000) != 0xff0000) {
            *cell |= SHADE_DIRTY;
        }
        cell++;
    } while (cell < &g_brq_floor_grid[4096]);
}

/* 0607200c */
void brq_step_lighting(Uint16 step)
{
    if (g_brq_lighting_phase & 0x8000) {
        if ((g_brq_lighting_phase & 0x3fff) < 0x2000) {
            g_brq_lighting_phase += step;
            if ((g_brq_lighting_phase & 0x3fff) > 0x2000) {
                g_brq_lighting_phase = 0xa000;
            }
        }
    } else if (g_brq_lighting_phase & 0x3fff) {
        g_brq_lighting_phase -= step;
    }
}

/* 06072068 */
void brq_apply_room_lighting(BrqRoom *room, BrqRoomEntry *entry, Uint32 target)
{
    Uint8 *data;
    Uint16 index, width, height, count;
    Uint32 *cell;

    data = entry->data;
    index = (*room->sectors & 7) << 3;
    height = *room->sectors & 0xf8;
    index |= height << 6;
    index += data[0] + (data[1] << 6);
    width = data[2];
    count = width;
    height = data[3];
    data += 4;
    do {
        cell = &g_brq_floor_grid[index];
        do {
            *cell &= 0xff00ffff;
            *cell |= *data << 16;
            if (entry->id == BRQ_ROOM_ENTRY_BLEND_LIGHTING) {
                *cell |= SHADE_BLEND;
                brq_copy_tile_shades(*cell, target);
            }
            cell++;
            data++;
        } while (--count);
        index += 64;
        count = width;
    } while (--height);
}

/* 06072140 */
void brq_copy_tile_shades(Uint32 tile, Uint32 target)
{
    Uint32 index = tile & SHADE_INDEX;
    Uint16 parts, faces;
    BrqPart *part;
    BrqModelShades active, alt;
    BrqPartShades dst, src;

    if (index == SHADE_INDEX) {
        return;
    }
    index >>= 16;
    active = g_brq_dungeon->active_shades[index];
    alt = g_brq_dungeon->target_shades[index];
    parts = g_brq_fixtures->tiles[tile & 255].count;
    part = g_brq_fixtures->tiles[tile & 255].parts;
    do {
        faces = part->mesh->faces;
        src = target ? *alt : part->mesh->shades;
        dst = *active;
        do {
            Rgb15 *from = (SaturnUint16Alias *)*src++;
            Rgb15 *to = (SaturnUint16Alias *)*dst++;

            to[0] = from[0];
            to[1] = from[1];
            to[2] = from[2];
            to[3] = from[3];
        } while (--faces);
        part++;
        alt++;
        active++;
    } while (--parts);
}

/* 06072200 */
BrqModelShades brq_tile_shades(Uint32 *cell, Uint32 target)
{
    Uint32 tile = *cell;
    Uint32 index = tile & SHADE_INDEX;

    if (index == SHADE_INDEX) {
        return NULL;
    }
    index >>= 16;
    if (tile & SHADE_BLEND) {
        if ((tile & SHADE_DIRTY) && !brq_blend_tile_shades(tile)) {
            *cell &= ~SHADE_DIRTY;
        }
        return g_brq_fixtures->lighting->active_shades[index];
    }
    if (target) {
        return g_brq_fixtures->lighting->target_shades[index];
    }
    return NULL;
}

/* 06072284 */
Uint16 brq_blend_tile_shades(Uint32 tile)
{
    Uint16 index = (tile >> 16) & 63;
    Uint32 bit = 1;
    Uint16 parts, faces, pending;
    BrqPart *part;
    BrqModelShades alt, active;
    BrqPartShades dst, base, target;

    if (index < 32) {
        if (index) {
            bit <<= index;
        }
        if (g_brq_shade_cache[0].complete & bit) {
            return 0;
        }
        if (g_brq_shade_cache[0].pending & bit) {
            return 1;
        }
    } else {
        if (index != 32) {
            bit <<= index - 32;
        }
        if (g_brq_shade_cache[1].complete & bit) {
            return 0;
        }
        if (g_brq_shade_cache[1].pending & bit) {
            return 1;
        }
    }
    active = g_brq_dungeon->active_shades[index];
    alt = g_brq_dungeon->target_shades[index];
    pending = 0;
    parts = g_brq_fixtures->tiles[tile & 255].count;
    part = g_brq_fixtures->tiles[tile & 255].parts;
    do {
        faces = part->mesh->faces;
        base = part->mesh->shades;
        target = *alt;
        dst = *active;
        do {
            pending |= brq_blend_quad((SaturnUint16Alias *)*base++,
                                      (SaturnUint16Alias *)*target++,
                                      (SaturnUint16Alias *)*dst++);
        } while (--faces);
        part++;
        alt++;
        active++;
    } while (--parts);
    if (pending) {
        if (index < 32) {
            g_brq_shade_cache[0].pending |= bit;
        } else {
            g_brq_shade_cache[1].pending |= bit;
        }
        return 1;
    }
    if (index < 32) {
        g_brq_shade_cache[0].complete |= bit;
    } else {
        g_brq_shade_cache[1].complete |= bit;
    }
    return 0;
}

/* 060723d4 */
Uint16 brq_blend_quad(Rgb15 *base, Rgb15 *target, Rgb15 *dest)
{
    Uint16 level = g_brq_lighting_phase & 0x3fff;
    Uint16 i;
    Sint32 r, g, b, next, factor;

    /* Interpolate each channel in its packed position, rounding the
     * distance up by one channel unit before applying the 5-bit weight. */
    if (level < 0x2000) {
        factor = level >> 8;
        for (i = 0; i < 4; i++) {
            if (*base != *target) {
                r = *base & 31;
                g = *base & 0x3e0;
                b = *base & 0x7c00;
                next = *target & 31;
                if (r < next) {
                    next = next - r;
                    next = ((next + 1U) * factor) >> 5;
                    next &= 31;
                    r += next;
                } else {
                    next = r - next;
                    next = ((next + 1U) * factor) >> 5;
                    next &= 31;
                    r -= next;
                }
                r &= 31;
                next = *target & 0x3e0;
                if (g < next) {
                    next = next - g;
                    next = ((next + 32) * factor) >> 5;
                    next &= 0x3e0;
                    g += next;
                } else {
                    next = g - next;
                    next = ((next + 32) * factor) >> 5;
                    next &= 0x3e0;
                    g -= next;
                }
                g &= 0x3e0;
                next = *target & 0x7c00;
                if (b < next) {
                    next = next - b;
                    next += 1024;
                    next = (next * factor) >> 5;
                    next &= 0x7c00;
                    b += next;
                } else {
                    next = b - next;
                    next += 1024;
                    next = (next * factor) >> 5;
                    next &= 0x7c00;
                    b -= next;
                }
                b &= 0x7c00;
                *dest = r | g | b | 0x8000;
            } else {
                *dest = *target;
            }
            base++;
            target++;
            dest++;
        }
        return 1;
    }
    for (i = 0; i < 4; i++) {
        *dest++ = *target++;
    }
    return 0;
}

/* 0607252c */
void brq_apply_room_walls(BrqRoom *room, BrqRoomEntry *entry)
{
    Uint8 *data = entry->data;
    Uint16 index, width, height, count;
    Uint32 *cell;

    index = (*room->sectors & 7) << 3;
    height = *room->sectors & 0xf8;
    index |= height << 6;
    index += data[0] + (data[1] << 6);
    count = width = data[2];
    height = data[3];
    data += 4;
    do {
        cell = &g_brq_floor_grid[index];
        do {
            *cell &= ~0x3f00;
            *cell |= (*data++ << 8) & 0x3f00;
            cell++;
        } while (--count);
        index += 64;
        count = width;
    } while (--height);
}
