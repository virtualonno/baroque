#include "baroque/brq_internal.h"
#include "baroque/brq_dungeon.h"

/* Combine a passage segment with an existing straight, corner, or junction.
 * Tile IDs: 0xff empty, 0xec/0xed straight (N-S/E-W), 0xee..0xf1 corners,
 * 0xf7..0xfa T-junctions, 0xf2 4-way crossroad. Unlisted pairs stay unchanged. */
void brq_join_passage_tile(Uint16 direction, Uint16 x, Uint16 z)
{
    Uint16 tile = g_brq_floor_grid[z * BRQ_GRID_WIDTH + x] & 255;

    switch (direction) {
    /* North/south straight segment (0, 2) merges with corners into T-junctions or crossroad. */
    case BRQ_PASSAGE_NORTH:
    case BRQ_PASSAGE_SOUTH:
        switch (tile) {
        case BRQ_TILE_EMPTY:
            brq_set_tile(x, z, BRQ_TILE_STRAIGHT_NORTH_SOUTH);
            break;
        case BRQ_TILE_CORNER_A:
        case BRQ_TILE_CORNER_C:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_A);
            break;
        case BRQ_TILE_CORNER_B:
        case BRQ_TILE_CORNER_D:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_B);
            break;
        case BRQ_TILE_STRAIGHT_EAST_WEST:
        case BRQ_TILE_T_JUNCTION_C:
        case BRQ_TILE_T_JUNCTION_D:
            brq_set_tile(x, z, BRQ_TILE_CROSSROAD);
            break;
        }
        break;
    /* East/west straight segment (1, 3). */
    case BRQ_PASSAGE_EAST:
    case BRQ_PASSAGE_WEST:
        switch (tile) {
        case BRQ_TILE_EMPTY:
            brq_set_tile(x, z, BRQ_TILE_STRAIGHT_EAST_WEST);
            break;
        case BRQ_TILE_CORNER_C:
        case BRQ_TILE_CORNER_D:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_D);
            break;
        case BRQ_TILE_CORNER_A:
        case BRQ_TILE_CORNER_B:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_C);
            break;
        case BRQ_TILE_STRAIGHT_NORTH_SOUTH:
        case BRQ_TILE_T_JUNCTION_A:
        case BRQ_TILE_T_JUNCTION_B:
            brq_set_tile(x, z, BRQ_TILE_CROSSROAD);
            break;
        }
        break;
    /* Corner turns (4..11): four elbow orientations paired by traversal order. */
    case BRQ_PASSAGE_CORNER_SOUTHEAST:
    case BRQ_PASSAGE_CORNER_SOUTHEAST_RETURN:
        switch (tile) {
        case BRQ_TILE_EMPTY:
            brq_set_tile(x, z, BRQ_TILE_CORNER_D);
            break;
        case BRQ_TILE_STRAIGHT_NORTH_SOUTH:
        case BRQ_TILE_CORNER_B:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_B);
            break;
        case BRQ_TILE_STRAIGHT_EAST_WEST:
        case BRQ_TILE_CORNER_C:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_D);
            break;
        case BRQ_TILE_CORNER_A:
        case BRQ_TILE_T_JUNCTION_A:
        case BRQ_TILE_T_JUNCTION_C:
            brq_set_tile(x, z, BRQ_TILE_CROSSROAD);
            break;
        }
        break;
    case BRQ_PASSAGE_CORNER_NORTHEAST:
    case BRQ_PASSAGE_CORNER_NORTHEAST_RETURN:
        switch (tile) {
        case BRQ_TILE_EMPTY:
            brq_set_tile(x, z, BRQ_TILE_CORNER_B);
            break;
        case BRQ_TILE_STRAIGHT_EAST_WEST:
        case BRQ_TILE_CORNER_A:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_C);
            break;
        case BRQ_TILE_CORNER_D:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_B);
            break;
        case BRQ_TILE_CORNER_C:
        case BRQ_TILE_T_JUNCTION_A:
        case BRQ_TILE_T_JUNCTION_D:
            brq_set_tile(x, z, BRQ_TILE_CROSSROAD);
            break;
        }
        break;
    case BRQ_PASSAGE_CORNER_SOUTHWEST:
    case BRQ_PASSAGE_CORNER_SOUTHWEST_RETURN:
        switch (tile) {
        case BRQ_TILE_EMPTY:
            brq_set_tile(x, z, BRQ_TILE_CORNER_C);
            break;
        case BRQ_TILE_STRAIGHT_EAST_WEST:
        case BRQ_TILE_CORNER_D:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_D);
            break;
        case BRQ_TILE_CORNER_A:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_A);
            break;
        case BRQ_TILE_CORNER_B:
        case BRQ_TILE_T_JUNCTION_B:
        case BRQ_TILE_T_JUNCTION_C:
            brq_set_tile(x, z, BRQ_TILE_CROSSROAD);
            break;
        }
        break;
    case BRQ_PASSAGE_CORNER_NORTHWEST:
    case BRQ_PASSAGE_CORNER_NORTHWEST_RETURN:
        switch (tile) {
        case BRQ_TILE_EMPTY:
            brq_set_tile(x, z, BRQ_TILE_CORNER_A);
            break;
        case BRQ_TILE_STRAIGHT_NORTH_SOUTH:
        case BRQ_TILE_CORNER_C:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_A);
            break;
        case BRQ_TILE_STRAIGHT_EAST_WEST:
        case BRQ_TILE_CORNER_B:
            brq_set_tile(x, z, BRQ_TILE_T_JUNCTION_C);
            break;
        case BRQ_TILE_CORNER_D:
        case BRQ_TILE_T_JUNCTION_B:
        case BRQ_TILE_T_JUNCTION_D:
            brq_set_tile(x, z, BRQ_TILE_CROSSROAD);
            break;
        }
        break;
    }
}

/* 06071f08 */
void brq_seal_exit(BrqExit *exit)
{
    Uint16 index = (exit->z << 6);
    Uint32 *cell;

    index += exit->x;
    cell = &g_brq_floor_grid[index];

    *cell &= ~0x3f00;
    switch (exit->flags & BRQ_EXIT_DIRECTION) {
    case BRQ_EXIT_NORTH:
        *cell |= 0x100;
        break;
    case BRQ_EXIT_EAST:
        *cell |= 0x1100;
        break;
    case BRQ_EXIT_SOUTH:
        *cell |= 0x2100;
        break;
    case BRQ_EXIT_WEST:
        *cell |= 0x3100;
        break;
    }
}
