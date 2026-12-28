#include "baroque/brq_internal.h"
#include "baroque/brq_player.h"
#include "baroque/bright.h"

void brq_update_floor_exit(BrqObject *object);

/* 060640ec */
void brq_begin_floor_exit(BrqObject *object)
{
    Uint16 depth;

    object->update = brq_update_floor_exit;
    object->flags |= 0x1000;
    object->state = 0;
    object->velocity.y = FIXED_ONE;
    object->angles.x &= 0xff0000;
    object->angles.y &= 0xff0000;
    object->angles.z &= 0xff0000;
    object->sub_state = 0;
    SCL_SetColOffsetA(0, 0, 0);
    SCL_SetColOffset(71, 0);
    brq_store_reserve_items();
    BRQ_PLAYER->exit_floor = BRQ_PLAYER->floor;
    BRQ_PLAYER->exit_x = object->x;
    BRQ_PLAYER->exit_z = object->z;
    depth = BRQ_PLAYER->floor & 255;
    switch (BRQ_PLAYER->floor & 0xff00) {
    case 0x100:
        if (depth > BRQ_PLAYER->deepest_a)
            BRQ_PLAYER->deepest_a = depth;
        break;
    case 0x200:
        if (depth > BRQ_PLAYER->deepest_b)
            BRQ_PLAYER->deepest_b = depth;
        break;
    }
    BRQ_PLAYER->progress_flags |= 0x10000;
}

typedef struct BrqExitMotion {
    BrqObjectFn update;
    Vec3Fx angles, position, velocity;
    unsigned char pad_0x28[46];
    Uint16 fade, state;
    unsigned char pad_0x5a[6];
    Fixed32 start_x, start_z, radius, speed;
} BrqExitMotion;

/* 060641b4 */
void brq_update_floor_exit(BrqObject *player)
{
    BrqExitMotion *object = (BrqExitMotion *)player;

    switch (object->state) {
    case BRQ_FLOOR_EXIT_ASCENT:
        object->position.y += object->velocity.y;
        object->velocity.y += 0x4000;
        if (object->position.y > -0x28ccc8) {
            object->velocity.y = 20;
            object->state++;
        }
        object->fade--;
        break;
    case BRQ_FLOOR_EXIT_SPIN:
        if (!--object->velocity.y) {
            object->start_x = object->position.x;
            object->start_z = object->position.z;
            object->radius = -object->position.y;
            object->speed = 0x8000;
            object->state++;
            aaa_play_sfx(0, g_brq_floor_music ? 4 : 0, NULL);
        }
        object->fade -= 2;
        break;
    case BRQ_FLOOR_EXIT_DESCENT:
        object->angles.x = (object->angles.x - object->speed) & 0xff0000;
        if (object->angles.x < 0xc00000)
            object->angles.x = 0xc00000;
        else
            object->speed += 0x1000;
        brq_set_velocity(object->radius, (object->angles.x + 0x400000) & 0xff0000,
                         object->angles.y, (BrqObject *)object);
        object->position.x = object->start_x + object->velocity.x;
        object->position.y = object->velocity.y;
        object->position.z = object->start_z + object->velocity.z;
        object->fade -= 6;
        break;
    }
    if (object->fade > 0xff00) {
        SCL_SetColOffsetA(object->fade, object->fade, object->fade);
    } else {
        g_brq_player_work[6] |= 0x6000;
        SCL_SetFrameInterval();
        SCL_DisableDisplay(15);
        SCL_DisableColOffset(71);
        aaa_play_sfx(0, 0, NULL);
    }
}
