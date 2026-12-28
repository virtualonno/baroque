#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_object.h"

enum {
    BRQ_FLARE_PHASE_ARM = 0,
    BRQ_FLARE_PHASE_SPREAD = 1,
    BRQ_FLARE_PHASE_EXPAND = 2,
    BRQ_FLARE_PHASE_EXPAND_FAST = 3,
    BRQ_FLARE_PHASE_HIT = 4,
    BRQ_FLARE_PHASE_RETRACT = 5,
    BRQ_FLARE_PHASE_DAMAGE = 9,
    BRQ_FLARE_PHASE_SHRINK_A = 10,
    BRQ_FLARE_PHASE_SHRINK_B = 11,
    BRQ_FLARE_PHASE_SHRINK_C = 12,
    BRQ_FLARE_PHASE_SHRINK_D = 13,
    BRQ_FLARE_PHASE_SHRINK_E = 14,
    BRQ_FLARE_PHASE_IDLE = 40
};

enum {
    BRQ_SPARK_NORTH = 0,
    BRQ_SPARK_EAST = 1,
    BRQ_SPARK_SOUTH = 2,
    BRQ_SPARK_WEST = 3
};

enum {
    BRQ_SPARK_CORNER_SOUTHWEST = 0,
    BRQ_SPARK_CORNER_NORTHWEST = 1,
    BRQ_SPARK_CORNER_NORTHEAST = 2,
    BRQ_SPARK_CORNER_SOUTHEAST = 3
};

void brq_update_fixture_spark(BrqEntityRecord *spark);

