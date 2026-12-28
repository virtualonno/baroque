#include "baroque/brq_internal.h"
#include "baroque/brq_dungeon.h"
#include "baroque/sys.h"
#include "baroque/brq_items.h"

enum {
    BRQ_WALL_TILE_NORTH = 0x0000,
    BRQ_WALL_TILE_EAST = 0x1000,
    BRQ_WALL_TILE_SOUTH = 0x2000,
    BRQ_WALL_TILE_WEST = 0x3000,
    BRQ_WALL_HIT_NORTH = 0x0000,
    BRQ_WALL_HIT_EAST = 0x0040,
    BRQ_WALL_HIT_SOUTH = 0x0080,
    BRQ_WALL_HIT_WEST = 0x00c0
};

void brq_delayed_flash(BrqEntityRecord *record);

void brq_queue_wall_hit(BrqObject *object)
{
    Uint32 tile;
    Uint16 direction;
    Fixed32 radius, angle;
    Uint16 index, row, col;
    BrqEntitySlot *queue;
    BrqEntityRecord *spark;

    if (object >= &g_brq_objects[1] && object < &g_brq_objects[15] && brq_object_type(object) > 26)
        return;
    if (!g_brq_contact.hit)
        return;
    if (!(g_brq_player_work[6] & 0x400000))
        return;
    tile = brq_object_tile(object);
    if ((tile & 0xf00) != 0x300)
        return;
    if ((Uint32)object == g_brq_queued_hit_filter)
        return;
    g_brq_queued_hit_filter = (Uint32)object;
    /* The contact slope determines which diagonal approaches hit the wall. */
    if (g_brq_contact.z == 0x400000)
        angle = 0;
    else
        angle = g_brq_contact.z;
    direction = 0;
    switch (tile & 0x3000) {
    case BRQ_WALL_TILE_NORTH:
        if (object->velocity.z > 0 && !object->velocity.x)
            direction = 0x8000;
        else if (object->velocity.z > 0 && object->velocity.x > 0) {
            if (angle > 0)
                direction = 0x8000;
        } else if (object->velocity.z > 0 && object->velocity.x < 0) {
            if (angle < 0)
                direction = 0x8000;
        }
        break;
    case BRQ_WALL_TILE_EAST:
        if (object->velocity.x > 0 && !object->velocity.z)
            direction = 0x8040;
        else if (object->velocity.x > 0 && object->velocity.z > 0) {
            if (angle < 0)
                direction = 0x8040;
        } else if (object->velocity.x > 0 && object->velocity.z < 0) {
            if (angle > 0)
                direction = 0x8040;
        }
        break;
    case BRQ_WALL_TILE_SOUTH:
        if (object->velocity.z < 0 && !object->velocity.x)
            direction = 0x8080;
        else if (object->velocity.z < 0 && object->velocity.x > 0) {
            if (angle < 0)
                direction = 0x8080;
        } else if (object->velocity.z < 0 && object->velocity.x < 0) {
            if (angle > 0)
                direction = 0x8080;
        }
        break;
    case BRQ_WALL_TILE_WEST:
        if (object->velocity.x < 0 && !object->velocity.z)
            direction = 0x80c0;
        else if (object->velocity.x < 0 && object->velocity.z > 0) {
            if (angle > 0)
                direction = 0x80c0;
        } else if (object->velocity.x < 0 && object->velocity.z < 0) {
            if (angle < 0)
                direction = 0x80c0;
        }
        break;
    }
    if (!direction)
        return;

    /* A queue slot packs the wall direction above the six-bit object index. */
    if (object >= g_brq_objects && object < &g_brq_objects[15]) {
        index = brq_object_index(object);
        queue = g_brq_entity_slots;
        do {
            if ((queue->room_tag & 0xff00) == 0xff00) {
                if ((queue->room_tag & 255) == brq_object_sector_room(object)) {
                    for (row = 0; row < 4; row++) {
                        for (col = 0; col < 4; col++) {
                            if ((queue->work.hit_rows[row].hits[col] & 63) == index) {
                                index = 0xffff;
                                row = col = 4;
                            }
                        }
                    }
                    if (index == 0xffff)
                        break;
                    for (row = 0; row < 4; row++) {
                        for (col = 0; col < 4; col++) {
                            if (queue->work.hit_rows[row].hits[col] == 255) {
                                queue->work.hit_rows[row].hits[col] = (direction & 0xc0) | index;
                                queue->flags = 1;
                                row = col = 4;
                            }
                        }
                    }
                }
            }
            queue++;
        } while (queue < &g_brq_entity_slots[30]);
    } else {
        if (object >= &g_brq_objects[15] && object < &g_brq_objects[65])
            object->flags |= 0x10000;
        index = 0;
    }
    if (index == 0xffff)
        return;

    if (object == g_brq_objects)
        aaa_play_sfx(0x114, 0, NULL);
    else
        aaa_play_sfx(0x114, 0x200, object);

    for (row = 0; row < 5; row++) {
        spark = brq_attach_record(object, brq_delayed_flash);
        if (!spark)
            break;
        radius = object->shape->radius;
        spark->y = object->y - radius;
        if (object == g_brq_objects)
            spark->y += 0x330000;
        spark->y += (brq_rng_next() & 0xfffff) - 0x80000;
        angle = (brq_rng_next() & 0xfffff) - 0x80000;
        switch (direction & 0xc0) {
        case BRQ_WALL_HIT_NORTH:
            spark->x = object->x + angle;
            spark->z = object->z + radius;
            angle = 0x800000;
            break;
        case BRQ_WALL_HIT_EAST:
            spark->x = object->x + radius;
            spark->z = object->z + angle;
            angle = 0xc00000;
            break;
        case BRQ_WALL_HIT_SOUTH:
            spark->x = object->x + angle;
            spark->z = object->z - radius;
            angle = 0;
            break;
        case BRQ_WALL_HIT_WEST:
            spark->x = object->x - radius;
            spark->z = object->z + angle;
            angle = 0x400000;
            break;
        }
        angle += (brq_rng_next() & 0x3f0000) - 0x200000;
        angle &= 0xff0000;
        /* The radial offset is no longer needed; reuse it for pitch. */
        radius = ((brq_rng_next() & 0x3f0000) - 0x100000) & 0xff0000;
        brq_set_velocity(0xc0000, radius, angle, (BrqObject *)spark);
        spark->age = row;
        spark->param_a = 0;
        spark->scale.x = spark->scale.y = spark->scale.z = 0x20000;
    }
}

