#include "baroque/brq_internal.h"
#include "baroque/brq_dungeon.h"

enum {
    BRQ_ROUTE_LEG_TURN = 0,
    BRQ_ROUTE_LEG_CENTER = 1,
    BRQ_ROUTE_LEG_EXIT = 2
};

/* Look one or two sectors out from an unpaired exit. Rotate the search
 * offsets with the exit and stop at the first compatible open doorway. */
void brq_route_room_exit(BrqExit *exit, Uint16 direction)
{
    Uint16 x, z;
    Uint16 pass, sx, sz, i, tx, tz, id, n;
    Uint16 heading;
    BrqRoom *room;
    BrqExit *end;

    x = exit->x;
    z = exit->z;
    sx = x >> 3;
    sz = z >> 3;
    for (pass = 0; pass < 2; pass++) {
        switch (direction) {
        case BRQ_EXIT_WEST: sz--; break;
        case BRQ_EXIT_NORTH: sx++; break;
        case BRQ_EXIT_EAST: sz++; break;
        case BRQ_EXIT_SOUTH: sx--; break;
        }
        if (sx > 7 || sz > 7 || g_brq_sector_rooms[sz * 8 + sx] != 255)
            return;
        for (i = 0; i < 12; i++) {
            switch (direction) {
            case BRQ_EXIT_WEST:
                tx = sx + g_brq_route_offsets[i].z;
                tz = sz - g_brq_route_offsets[i].x;
                break;
            case BRQ_EXIT_NORTH:
                tx = sx + g_brq_route_offsets[i].x;
                tz = sz + g_brq_route_offsets[i].z;
                break;
            case BRQ_EXIT_EAST:
                tx = sx - g_brq_route_offsets[i].z;
                tz = sz + g_brq_route_offsets[i].x;
                break;
            default:
                tx = sx - g_brq_route_offsets[i].x;
                tz = sz - g_brq_route_offsets[i].z;
                break;
            }
            if (tx > 7 || tz > 7)
                continue;
            id = g_brq_sector_rooms[tz * 8 + tx];
            if (id == 255)
                continue;
            room = &g_brq_dungeon->rooms[id];
            end = room->exits;
            n = room->exit_count;
            do {
                heading = (direction + g_brq_route_offsets[i].flags) & BRQ_EXIT_DIRECTION;
                if (!(end->flags & BRQ_EXIT_LINKED) &&
                    heading == (end->flags & BRQ_EXIT_DIRECTION) &&
                    tx == (end->x >> 3) && tz == (end->z >> 3)) {
                    brq_route_passage(BRQ_PASSAGE_DOOR_EAST, &x, &z, direction, NULL);
                    switch (g_brq_route_offsets[i].flags & BRQ_EXIT_DIRECTION) {
                    case BRQ_EXIT_NORTH:
                        brq_route_passage(BRQ_PASSAGE_EAST, &x, &z, direction, end);
                        brq_route_passage(BRQ_PASSAGE_SOUTH, &x, &z, direction | BRQ_ROUTE_LEG_EXIT, end);
                        break;
                    case BRQ_EXIT_SOUTH:
                        brq_route_passage(BRQ_PASSAGE_EAST, &x, &z, direction, end);
                        brq_route_passage(BRQ_PASSAGE_NORTH, &x, &z, direction | BRQ_ROUTE_LEG_EXIT, end);
                        break;
                    case BRQ_EXIT_WEST:
                        brq_route_passage(BRQ_PASSAGE_EAST, &x, &z, direction | BRQ_ROUTE_LEG_CENTER, end);
                        brq_route_passage(BRQ_PASSAGE_EAST, &x, &z, direction | BRQ_ROUTE_LEG_EXIT, end);
                        break;
                    case BRQ_EXIT_EAST:
                        brq_route_passage(BRQ_PASSAGE_EAST, &x, &z, direction | BRQ_ROUTE_LEG_CENTER, end);
                        brq_route_passage(BRQ_PASSAGE_WEST, &x, &z, direction | BRQ_ROUTE_LEG_EXIT, end);
                        break;
                    }
                    end->flags |= BRQ_EXIT_LINKED;
                    exit->flags |= BRQ_EXIT_LINKED;
                    return;
                }
                end++;
            } while (--n);
            /* An occupied sector blocks the rest of this six-entry sweep. */
            if (g_brq_route_offsets[i].flags & 0x1000) {
                if (i > 5)
                    break;
                i = 5;
            }
        }
    }
}

/* Rotate a relative path into map coordinates. Paths 12-15 open a doorway;
 * 0-3 draw north, east, south or west. Direction bits 0-1 select the leg:
 * 0 turns once, 1 also crosses to the next sector center, 2 joins the exit.
 * Each leg advances the caller's tile coordinates for the next one. */