void brq_update_flare_trap(BrqEntitySlot *slot)
{
    Vec3Fx position;
    Uint32 flags;
    BrqObject *object;
    BrqEntityRecord *spark;

    /* Active flare traps cycle phases 0..5 (arm/spread) -> 9 (damage & flames) -> 10..14 (retract) -> 40. */
    if (BRQ_PLAYER->flags & 0x400000) {
        position = slot->position;
        switch (slot->work.flare.phase) {
        case BRQ_FLARE_PHASE_ARM:
            if (++slot->work.flare.timer > 40) {
                slot->work.flare.timer = 0;
                slot->work.flare.phase = BRQ_FLARE_PHASE_SPREAD;
                slot->work.flare.variant = 6;
            }
            break;
        case BRQ_FLARE_PHASE_SPREAD:
            if (!slot->work.flare.timer && brq_ground_distance((BrqObject *)slot, g_brq_objects) < 640 * FIXED_ONE) {
                aaa_play_sfx(0xaa39, 0, slot);
                brq_emit_fixture_sparks(slot);
            }
            slot->work.flare.timer++;
            if (slot->work.flare.spread < FIXED_ONE) {
                slot->work.flare.spread += 0x8000;
            } else {
                slot->work.flare.phase = BRQ_FLARE_PHASE_RETRACT;
                slot->work.flare.timer = 0;
            }
            break;
        case BRQ_FLARE_PHASE_EXPAND:
            slot->work.flare.spread += FIXED_ONE;
            if (slot->work.flare.spread > 5 * FIXED_ONE)
                slot->work.flare.phase = BRQ_FLARE_PHASE_EXPAND_FAST;
            break;
        case BRQ_FLARE_PHASE_EXPAND_FAST:
            slot->work.flare.spread += 0x6666;
            if (slot->work.flare.spread > 7 * FIXED_ONE)
                slot->work.flare.phase = BRQ_FLARE_PHASE_HIT;
            /* fall through */
        case BRQ_FLARE_PHASE_HIT:
            slot->work.flare.spread += 0x3333;
            if (slot->work.flare.spread > 9 * FIXED_ONE)
                slot->work.flare.phase = BRQ_FLARE_PHASE_DAMAGE;
            break;
        case BRQ_FLARE_PHASE_RETRACT:
            if (slot->work.flare.spread > 0xcccc) {
                slot->work.flare.spread -= 0x3333;
            } else {
                slot->work.flare.phase = BRQ_FLARE_PHASE_EXPAND;
                slot->work.flare.timer = 0;
            }
            break;
        case BRQ_FLARE_PHASE_DAMAGE:
            object = g_brq_objects;
            flags = slot->flags;
            if (slot->work.flare.hit_timer > 4) {
                do {
                    if (brq_ground_distance((BrqObject *)slot, object) < 128 * FIXED_ONE &&
                        object->shape && !(object->flags & 0x1000)) {
                        slot->flags = 0;
                        slot->attack = 50;
                        brq_apply_hit((BrqObject *)slot, object, 0, 0, 0);
                        if (object == g_brq_objects)
                            aaa_play_sfx(0xaaab, 0, NULL);
                    }
                    object++;
                } while (object < &g_brq_objects[15]);
                slot->work.flare.hit_timer = 0;
            } else {
                slot->work.flare.hit_timer++;
            }
            slot->flags = flags;
            /* On hit-check frames (hit_timer > 4), the loop above leaves object at &g_brq_objects[15] instead of the player. */
            if (brq_ground_distance((BrqObject *)slot, object) < 640 * FIXED_ONE &&
                (++slot->work.flare.flare_timer & 2)) {
                spark = brq_attach_record((BrqObject *)slot, brq_update_fixture_flare);
                if (spark) {
                    spark->x = position.x;
                    spark->y = position.y;
                    spark->z = position.z;
                    switch (slot->flags & 0xc000) {
                    case BRQ_FIXTURE_NORTH:
                        spark->z += 50 * FIXED_ONE;
                        spark->param_d.spark_dir = BRQ_SPARK_NORTH;
                        break;
                    case BRQ_FIXTURE_EAST:
                        spark->x += 50 * FIXED_ONE;
                        spark->param_d.spark_dir = BRQ_SPARK_EAST;
                        break;
                    case BRQ_FIXTURE_SOUTH:
                        spark->z -= 50 * FIXED_ONE;
                        spark->param_d.spark_dir = BRQ_SPARK_SOUTH;
                        break;
                    case BRQ_FIXTURE_WEST:
                        spark->x -= 50 * FIXED_ONE;
                        spark->param_d.spark_dir = BRQ_SPARK_WEST;
                        break;
                    }
                }
            }
            if (slot->work.flare.timer == 1 && brq_ground_distance((BrqObject *)slot, g_brq_objects) < 640 * FIXED_ONE) {
                switch (g_brq_stage_key) {
                case BRQ_FLOOR_FLARE_A: aaa_play_sfx(0x707, 0, slot); break;
                case BRQ_FLOOR_FLARE_B: aaa_play_sfx(0x806, 0, slot); break;
                case BRQ_FLOOR_FLARE_C: aaa_play_sfx(0x906, 0, slot); break;
                case BRQ_FLOOR_ROUTE_A: aaa_play_sfx(0x906, 0, slot); break;
                case BRQ_FLOOR_BOSS:
                case BRQ_FLOOR_ENDING_A: aaa_play_sfx(0xa04, 0, slot); break;
                }
            }
            if (++slot->work.flare.timer > 20) {
                slot->work.flare.flare_timer = 0;
                slot->work.flare.timer = 0;
                slot->work.flare.phase = BRQ_FLARE_PHASE_SHRINK_A;
            }
            break;
        case BRQ_FLARE_PHASE_SHRINK_A:
            slot->work.flare.spread -= 0x3333;
            if (slot->work.flare.spread < 8 * FIXED_ONE)
                slot->work.flare.phase = BRQ_FLARE_PHASE_SHRINK_B;
            break;
        case BRQ_FLARE_PHASE_SHRINK_B:
            slot->work.flare.spread -= 0x9999;
            if (slot->work.flare.spread < 6 * FIXED_ONE)
                slot->work.flare.phase = BRQ_FLARE_PHASE_SHRINK_C;
            break;
        case BRQ_FLARE_PHASE_SHRINK_C:
            slot->work.flare.spread -= FIXED_ONE;
            if (slot->work.flare.spread < 3 * FIXED_ONE)
                slot->work.flare.phase = BRQ_FLARE_PHASE_SHRINK_D;
            break;
        case BRQ_FLARE_PHASE_SHRINK_D:
            slot->work.flare.spread -= 0x16666;
            if (slot->work.flare.spread < FIXED_ONE) {
                slot->work.flare.phase = BRQ_FLARE_PHASE_SHRINK_E;
                if (brq_ground_distance((BrqObject *)slot, g_brq_objects) < 640 * FIXED_ONE)
                    aaa_play_sfx(0xaa92, 0, slot);
            }
            break;
        case BRQ_FLARE_PHASE_SHRINK_E:
            slot->work.flare.spread -= 0x16666;
            if (slot->work.flare.spread < 0) {
                slot->work.flare.spread = 0;
                slot->work.flare.phase = BRQ_FLARE_PHASE_IDLE;
            }
            break;
        case BRQ_FLARE_PHASE_IDLE:
            slot->work.flare.phase = BRQ_FLARE_PHASE_ARM;
            slot->work.flare.spread = 0;
            break;
        default:
            slot->work.flare.phase++;
            break;
        }
        /* Draw four symmetric quadrant panels offset by spread along the wall plane selected by flags & 0xC000. */
        switch (slot->flags & 0xc000) {
        case BRQ_FIXTURE_NORTH: slot->position.x += slot->work.flare.spread; break;
        case BRQ_FIXTURE_EAST: slot->position.z -= slot->work.flare.spread; break;
        case BRQ_FIXTURE_SOUTH: slot->position.x -= slot->work.flare.spread; break;
        case BRQ_FIXTURE_WEST: slot->position.z += slot->work.flare.spread; break;
        }
        slot->position.y -= slot->work.flare.spread;
        slot->angles.z = 0;
        brq_draw_fixture(slot);
        slot->position = position;
        switch (slot->flags & 0xc000) {
        case BRQ_FIXTURE_NORTH: slot->position.x += slot->work.flare.spread; break;
        case BRQ_FIXTURE_EAST: slot->position.z -= slot->work.flare.spread; break;
        case BRQ_FIXTURE_SOUTH: slot->position.x -= slot->work.flare.spread; break;
        case BRQ_FIXTURE_WEST: slot->position.z += slot->work.flare.spread; break;
        }
        slot->position.y += slot->work.flare.spread;
        slot->angles.z = 0x400000;
        brq_draw_fixture(slot);
        slot->position = position;
        switch (slot->flags & 0xc000) {
        case BRQ_FIXTURE_NORTH: slot->position.x -= slot->work.flare.spread; break;
        case BRQ_FIXTURE_EAST: slot->position.z += slot->work.flare.spread; break;
        case BRQ_FIXTURE_SOUTH: slot->position.x += slot->work.flare.spread; break;
        case BRQ_FIXTURE_WEST: slot->position.z -= slot->work.flare.spread; break;
        }
        slot->position.y += slot->work.flare.spread;
        slot->angles.z = 0x800000;
        brq_draw_fixture(slot);
        slot->position = position;
        switch (slot->flags & 0xc000) {
        case BRQ_FIXTURE_NORTH: slot->position.x -= slot->work.flare.spread; break;
        case BRQ_FIXTURE_EAST: slot->position.z += slot->work.flare.spread; break;
        case BRQ_FIXTURE_SOUTH: slot->position.x += slot->work.flare.spread; break;
        case BRQ_FIXTURE_WEST: slot->position.z -= slot->work.flare.spread; break;
        }
        slot->position.y -= slot->work.flare.spread;
        slot->angles.z = 0xc00000;
        brq_draw_fixture(slot);
        slot->position = position;
    } else {
        slot->angles.z = 0;
        brq_draw_fixture(slot);
        slot->angles.z = 0x400000;
        brq_draw_fixture(slot);
        slot->angles.z = 0x800000;
        brq_draw_fixture(slot);
        slot->angles.z = 0xc00000;
        brq_draw_fixture(slot);
    }
}

