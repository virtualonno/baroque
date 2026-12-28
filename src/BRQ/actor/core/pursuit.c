#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/brq_dungeon.h"

/* Try forward, then the two sides, and finally reverse. */
const Uint16 g_brq_cardinal_pursuit_order[4] = { 0, 64, 192, 128 };
const Uint16 g_brq_diagonal_pursuit_order[4] = { 0, 192, 64, 128 };

/* 0605f694 */
void brq_pursue_target(BrqObject *object, BrqObject *target, Fixed32 speed, Uint32 turn)
{
    Vec3Fx velocity;
    BrqObjectStats *stats;
    BrqObject *hit;
    Fixed32 heading;
    Uint16 angle, i, saved;

    if (object->flags & 0x01000000)
        return;
    if (object->flags & 0x40000000)
        speed >>= 2;
    if (object->flags & 0x02000000) {
        brq_wander(object, speed, turn);
        return;
    }
    if (object->flags & 0x08000000) {
        brq_retreat_from_player(object, speed, turn);
        return;
    }
    velocity = object->velocity;
    stats = brq_object_stats(object);
    angle = brq_heading_to_object(object, target);
    heading = angle << 16;
    brq_set_velocity(speed, 0, heading, object);
    hit = brq_trace_object_and_world(object, g_brq_objects, 0);
    if (hit && hit != target) {
        saved = stats->move_heading;
        i = 0;
        if (saved != 0xffff) {
            stats->move_heading &= 255;
            if (!(saved & 0x8000)) {
                heading = (stats->move_heading ^ 128) << 16;
                brq_set_velocity(speed, 0, heading, object);
                if (!brq_trace_object_and_world(object, g_brq_objects, 0))
                    i = 0xffff;
            }
        }
        /* Try the four cardinal detours in the order for this octant. */
        angle &= 0xe0;
        for (; i < 4; i++) {
            switch (angle) {
            case 0: heading = g_brq_cardinal_pursuit_order[i]; break;
            case 32: heading = g_brq_diagonal_pursuit_order[i] + 64; break;
            case 64: heading = g_brq_cardinal_pursuit_order[i] + 64; break;
            case 96: heading = g_brq_diagonal_pursuit_order[i] + 128; break;
            case 128: heading = g_brq_cardinal_pursuit_order[i] + 128; break;
            case 160: heading = g_brq_diagonal_pursuit_order[i] + 192; break;
            case 192: heading = g_brq_cardinal_pursuit_order[i] + 192; break;
            case 224: heading = g_brq_diagonal_pursuit_order[i]; break;
            }
            heading &= 255;
            if (heading != stats->move_heading) {
                heading <<= 16;
                brq_set_velocity(speed, 0, heading, object);
                if (!brq_trace_object_and_world(object, g_brq_objects, 0))
                    break;
            }
        }
        if (i == 4) {
            object->velocity.x = 0;
            object->velocity.y = 0;
            object->velocity.z = 0;
            stats->move_heading = 0xffff;
        } else {
            stats->move_heading = ((heading >> 16) ^ 128) | (saved & 0x4000);
        }
    } else if (stats->move_heading == 0xffff || !(stats->move_heading & 0x4000)) {
        if (stats->move_heading & 0x8000)
            stats->move_heading = 0xffff;
        else
            stats->move_heading |= 0x8000;
    }
    if (object->heading != heading) {
        if (!turn)
            object->heading = heading;
        else
            object->heading = brq_approach_heading(object, heading, turn & 0xffffff);
        if (!(turn & 0x80000000)) {
            brq_set_velocity(speed, 0, object->heading, object);
            if (!brq_trace_object_and_world(object, g_brq_objects, 0))
                brq_actor_integrate_velocity((BrqActor *)object);
        }
        stats->move_heading |= 0x4000;
    } else {
        if (!brq_trace_object_and_world(object, g_brq_objects, 0))
            brq_actor_integrate_velocity((BrqActor *)object);
        if (stats->move_heading != 0xffff && (stats->move_heading & 0x4000))
            stats->move_heading &= ~0x4000;
    }
    object->velocity = velocity;
}

/* 0605f9f8 */
Fixed32 brq_approach_heading(BrqObject *object, Fixed32 target, Fixed32 step)
{
    Fixed32 yaw = object->heading;
    Fixed32 delta = (yaw - target) & 0xffffff;

    if (delta < 0x800000) {
        yaw -= step;
        if (delta < step)
            yaw = target;
    } else {
        yaw += step;
        if (step + delta > 0xffffff)
            yaw = target;
    }
    return yaw & 0xffffff;
}