void brq_route_passage(Uint16 path, Uint16 *px, Uint16 *pz, Uint16 direction, BrqExit *end)
{
    Uint16 x, z, group, distance;

    group = path & 12;
    switch (direction & BRQ_EXIT_DIRECTION) {
    case BRQ_EXIT_WEST: path += 3; break;
    case BRQ_EXIT_EAST: path++; break;
    case BRQ_EXIT_SOUTH: path += 2; break;
    }
    path &= 3;
    path |= group;
    x = *px;
    z = *pz;
    switch (path) {
    case BRQ_PASSAGE_NORTH:
        if ((direction & 3) == BRQ_ROUTE_LEG_EXIT) {
            do {
                brq_join_passage_tile(BRQ_PASSAGE_NORTH, x, z);
                z--;
            } while ((z & 7) != 7 || (end->z >> 3) != (z >> 3));
            if (x != end->x) {
                if (x < end->x) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST_RETURN, x, z);
                    x++;
                    while (x != end->x) {
                        brq_join_passage_tile(BRQ_PASSAGE_EAST, x, z);
                        x++;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST, x, z);
                    z--;
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST, x, z);
                    x--;
                    while (x != end->x) {
                        brq_join_passage_tile(BRQ_PASSAGE_WEST, x, z);
                        x--;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST_RETURN, x, z);
                    z--;
                }
            }
            while (z != end->z + 1) {
                brq_join_passage_tile(BRQ_PASSAGE_NORTH, x, z);
                z--;
            }
            brq_set_tile(x, z, BRQ_TILE_DOOR_NORTH);
        } else {
            while ((z & 7) != 0) {
                brq_join_passage_tile(BRQ_PASSAGE_NORTH, x, z);
                z--;
            }
            if ((x & 7) != 4) {
                if ((x & 7) < 4) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST_RETURN, x, z);
                    x++;
                    while ((x & 7) != 4) {
                        brq_join_passage_tile(BRQ_PASSAGE_EAST, x, z);
                        x++;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST, x, z);
                    z--;
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST, x, z);
                    x--;
                    while ((x & 7) != 4) {
                        brq_join_passage_tile(BRQ_PASSAGE_WEST, x, z);
                        x--;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST_RETURN, x, z);
                    z--;
                }
            }
            do {
                do {
                    brq_join_passage_tile(BRQ_PASSAGE_NORTH, x, z);
                    z--;
                } while ((z & 7) != 4);
                distance = (end->z >> 3) - (z >> 3);
                switch (end->flags & BRQ_EXIT_DIRECTION) {
                case BRQ_EXIT_SOUTH: distance++; break;
                case BRQ_EXIT_NORTH: distance--; break;
                }
            } while (distance);
            if (x != end->x) {
                if (x < end->x) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST_RETURN, x, z);
                    x++;
                    if ((direction & 3) == BRQ_ROUTE_LEG_CENTER) {
                        while ((x & 7) != 4 || (end->x >> 3) != (x >> 3)) {
                            brq_join_passage_tile(BRQ_PASSAGE_EAST, x, z);
                            x++;
                        }
                        if (z < end->z) {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST_RETURN, x, z);
                            z++;
                        } else {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST, x, z);
                            z--;
                        }
                    }
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST, x, z);
                    x--;
                    if ((direction & 3) == BRQ_ROUTE_LEG_CENTER) {
                        while ((x & 7) != 4 || (end->x >> 3) != (x >> 3)) {
                            brq_join_passage_tile(BRQ_PASSAGE_WEST, x, z);
                            x--;
                        }
                        if (z < end->z) {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST, x, z);
                            z++;
                        } else {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST_RETURN, x, z);
                            z--;
                        }
                    }
                }
            }
        }
        break;
    case BRQ_PASSAGE_SOUTH:
        if ((direction & 3) == BRQ_ROUTE_LEG_EXIT) {
            do {
                brq_join_passage_tile(BRQ_PASSAGE_SOUTH, x, z);
                z++;
            } while ((z & 7) != 0 || (end->z >> 3) != (z >> 3));
            if (x != end->x) {
                if (x < end->x) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST, x, z);
                    x++;
                    while (x != end->x) {
                        brq_join_passage_tile(BRQ_PASSAGE_EAST, x, z);
                        x++;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST_RETURN, x, z);
                    z++;
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST_RETURN, x, z);
                    x--;
                    while (x != end->x) {
                        brq_join_passage_tile(BRQ_PASSAGE_WEST, x, z);
                        x--;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST, x, z);
                    z++;
                }
            }
            while (z != end->z - 1) {
                brq_join_passage_tile(BRQ_PASSAGE_SOUTH, x, z);
                z++;
            }
            brq_set_tile(x, z, BRQ_TILE_DOOR_EAST);
        } else {
            while ((z & 7) != 7) {
                brq_join_passage_tile(BRQ_PASSAGE_SOUTH, x, z);
                z++;
            }
            if ((x & 7) != 4) {
                if ((x & 7) < 4) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST, x, z);
                    x++;
                    while ((x & 7) != 4) {
                        brq_join_passage_tile(BRQ_PASSAGE_EAST, x, z);
                        x++;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST_RETURN, x, z);
                    z++;
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST_RETURN, x, z);
                    x--;
                    while ((x & 7) != 4) {
                        brq_join_passage_tile(BRQ_PASSAGE_WEST, x, z);
                        x--;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST, x, z);
                    z++;
                }
            }
            do {
                do {
                    brq_join_passage_tile(BRQ_PASSAGE_SOUTH, x, z);
                    z++;
                } while ((z & 7) != 4);
                distance = (end->z >> 3) - (z >> 3);
                switch (end->flags & BRQ_EXIT_DIRECTION) {
                case BRQ_EXIT_SOUTH: distance++; break;
                case BRQ_EXIT_NORTH: distance--; break;
                }
            } while (distance);
            if (x != end->x) {
                if (x < end->x) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST, x, z);
                    x++;
                    if ((direction & 3) == BRQ_ROUTE_LEG_CENTER) {
                        while ((x & 7) != 4 || (end->x >> 3) != (x >> 3)) {
                            brq_join_passage_tile(BRQ_PASSAGE_EAST, x, z);
                            x++;
                        }
                        if (z < end->z) {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST_RETURN, x, z);
                            z++;
                        } else {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST, x, z);
                            z--;
                        }
                    }
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST_RETURN, x, z);
                    x--;
                    if ((direction & 3) == BRQ_ROUTE_LEG_CENTER) {
                        while ((x & 7) != 4 || (end->x >> 3) != (x >> 3)) {
                            brq_join_passage_tile(BRQ_PASSAGE_WEST, x, z);
                            x--;
                        }
                        if (z < end->z) {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST, x, z);
                            z++;
                        } else {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST_RETURN, x, z);
                            z--;
                        }
                    }
                }
            }
        }
        break;
    case BRQ_PASSAGE_WEST:
        if ((direction & 3) == BRQ_ROUTE_LEG_EXIT) {
            do {
                brq_join_passage_tile(BRQ_PASSAGE_WEST, x, z);
                x--;
            } while ((x & 7) != 7 || (end->x >> 3) != (x >> 3));
            if (z != end->z) {
                if (z < end->z) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST, x, z);
                    z++;
                    while (z != end->z) {
                        brq_join_passage_tile(BRQ_PASSAGE_SOUTH, x, z);
                        z++;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST_RETURN, x, z);
                    x--;
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST_RETURN, x, z);
                    z--;
                    while (z != end->z) {
                        brq_join_passage_tile(BRQ_PASSAGE_NORTH, x, z);
                        z--;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST, x, z);
                    x--;
                }
            }
            while (x != end->x + 1) {
                brq_join_passage_tile(BRQ_PASSAGE_WEST, x, z);
                x--;
            }
            brq_set_tile(x, z, BRQ_TILE_DOOR_SOUTH);
        } else {
            while ((x & 7) != 0) {
                brq_join_passage_tile(BRQ_PASSAGE_WEST, x, z);
                x--;
            }
            if ((z & 7) != 4) {
                if ((z & 7) < 4) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST, x, z);
                    z++;
                    while ((z & 7) != 4) {
                        brq_join_passage_tile(BRQ_PASSAGE_SOUTH, x, z);
                        z++;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST_RETURN, x, z);
                    x--;
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST_RETURN, x, z);
                    z--;
                    while ((z & 7) != 4) {
                        brq_join_passage_tile(BRQ_PASSAGE_NORTH, x, z);
                        z--;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST, x, z);
                    x--;
                }
            }
            do {
                do {
                    brq_join_passage_tile(BRQ_PASSAGE_WEST, x, z);
                    x--;
                } while ((x & 7) != 4);
                distance = (end->x >> 3) - (x >> 3);
                switch (end->flags & BRQ_EXIT_DIRECTION) {
                case BRQ_EXIT_EAST: distance++; break;
                case BRQ_EXIT_WEST: distance--; break;
                }
            } while (distance);
            if (z != end->z) {
                if (z < end->z) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST, x, z);
                    z++;
                    if ((direction & 3) == BRQ_ROUTE_LEG_CENTER) {
                        while ((z & 7) != 4 || (end->z >> 3) != (z >> 3)) {
                            brq_join_passage_tile(BRQ_PASSAGE_SOUTH, x, z);
                            z++;
                        }
                        if (x < end->x) {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST, x, z);
                            x++;
                        } else {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST_RETURN, x, z);
                            x--;
                        }
                    }
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST_RETURN, x, z);
                    z--;
                    if ((direction & 3) == BRQ_ROUTE_LEG_CENTER) {
                        while ((z & 7) != 4 || (end->z >> 3) != (z >> 3)) {
                            brq_join_passage_tile(BRQ_PASSAGE_NORTH, x, z);
                            z--;
                        }
                        if (x < end->x) {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST_RETURN, x, z);
                            x++;
                        } else {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST, x, z);
                            x--;
                        }
                    }
                }
            }
        }
        break;
    case BRQ_PASSAGE_EAST:
        if ((direction & 3) == BRQ_ROUTE_LEG_EXIT) {
            do {
                brq_join_passage_tile(BRQ_PASSAGE_EAST, x, z);
                x++;
            } while ((x & 7) != 0 || (end->x >> 3) != (x >> 3));
            if (z != end->z) {
                if (z < end->z) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST_RETURN, x, z);
                    z++;
                    while (z != end->z) {
                        brq_join_passage_tile(BRQ_PASSAGE_SOUTH, x, z);
                        z++;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST, x, z);
                    x++;
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST, x, z);
                    z--;
                    while (z != end->z) {
                        brq_join_passage_tile(BRQ_PASSAGE_NORTH, x, z);
                        z--;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST_RETURN, x, z);
                    x++;
                }
            }
            while (x != end->x - 1) {
                brq_join_passage_tile(BRQ_PASSAGE_EAST, x, z);
                x++;
            }
            brq_set_tile(x, z, BRQ_TILE_DOOR_WEST);
        } else {
            while ((x & 7) != 7) {
                brq_join_passage_tile(BRQ_PASSAGE_EAST, x, z);
                x++;
            }
            if ((z & 7) != 4) {
                if ((z & 7) < 4) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST_RETURN, x, z);
                    z++;
                    while ((z & 7) != 4) {
                        brq_join_passage_tile(BRQ_PASSAGE_SOUTH, x, z);
                        z++;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST, x, z);
                    x++;
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST, x, z);
                    z--;
                    while ((z & 7) != 4) {
                        brq_join_passage_tile(BRQ_PASSAGE_NORTH, x, z);
                        z--;
                    }
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST_RETURN, x, z);
                    x++;
                }
            }
            do {
                do {
                    brq_join_passage_tile(BRQ_PASSAGE_EAST, x, z);
                    x++;
                } while ((x & 7) != 4);
                distance = (end->x >> 3) - (x >> 3);
                switch (end->flags & BRQ_EXIT_DIRECTION) {
                case BRQ_EXIT_EAST: distance++; break;
                case BRQ_EXIT_WEST: distance--; break;
                }
            } while (distance);
            if (z != end->z) {
                if (z < end->z) {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST_RETURN, x, z);
                    z++;
                    if ((direction & 3) == BRQ_ROUTE_LEG_CENTER) {
                        while ((z & 7) != 4 || (end->z >> 3) != (z >> 3)) {
                            brq_join_passage_tile(BRQ_PASSAGE_SOUTH, x, z);
                            z++;
                        }
                        if (x < end->x) {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHWEST, x, z);
                            x++;
                        } else {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST_RETURN, x, z);
                            x--;
                        }
                    }
                } else {
                    brq_join_passage_tile(BRQ_PASSAGE_CORNER_SOUTHEAST, x, z);
                    z--;
                    if ((direction & 3) == BRQ_ROUTE_LEG_CENTER) {
                        while ((z & 7) != 4 || (end->z >> 3) != (z >> 3)) {
                            brq_join_passage_tile(BRQ_PASSAGE_NORTH, x, z);
                            z--;
                        }
                        if (x < end->x) {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHWEST_RETURN, x, z);
                            x++;
                        } else {
                            brq_join_passage_tile(BRQ_PASSAGE_CORNER_NORTHEAST, x, z);
                            x--;
                        }
                    }
                }
            }
        }
        break;
    /* The first tile outside the room is the threshold. */
    case BRQ_PASSAGE_DOOR_NORTH:
        z--;
        brq_set_tile(x, z, BRQ_TILE_DOOR_EAST);
        z--;
        break;
    case BRQ_PASSAGE_DOOR_EAST:
        x++;
        brq_set_tile(x, z, BRQ_TILE_DOOR_SOUTH);
        x++;
        break;
    case BRQ_PASSAGE_DOOR_SOUTH:
        z++;
        brq_set_tile(x, z, BRQ_TILE_DOOR_NORTH);
        z++;
        break;
    case BRQ_PASSAGE_DOOR_WEST:
        x--;
        brq_set_tile(x, z, BRQ_TILE_DOOR_WEST);
        x--;
        break;
    }
    *px = x;
    *pz = z;
}