/* 0606cd30 */
void brq_update_fixture_flare(BrqEntityRecord *spark)
{
    Uint16 delays[9] = { 1, 2, 2, 2, 2, 2, 3, 4, 2 };

    if (!(spark->flags & 1)) {
        spark->y = -64 * FIXED_ONE;
        spark->scale.x = spark->scale.y = spark->scale.z = 0x28000;
        spark->param_a = 0;
        spark->param_b = 0;
        spark->param_c = delays[0];
        spark->displacement.x = ((brq_rng_next() & 20) + 20) * 10;
        if (brq_rng_next() & 1)
            spark->origin.y = brq_rng_next() & 0x30000;
        else
            spark->origin.y = -(brq_rng_next() & 0x30000);
        spark->origin.x = 0;
        spark->origin.z = 0;
        switch (spark->param_d.spark_dir) {
        case BRQ_SPARK_NORTH:
        case BRQ_SPARK_SOUTH:
            if (brq_random_range(0, 1) & 1)
                spark->origin.x = (Fixed32)(brq_random_range(0, 2) * 65536.0);
            else
                spark->origin.x -= (Fixed32)(brq_random_range(0, 2) * 65536.0);
            break;
        case BRQ_SPARK_EAST:
        case BRQ_SPARK_WEST:
            if (brq_random_range(0, 1) & 1)
                spark->origin.z = (Fixed32)(brq_random_range(0, 2) * 65536.0);
            else
                spark->origin.z -= (Fixed32)(brq_random_range(0, 2) * 65536.0);
            break;
        }
        spark->flags |= 1;
    }
    if (spark->param_a < 8) {
        brq_draw_visible_actor((BrqObject *)spark, 0, g_brqImpactMesh3, &spark->angles,
                               (Vec3Fx *)&spark->x, &spark->scale, spark->param_a + 23, 4, 0, 0x100);
    }
    if (!--spark->param_c) {
        if (++spark->param_a == 8) {
            brq_clear_record(spark);
            return;
        }
        spark->param_c = delays[++spark->param_b];
    }
    spark->scale.x += FIXED_ONE;
    spark->scale.y += FIXED_ONE;
    spark->age++;
    switch (spark->param_d.spark_dir) {
    case BRQ_SPARK_NORTH:
        spark->z -= (Fixed32)((spark->displacement.x / 40) * 65536.0);
        spark->x += spark->origin.x;
        break;
    case BRQ_SPARK_EAST:
        spark->x -= (Fixed32)((spark->displacement.x / 40) * 65536.0);
        spark->z += spark->origin.z;
        break;
    case BRQ_SPARK_SOUTH:
        spark->z += (Fixed32)((spark->displacement.x / 40) * 65536.0);
        spark->x += spark->origin.x;
        break;
    case BRQ_SPARK_WEST:
        spark->x += (Fixed32)((spark->displacement.x / 40) * 65536.0);
        spark->z += spark->origin.z;
        break;
    }
    if (spark->age & 1)
        spark->y += spark->origin.y;
    spark->displacement.x -= 6;
}

