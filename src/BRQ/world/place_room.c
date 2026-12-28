#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/brq_items.h"

typedef struct BrqRoomSpawn {
    Uint32 heading;
    Uint16 type;
    Uint16 x, y, z;
} BrqRoomSpawn;

typedef struct BrqRoomDrop {
    Uint16 key;
    Uint16 x, random, z;
} BrqRoomDrop;

typedef struct BrqRoomChoice {
    Uint16 flags, weight;
    BrqRoomDrop *drops;
} BrqRoomChoice;

/* 060700b0 */
void brq_place_room(BrqRoom *room, Uint16 x, Uint16 z)
{
    Uint8 number;
    BrqPlayerWork *player;
    Uint16 *flags;
    Uint16 count, key, tries, dx, dz;
    Uint8 *sectors, *tiles, *rotations;
    BrqExit *exit;
    Uint32 *cell;
    BrqRoomEntry *entry;
    Fixed32 base_x, base_z;
    BrqRoomSpawn *spawn, *fixture;
    BrqRoomChoice *choice;
    BrqRoomDrop *drop;
    BrqObject *object = NULL;
    BrqEntitySlot *entity;

    player = BRQ_PLAYER;
    room->flags |= BRQ_ROOM_PLACED;
    number = brq_room_index(room);
    sectors = room->sectors;
    count = room->sector_count;
    dx = x + z * 8;
    do {
        *sectors += dx;
        g_brq_sector_rooms[*sectors] = number;
        sectors++;
    } while (--count);

    dx = x * 8;
    dz = z * 8;
    exit = room->exits;
    count = room->exit_count;
    if (count) {
        do {
            exit->x += dx;
            exit->z += dz;
            exit++;
        } while (--count);
    }

    base_x = dx << 23;
    base_z = dz << 23;
    x = dx + dz * 64;
    tiles = room->tiles;
    x += tiles[0] + tiles[1] * 64;
    rotations = room->rotations;
    count = tiles[2];
    dz = tiles[3];
    tiles += 4;
    /* Four two-bit rotations per byte, most significant pair first. */
    key = 0;
    dx = count;
    do {
        cell = &g_brq_floor_grid[x];
        do {
            *cell &= 0xffff0000;
            *cell |= *tiles;
            switch (key) {
            case BRQ_PASSAGE_NORTH: *cell |= (*rotations << 8) & 0xc000; break;
            case BRQ_PASSAGE_EAST: *cell |= (*rotations << 10) & 0xc000; break;
            case BRQ_PASSAGE_SOUTH: *cell |= (*rotations << 12) & 0xc000; break;
            case BRQ_PASSAGE_WEST: *cell |= (*rotations++ << 14) & 0xc000; break;
            }
            key = (key + 1) & 3;
            tiles++;
            cell++;
        } while (--dx);
        x += BRQ_GRID_WIDTH;
        dx = count;
    } while (--dz);

    if (!room->entries)
        return;
    entry = room->entries;
    flags = &g_brq_room_choice_flags;
    count = room->entry_count;
    do {
        switch (entry->id) {
        case BRQ_ROOM_ENTRY_LIGHTING:
        case BRQ_ROOM_ENTRY_BLEND_LIGHTING:
            if (player->floor == 0x102 || player->floor == 0x104)
                brq_apply_room_lighting(room, entry, player->flags & 0x400000);
            else
                brq_apply_room_lighting(room, entry, 0);
            break;
        case BRQ_ROOM_ENTRY_ACTOR:
            if (!g_brq_fixtures->spawns)
                break;
            spawn = entry->data;
            if (!g_brq_fixtures->spawns[spawn->type].create)
                break;
            object = g_brq_fixtures->spawns[spawn->type].create();
            if (!object)
                break;
            object->x = (spawn->x << 16) + base_x - 0x10000000;
            object->y = spawn->y << 16;
            object->z = 0x10000000 - ((spawn->z << 16) + base_z);
            if (spawn->heading == 255)
                object->heading = brq_rng_next() & 0xc00000;
            else
                object->heading = spawn->heading << 16;
            break;
        case BRQ_ROOM_ENTRY_FIXTURE:
            if (!g_brq_fixtures->fixtures)
                break;
            fixture = entry->data;
            if (!g_brq_fixtures->fixtures[fixture->type])
                break;
            entity = g_brq_fixtures->fixtures[fixture->type]();
            if (!entity)
                break;
            entity->position.x = (fixture->x << 16) + base_x - 0x10000000;
            entity->position.y = fixture->y << 16;
            entity->position.z = 0x10000000 - ((fixture->z << 16) + base_z);
            entity->flags = fixture->heading;
            entity->room_tag = fixture->type;
            break;
        case BRQ_ROOM_ENTRY_DROP_GROUP:
            /* Choose one eligible group, then place all its items and enemies. */
            choice = entry->data;
            key = brq_random_range(0, 15);
            while (choice->drops) {
                if (!choice->flags || (choice->flags & *flags)) {
                    if (key < choice->weight) {
                        for (drop = choice->drops; drop->key != 0xffff; drop++) {
                            if (drop->key & 0xf00) {
                                object = brq_create_object(brq_init_floor_item, BRQ_OBJECT_POOL_ITEMS, 0);
                                if (!object)
                                    continue;
                                key = drop->key;
                                if (key == 0xf00)
                                    key = brq_random_item();
                                else if (!(key & 255))
                                    key = brq_roll_item_key(key);
                                brq_initialize_item(object, key);
                                brq_init_floor_item(object);
                                if (drop->random) {
                                    if (!brq_place_in_room(object, number))
                                        brq_release_object(object);
                                } else {
                                    object->x = (drop->x << 16) + base_x - 0x10000000;
                                    object->z = 0x10000000 - ((drop->z << 16) + base_z);
                                }
                                continue;
                            } else if ((key = drop->key) == 255) {
                                for (tries = 0; tries < 10; tries++) {
                                    object = brq_random_enemy();
                                    key = brq_object_type(object);
                                    if (key != 16 && key != 19)
                                        break;
                                    brq_release_object(object);
                                    object = NULL;
                                }
                            } else {
                                object = NULL;
                                if (g_brq_fixtures->spawns[key].create)
                                    object = g_brq_fixtures->spawns[key].create();
                            }
                            if (object) {
                                if (drop->random) {
                                    if (!brq_place_in_room(object, number))
                                        brq_release_object(object);
                                } else {
                                    object->x = (drop->x << 16) + base_x - 0x10000000;
                                    object->z = 0x10000000 - ((drop->z << 16) + base_z);
                                }
                            }
                        }
                        break;
                    }
                    key -= choice->weight;
                }
                choice++;
            }
            break;
        case BRQ_ROOM_ENTRY_WALLS:
            /* Wall hits for this room share one initially empty 4 x 4 queue. */
            brq_apply_room_walls(room, entry);
            entity = brq_create_entity((void (*)(BrqEntitySlot *))brq_apply_queued_hits);
            if (entity) {
                entity->room_tag = 0xff00 | number;
                for (key = 0; key < 4; key++)
                    ((SaturnUint32Alias *)((Uint8 *)entity + 0x20))[key] = 0xffffffff;
            }
            break;
        }
        entry++;
    } while (--count);
}