/* 0605fa34 */
void brq_pursue_goal(BrqObject *object, BrqObject *target, Fixed32 speed, Uint32 turn)
{
    Vec3Fx velocity;
    BrqObject *goal;
    BrqRoom *room;
    BrqExit *exit, *best;
    Uint16 heading, number, count, angle, largest;

    velocity = object->velocity;
    heading = brq_heading_to_object(object, target);
    goal = brq_find_object_slot(65, 73);
    if (!goal) {
        brq_wander(object, speed, turn);
    } else {
        goal->y = 0;
        number = brq_object_room(object);
        if (number == 0xffff) {
            goal->x = (object->x & 0xff800000) + 0x400000;
            goal->z = (object->z & 0xff800000) + 0x400000;
            switch (brq_object_tile(object) & 255) {
            case BRQ_TILE_STRAIGHT_NORTH_SOUTH:
            case BRQ_TILE_DOOR_NORTH:
            case BRQ_TILE_DOOR_EAST:
                if (heading > 64 && heading < 192)
                    goal->z += 0x800000;
                else
                    goal->z -= 0x800000;
                break;
            case BRQ_TILE_STRAIGHT_EAST_WEST:
            case BRQ_TILE_DOOR_SOUTH:
            case BRQ_TILE_DOOR_WEST:
                if (heading >= 128)
                    goal->x += 0x800000;
                else
                    goal->x -= 0x800000;
                break;
            case BRQ_TILE_CORNER_A:
                if (heading > 96 && heading < 224)
                    goal->x += 0x800000;
                else
                    goal->z -= 0x800000;
                break;
            case BRQ_TILE_CORNER_B:
                if (heading > 32 && heading < 160)
                    goal->x -= 0x800000;
                else
                    goal->z -= 0x800000;
                break;
            case BRQ_TILE_CORNER_C:
                if (heading > 32 && heading < 160)
                    goal->z += 0x800000;
                else
                    goal->x += 0x800000;
                break;
            case BRQ_TILE_CORNER_D:
                if (heading > 96 && heading < 224)
                    goal->z += 0x800000;
                else
                    goal->x -= 0x800000;
                break;
            default:
                brq_wander(object, speed, turn);
                heading = 0xffff;
                break;
            }
            if (heading != 0xffff)
                brq_pursue_target(object, goal, speed, turn);
        } else {
            room = brq_room(number);
            /* Prefer the linked exit furthest from the target bearing. */
            largest = 0;
            best = NULL;
            exit = room->exits;
            count = room->exit_count;
            do {
                if (exit->flags & BRQ_EXIT_LINKED) {
                    goal->x = (exit->x << 23) - 0xfc00000;
                    goal->z = (exit->z << 23) - 0xfc00000;
                    goal->z = -goal->z;
                    switch (exit->flags & BRQ_EXIT_DIRECTION) {
                    case BRQ_EXIT_NORTH: goal->z += 0x800000; break;
                    case BRQ_EXIT_SOUTH: goal->z -= 0x800000; break;
                    case BRQ_EXIT_WEST: goal->x -= 0x800000; break;
                    case BRQ_EXIT_EAST: goal->x += 0x800000; break;
                    }
                    angle = (brq_heading_to_object(object, goal) - heading) & 255;
                    if (angle != 128 && (angle & 128))
                        angle = (angle ^ 255) + 1;
                    if (angle > largest || !best) {
                        best = exit;
                        largest = angle;
                    }
                }
                exit++;
            } while (--count);
            if (best) {
                goal->x = (best->x << 23) - 0xfc00000;
                goal->z = (best->z << 23) - 0xfc00000;
                goal->z = -goal->z;
                if ((object->x & 0xff800000) == (goal->x & 0xff800000) &&
                    (object->z & 0xff800000) == (goal->z & 0xff800000)) {
                    switch (best->flags & BRQ_EXIT_DIRECTION) {
                    case BRQ_EXIT_NORTH: goal->z += 0x800000; break;
                    case BRQ_EXIT_SOUTH: goal->z -= 0x800000; break;
                    case BRQ_EXIT_EAST: goal->x += 0x800000; break;
                    case BRQ_EXIT_WEST: goal->x -= 0x800000; break;
                    }
                }
                brq_pursue_target(object, goal, speed, turn);
            }
        }
        brq_release_object(goal);
    }
    object->velocity = velocity;
}
