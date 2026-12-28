#include "baroque/brq_internal.h"
#include "saturn/types.h"
#include "baroque/sys.h"
#include "baroque/brq.h"

Uint8 *g_brq_seed_rtc __attribute__((section(".b0"))) = 0;

Uint8 brq_bcd_swap_nibbles(Uint8 val);

void brq_seed_rng_from_rtc(void)
{
    Uint32 seed;

    PER_IntInit(1);
    PER_WaitVblank();
    g_brq_seed_rtc = g_smpc_rtc_ptr;
    seed = (Uint32)brq_bcd_swap_nibbles(g_brq_seed_rtc[0]) << 24;
    seed = ((Uint32)brq_bcd_swap_nibbles(g_brq_seed_rtc[1]) << 16) | seed;
    seed = ((Uint32)brq_bcd_swap_nibbles(g_brq_seed_rtc[2]) << 8) | seed;
    brq_rng_set_seed(brq_bcd_swap_nibbles(g_brq_seed_rtc[3]) | seed);
}

Uint8 brq_bcd_swap_nibbles(Uint8 val)
{
    Sint32 low;

    low = (val & 0x0FU) << 4;
    val >>= 4;
    return val | low;
}

void brq_u32_to_digits(Uint32 value, Uint8 *buf, Uint16 width)
{
    Uint16 i;
    Uint32 prev;

    for (i = 0U; i < width - 1; i++) {
        *buf++ = 0U;
    }

    while (value >= 10UL) {
        prev = value;
        value /= 10UL;
        *buf-- = (Uint8)(prev - value * 10UL);
    }
    *buf = (Uint8)value;
}

void brq_vblank_in(void)
{
    CSH_Init();
    SCL_VblankStart();
}