/* 0606d1ac */
void brq_emit_fixture_sparks(BrqEntitySlot *slot)
{
    BrqEntityRecord *spark;

    if (brq_ground_distance((BrqObject *)slot, g_brq_objects) >= 640 * FIXED_ONE)
        return;
    spark = brq_attach_record((BrqObject *)slot, brq_update_fixture_spark);
    if (spark) {
        brq_offset_cardinal(spark, (BrqObject *)slot);
        spark->angles.z = 0x600000;
        spark->displacement.x = BRQ_SPARK_CORNER_SOUTHWEST;
        spark->displacement.y = slot->work.base.variant * 65536.0;
    }
    spark = brq_attach_record((BrqObject *)slot, brq_update_fixture_spark);
    if (spark) {
        brq_offset_cardinal(spark, (BrqObject *)slot);
        spark->angles.z = 0x200000;
        spark->displacement.x = BRQ_SPARK_CORNER_NORTHWEST;
        spark->displacement.y = slot->work.base.variant * 65536.0;
    }
    spark = brq_attach_record((BrqObject *)slot, brq_update_fixture_spark);
    if (spark) {
        brq_offset_cardinal(spark, (BrqObject *)slot);
        spark->angles.z = 0x600000;
        spark->displacement.x = BRQ_SPARK_CORNER_NORTHEAST;
        spark->displacement.y = slot->work.base.variant * 65536.0;
    }
    spark = brq_attach_record((BrqObject *)slot, brq_update_fixture_spark);
    if (spark) {
        brq_offset_cardinal(spark, (BrqObject *)slot);
        spark->angles.z = 0x200000;
        spark->displacement.x = BRQ_SPARK_CORNER_SOUTHEAST;
        spark->displacement.y = slot->work.base.variant * 65536.0;
    }
}

