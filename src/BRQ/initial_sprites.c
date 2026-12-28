#include "baroque/brq_internal.h"
#include "baroque/brq_vram.h"
#include "saturn/types.h"
#include "baroque/sys.h"
#include "baroque/brq.h"

void brq_load_initial_sprites(void)
{

    brq_load_sprite_pack(&g_brq_base_pack, BRQ_LWRAM_BASE_PACK_PTR, 0, 8);
    brq_load_sprite_pack(&g_brq_effect_pack, BRQ_LWRAM_EFFECT_PACK_PTR, 15, 12);
    brq_init_dynamic_vram();
}