void brq_delayed_flash(BrqEntityRecord *record)
{
    Uint16 *delay = &record->age;

    if (*delay) {
        --*delay;
        return;
    }
    brq_actor_integrate_velocity((BrqActor *)record);
    if (brq_test_view_angle((Vec3Fx *)&record->x))
        aaa_submit_model(0, g_brqImpactMesh3, &record->angles, (Vec3Fx *)&record->x,
                         &record->scale, record->param_a + 23, 2, 0, 0);
    if (record->param_a < 8)
        record->param_a++;
    else
        brq_clear_record(record);
}

void brq_apply_queued_hits(BrqEntitySlot *queue)
{
    Uint16 row, col;
    BrqObject *target;
    Uint32 direction;

    g_brq_queued_hit_filter = 0;
    if (queue->flags) {
        queue->flags = FIXED_ONE;
        queue->attack = 70;
        for (row = 0; row < 4; row++) {
            for (col = 0; col < 4; col++) {
                if (queue->work.hit_rows[row].hits[col] != 0xff) {
                    target = &g_brq_objects[queue->work.hit_rows[row].hits[col] & 0x3f];
                    if (target->shape && !(target->flags & 0x1000)) {
                        direction = (queue->work.hit_rows[row].hits[col] & 0xc0) << 16;
                        direction ^= 0x800000;
                        brq_apply_hit((BrqObject *)queue, target, 0,
                                     direction, 10 * FIXED_ONE);
                    }
                    queue->work.hit_rows[row].hits[col] = 0xff;
                }
            }
        }
        queue->flags = 0;
    }
}