/* 0606d334 */
void brq_offset_cardinal(BrqEntityRecord *record, BrqObject *object)
{
    switch ((Uint32)object->heading & 0xc000) {
    case BRQ_FIXTURE_NORTH:
        record->z += 0x320000;
        record->param_d.spark_dir = BRQ_SPARK_NORTH;
        break;
    case BRQ_FIXTURE_EAST:
        record->x += 0x320000;
        record->param_d.spark_dir = BRQ_SPARK_EAST;
        break;
    case BRQ_FIXTURE_SOUTH:
        record->z -= 0x320000;
        record->param_d.spark_dir = BRQ_SPARK_SOUTH;
        break;
    case BRQ_FIXTURE_WEST:
        record->x -= 0x320000;
        record->param_d.spark_dir = BRQ_SPARK_WEST;
        break;
    }
}

/* 0606d3b4 */
void brq_update_fixture_spark(BrqEntityRecord *spark)
{
    Uint16 delays[9] = { 1, 1, 1, 1, 2, 2, 3, 4, 2 };

    if (!(spark->flags & 1)) {
        spark->y = -64 * FIXED_ONE;
        spark->displacement.z = spark->scale.x = spark->scale.z = 3 * FIXED_ONE;
        spark->scale.y = spark->displacement.y;
        spark->param_a = 2;
        spark->param_b = 0;
        spark->param_c = delays[0];
        /* Fixture facing selects the plane; the spark index selects a corner. */
        switch (spark->param_d.spark_dir) {
        case BRQ_SPARK_NORTH:
            spark->origin.z = 0;
            switch (spark->displacement.x) {
            case BRQ_SPARK_CORNER_SOUTHWEST:
                spark->origin.x = -3 * FIXED_ONE;
                spark->origin.y = -3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_NORTHWEST:
                spark->origin.x = -3 * FIXED_ONE;
                spark->origin.y = 3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_NORTHEAST:
                spark->origin.x = 3 * FIXED_ONE;
                spark->origin.y = 3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_SOUTHEAST:
                spark->origin.x = 3 * FIXED_ONE;
                spark->origin.y = -3 * FIXED_ONE;
                break;
            }
            break;
        case BRQ_SPARK_EAST:
            spark->origin.x = 0;
            switch (spark->displacement.x) {
            case BRQ_SPARK_CORNER_SOUTHWEST:
                spark->origin.z = 3 * FIXED_ONE;
                spark->origin.y = -3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_NORTHWEST:
                spark->origin.z = 3 * FIXED_ONE;
                spark->origin.y = 3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_NORTHEAST:
                spark->origin.z = -3 * FIXED_ONE;
                spark->origin.y = 3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_SOUTHEAST:
                spark->origin.z = -3 * FIXED_ONE;
                spark->origin.y = -3 * FIXED_ONE;
                break;
            }
            break;
        case BRQ_SPARK_SOUTH:
            spark->origin.z = 0;
            switch (spark->displacement.x) {
            case BRQ_SPARK_CORNER_SOUTHWEST:
                spark->origin.x = 3 * FIXED_ONE;
                spark->origin.y = -3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_NORTHWEST:
                spark->origin.x = 3 * FIXED_ONE;
                spark->origin.y = 3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_NORTHEAST:
                spark->origin.x = -3 * FIXED_ONE;
                spark->origin.y = 3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_SOUTHEAST:
                spark->origin.x = -3 * FIXED_ONE;
                spark->origin.y = -3 * FIXED_ONE;
                break;
            }
            break;
        case BRQ_SPARK_WEST:
            spark->origin.x = 0;
            switch (spark->displacement.x) {
            case BRQ_SPARK_CORNER_SOUTHWEST:
                spark->origin.z = -3 * FIXED_ONE;
                spark->origin.y = -3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_NORTHWEST:
                spark->origin.z = -3 * FIXED_ONE;
                spark->origin.y = 3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_NORTHEAST:
                spark->origin.z = 3 * FIXED_ONE;
                spark->origin.y = 3 * FIXED_ONE;
                break;
            case BRQ_SPARK_CORNER_SOUTHEAST:
                spark->origin.z = 3 * FIXED_ONE;
                spark->origin.y = -3 * FIXED_ONE;
                break;
            }
            break;
        }
        spark->x += spark->origin.x * 12;
        spark->y += spark->origin.y * 12;
        spark->z += spark->origin.z * 12;
        spark->flags |= 1;
    }
    if (spark->param_a < 8) {
        brq_draw_visible_actor((BrqObject *)spark, 0, g_brqImpactMesh3, &spark->angles,
                               (Vec3Fx *)&spark->x, &spark->scale, spark->param_a + 23, 4, 0, 0x100);
    }
    if (!--spark->param_c) {
        if (++spark->param_a == 8) {
            brq_clear_record(spark);
            return;
        }
        spark->param_c = delays[++spark->param_b];
    }
    spark->displacement.z -= 0x6666;
    spark->displacement.y -= FIXED_ONE;
    if (spark->displacement.y < 0 || spark->displacement.z < 0) {
        brq_clear_record(spark);
        return;
    }
    spark->scale.x = spark->displacement.z;
    spark->scale.y = spark->displacement.y;
    if (++spark->age & 1) {
        spark->scale.x -= 0x3333;
        spark->scale.y -= 0x3333;
    } else {
        spark->scale.x += 0x3333;
        spark->scale.y += 0x3333;
    }
    spark->x += spark->origin.x;
    spark->y += spark->origin.y;
    spark->z += spark->origin.z;
    if (spark->origin.z) {
        if (spark->origin.z > 0)
            spark->origin.z -= 0x3333;
        else
            spark->origin.z += 0x3333;
    }
    if (spark->origin.x) {
        if (spark->origin.x > 0)
            spark->origin.x -= 0x3333;
        else
            spark->origin.x += 0x3333;
    }
    if (spark->origin.y) {
        if (spark->origin.y > 0)
            spark->origin.y -= 0x3333;
        else
            spark->origin.y += 0x3333;
    }
}

