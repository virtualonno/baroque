#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_vram.h"
#include "baroque/brq_player.h"
#include "baroque/brq_render.h"
#include "world/floor_loads.inc"

void brq_clear_work_area(void);
Uint32 brq_select_route_fixtures(void);

/* 06059f64 */
Uint32 brq_select_work_data(void)
{
    Uint32 result;

    switch (g_brq_stage_key & 0xff00) {
    case BRQ_STAGE_SURFACE:
        result = brq_select_surface_data();
        break;
    case BRQ_STAGE_TOWER:
        result = brq_select_floor_data();
        break;
    case BRQ_STAGE_SIDE:
        result = brq_select_route_fixtures();
        break;
    default:
        result = (Uint32)g_brq_stage_data_table[g_brq_stage_key & 255];
        break;
    }
    if (result)
        brq_clear_work_area();
    return result;
}

/* 06059fe8 */
void brq_clear_work_area(void)
{
    Uint32 *p = BRQ_WORK_AREA_START_U32;

    do {
        *p++ = 0;
    } while (p <= BRQ_WORK_AREA_LAST_U32);
}

/* 0605a008 */
Uint32 brq_select_surface_data(void)
{
    Uint32 index = 0;

    if ((BRQ_PLAYER->records[0].data[0] & 1) &&
        ((BRQ_PLAYER->progress_flags & 4) || (g_brq_surface_route_flags & 0x40))) {
        BRQ_PLAYER->records[12].data[3] |= 1;
        g_brq_surface_route_state |= 1;
    }
    if (BRQ_PLAYER->records[12].data[3]) {
        if (BRQ_PLAYER->records[9].data[28])
            index |= 1;
        if (BRQ_PLAYER->records[14].data[3])
            index |= 2;
        if (BRQ_PLAYER->records[13].data[6])
            index |= 4;
        /* The asset table orders these three record flags non-numerically. */
        switch (index) {
        case 1: index = 25; break;
        case 3: index = 26; break;
        case 5: index = 27; break;
        case 7: index = 28; break;
        case 4: index = 29; break;
        case 2: index = 30; break;
        case 6: index = 31; break;
        default: index = 24; break;
        }
    } else {
        index = 0;
    }
    return (Uint32)g_brq_floor_data_table[index];
}

/* 0605a0ec */
Uint32 brq_select_floor_data(void)
{
    Uint16 depth, index;

    depth = g_brq_stage_key & 255;
    index = depth + 1;
    switch (depth) {
    case 4:
        if ((g_brq_depth_four_route_flags & 5) == 5 ||
            (BRQ_PLAYER->records[20].data[3] && (g_brq_depth_four_route_flags & 4)))
            index = 32;
        break;
    case 10:
        if (!(BRQ_PLAYER->flags & 0x400000))
            index = 33;
        break;
    case 11:
        if (!(BRQ_PLAYER->flags & 0x400000))
            index = 34;
        break;
    case 12:
        if (!(BRQ_PLAYER->flags & 0x400000))
            index = 35;
        break;
    case 13:
        if (!(BRQ_PLAYER->flags & 0x400000))
            index = 36;
        break;
    }
    if (BRQ_PLAYER->progress_flags & 0x40000) {
        if (!BRQ_PLAYER->run_count)
            index = 39;
        else
            index = 23;
    } else if (BRQ_PLAYER->progress_flags & 0x20000) {
        if (BRQ_PLAYER->floor == 0x10d)
            index = 37;
        else if (BRQ_PLAYER->floor == 0x115)
            index = 22;
        else
            index = 38;
    }
    return (Uint32)g_brq_floor_data_table[index];
}

/* 0605a1f8 */
Uint32 brq_select_route_fixtures(void)
{
    Uint16 depth;

    depth = BRQ_PLAYER->floor & 255;
    switch (BRQ_PLAYER->route) {
    case 0:
        if (depth == 4) {
            g_brq_fixtures += 3;
            BRQ_PLAYER->progress_flags |= 0x80000;
        }
        break;
    case 1:
        if (depth >= 4 && depth <= 6)
            g_brq_fixtures++;
        else if (depth == 7) {
            g_brq_fixtures += 3;
            BRQ_PLAYER->progress_flags |= 0x80000;
        }
        break;
    default:
        if (depth >= 4 && depth <= 6)
            g_brq_fixtures++;
        else if (depth >= 7 && depth <= 9)
            g_brq_fixtures += 2;
        else if (depth == 10) {
            g_brq_fixtures += 3;
            BRQ_PLAYER->progress_flags |= 0x80000;
        }
        break;
    }
    if (depth == 1)
        return (Uint32)g_brq_floor_data_table[40];
    return 0;
}
