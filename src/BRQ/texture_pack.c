#include "baroque/sys.h"
#include "baroque/brq_vram.h"
#include "render/sprite_packs.inc"

void brq_load_sprite_pack(const BrqSpritePack *pack, const Uint8 *base,
                          Uint16 char_id, Uint16 pal_id)
{
    const BrqSpriteChar *entry;
    Uint16 count;

    SPR_2SetPalette(pal_id, base + pack->pal_offset, pack->pal_count);
    entry = pack->chars;
    count = pack->count;
    do {
        SPR_2SetChar(char_id, base + entry->offset, 8, entry->width, entry->height);
        char_id++;
        entry++;
        count--;
    } while (count != 0);
}

void brq_init_dynamic_vram(void)
{
    Uint16 i;

    for (i = 0; i < 14; i++) {
        SPR_2SetChar(119, BRQ_TEXTURE_SCRATCH_PTR, 8, 128, 128);
        if (i == 0) {
            g_brq_dynamic_sprite_base = VDP1_VRAM_BASE + g_spr_characters[119].addr * 8;
        }
    }
    for (i = 0; i < 14; i++) {
        SPR_2SetChar(119, BRQ_TEXTURE_SCRATCH_PTR, 8, 128, 128);
        if (i == 0) {
            g_brq_dynamic_sprite_cursor = VDP1_VRAM_BASE + g_spr_characters[119].addr * 8;
        }
    }
    for (i = 0; i < 2; i++) {
        SPR_2SetChar(119, BRQ_TEXTURE_SCRATCH_PTR, 8, 128, 128);
        if (i == 0) {
            brq_init_dynamic_char(VDP1_VRAM_BASE + g_spr_characters[119].addr * 8);
        }
    }
    SPR_2FillPalette(0, 0x8000, 8);
    SPR_2SetChar(231, BRQ_TEXTURE_SCRATCH_PTR, 8, 8, 1);
    g_brq_tile_sprite_base = VDP1_VRAM_BASE + g_spr_characters[231].addr * 8;
}