/* Each instance tracks its cycle and speed in the two bytes at +0x20. */
#define STEP_TURN(slot) \
    if (g_brq_player_work[6] & 0x400000) { \
        if (++slot->work.flare.phase < 150 && slot->work.flare.timer < 60) { \
            slot->work.flare.timer++; \
        } \
        if (slot->work.flare.phase >= 150 && slot->work.flare.timer > 20) { \
            slot->work.flare.timer--; \
        } \
        if (slot->work.flare.phase > 250) { \
            slot->work.flare.phase = 0; \
        } \
        slot->angles.z += (Fixed32)((Uint8)(slot->work.flare.timer / 5) * 65536.0); \
    }

/* 0606d714 */
BrqEntitySlot *brq_create_turning_fixture(void)
{
    BrqEntitySlot *slot = brq_create_entity(brq_update_turning_fixture);

    if (!slot) {
        return NULL;
    }
    return slot;
}

/* 0606d744 */
void brq_update_turning_fixture(BrqEntitySlot *slot)
{
    STEP_TURN(slot);
    brq_draw_fixture(slot);
}

/* 0606d824 */
BrqEntitySlot *brq_create_triple_turning_fixture(void)
{
    BrqEntitySlot *slot = brq_create_entity(brq_update_triple_turning_fixture);

    if (!slot) {
        return NULL;
    }
    return slot;
}

