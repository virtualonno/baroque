#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"
#include "baroque/brq_vram.h"

Uint8 *g_brq_linked_sprite_base __attribute__((section(".b0"))) = 0;
Uint8 *g_brq_linked_sprite_cursor __attribute__((section(".b0"))) = 0;
Uint8 *g_brq_linked_sprite_limit __attribute__((section(".b0"))) = 0;
Uint16 g_brq_linked_char_index __attribute__((section(".b0"))) = 0;
Uint16 g_brq_linked_palette_index __attribute__((section(".b0"))) = 0;
BrqBufferEntry g_brq_linked_image_cache[8] __attribute__((section(".b0"))) = { 0 };
BrqBufferEntry g_brq_linked_palette_cache[4] __attribute__((section(".b0"))) = { 0 };

void brq_reset_buffer_entries(void);

/* 0605e574 */
void brq_init_dynamic_char(Uint32 vram_addr)
{
    g_brq_linked_sprite_base = (Uint8 *)vram_addr;
    g_brq_linked_sprite_limit = (Uint8 *)(vram_addr + 0x4000);
    brq_reset_buffer_entries();
}

/* 0605e5a0 */
void brq_reset_buffer_entries(void)
{
    BrqBufferEntry *entry;
    Uint16 i;

    entry = g_brq_linked_image_cache;
    i = 7;
    do {
        entry->count = 0;
        entry->data = NULL;
        entry++;
    } while (i--);
    entry = g_brq_linked_palette_cache;
    i = 3;
    do {
        entry->count = 0;
        entry->data = NULL;
        entry++;
    } while (i--);
    g_brq_linked_char_index = 111;
    g_brq_linked_palette_index = 17;
    g_brq_linked_sprite_cursor = g_brq_linked_sprite_base;
}

/* 0605e610 */
BrqObject *brq_create_linked_sprite(BrqObject *owner, const BrqSpritePart *part, BrqObjectFn update)
{
    BrqObject *sprite;
    BrqSprCharTbl *tbl;
    Uint16 region, i, size;
    Uint16 aligned;
    Uint8 *image, *palette, *next;

    sprite = brq_create_object(update, BRQ_OBJECT_POOL_LINKED_SPRITES, 0);
    if (!sprite)
        return NULL;
    owner->target = sprite;
    owner->flags |= 0x40;
    sprite->target = owner;
    sprite->x = owner->x;
    sprite->y = owner->y;
    sprite->z = owner->z;
    region = brq_object_stats(owner)->type >> 8;
    tbl = &g_spr_characters[g_brq_linked_char_index];
    /* The first part supplies the character and palette indices for the whole sprite. */
    sprite->effect_flags = 0;
    do {
        image = (Uint8 *)(g_brq_sprite_regions[region].start + part->offset);
        for (i = 0; i < 8; i++) {
            if (!g_brq_linked_image_cache[i].data) {
                if (g_brq_linked_char_index > 118) {
                    brq_release_object(sprite);
                    return NULL;
                }
                size = (part->width * part->height) >> 1;
                aligned = (size + 31) & 0xffe0;
                next = g_brq_linked_sprite_cursor + aligned;
                if (next >= g_brq_linked_sprite_limit) {
                    brq_release_object(sprite);
                    return NULL;
                }
                tbl->mode = 8;
                tbl->addr = (Uint32)g_brq_linked_sprite_cursor >> 3;
                tbl->xy_size = ((part->width << 5) & 0xff00) | part->height;
                DMA_CpuAllCopy4(g_brq_linked_sprite_cursor,
                                (const Uint8 *)(g_brq_sprite_regions[region].start + part->offset), size >> 2);
                while (DMA_CpuAllResult() == 2) {}
                g_brq_linked_sprite_cursor = next;
                tbl++;
                g_brq_linked_image_cache[i].data = image;
                g_brq_linked_image_cache[i].count = g_brq_linked_char_index;
                g_brq_linked_char_index++;
                break;
            }
            if (g_brq_linked_image_cache[i].data == image) break;
        }
        if (i >= 8) {
            brq_release_object(sprite);
            return NULL;
        }
        if (!(sprite->effect_flags & 0xff00))
            sprite->effect_flags = g_brq_linked_image_cache[i].count;
        palette = (Uint8 *)(g_brq_sprite_regions[region].end + part->palette * 32);
        for (i = 0; i < 4; i++) {
            if (!g_brq_linked_palette_cache[i].data) {
                if (g_brq_linked_palette_index > 20) {
                    brq_release_object(sprite);
                    return NULL;
                }
                SPR_2SetPalette(g_brq_linked_palette_index, palette, 1);
                g_brq_linked_palette_cache[i].data = palette;
                g_brq_linked_palette_cache[i].count = g_brq_linked_palette_index;
                g_brq_linked_palette_index++;
                break;
            }
            if (g_brq_linked_palette_cache[i].data == palette) break;
        }
        if (i >= 4) {
            brq_release_object(sprite);
            return NULL;
        }
        if (!(sprite->effect_flags & 0xff00))
            sprite->effect_flags |= g_brq_linked_palette_cache[i].count << 8;
        part++;
    } while (part->width);
    return sprite;
}