/* 0606d854 */
void brq_update_triple_turning_fixture(BrqEntitySlot *slot)
{
    Vec3Fx angles, position;
    Uint32 flags;

    position.x = slot->position.x;
    position.z = slot->position.z;
    angles.y = slot->angles.y;
    flags = slot->flags;
    STEP_TURN(slot);
    brq_draw_fixture(slot);
    slot->position.x -= 0x3800000;
    brq_draw_fixture(slot);
    slot->position.x += 0x4800000;
    slot->position.z -= 0x3000000;
    slot->flags = (slot->flags & ~0xc000) | 0x4000;
    brq_draw_fixture(slot);
    slot->position.x = position.x;
    slot->position.z = position.z;
    slot->angles.y = angles.y;
    slot->flags = flags;
}

/* 0606d99c */
BrqEntitySlot *brq_create_paired_turning_fixture(void)
{
    BrqEntitySlot *slot = brq_create_entity(brq_update_paired_turning_fixture);

    if (!slot) {
        return NULL;
    }
    return slot;
}

/* 0606d9cc */
void brq_update_paired_turning_fixture(BrqEntitySlot *slot)
{
    Vec3Fx angles, position;
    Uint32 flags;

    position.x = slot->position.x;
    position.z = slot->position.z;
    angles.y = slot->angles.y;
    flags = slot->flags;
    STEP_TURN(slot);
    brq_draw_fixture(slot);
    slot->flags = (slot->flags & ~0xc000) | 0x4000;
    slot->position.x += 0x2000000;
    brq_draw_fixture(slot);
    slot->position.x = position.x;
    slot->position.z = position.z;
    slot->angles.y = angles.y;
    slot->flags = flags;
}

/* 0606daf8 */
BrqEntitySlot *brq_create_quad_turning_fixture(void)
{
    BrqEntitySlot *slot = brq_create_entity(brq_update_quad_turning_fixture);

    if (!slot) {
        return NULL;
    }
    return slot;
}

/* 0606db28 */
void brq_update_quad_turning_fixture(BrqEntitySlot *slot)
{
    Vec3Fx angles, position;
    Uint32 flags;

    position.x = slot->position.x;
    position.z = slot->position.z;
    angles.y = slot->angles.y;
    flags = slot->flags;
    STEP_TURN(slot);
    brq_draw_fixture(slot);
    slot->flags = (slot->flags & ~0xc000) | 0x4000;
    slot->position.x += 0x2000000;
    slot->position.z -= 0x800000;
    brq_draw_fixture(slot);
    slot->flags = (slot->flags & ~0xc000) | 0x8000;
    slot->position.x -= 0x1000000;
    slot->position.z -= 0x3800000;
    brq_draw_fixture(slot);
    slot->flags = (slot->flags & ~0xc000) | 0xc000;
    slot->position.x -= 0x2000000;
    slot->position.z += 0x1000000;
    brq_draw_fixture(slot);
    slot->position.x = position.x;
    slot->position.z = position.z;
    slot->angles.y = angles.y;
    slot->flags = flags;
}
