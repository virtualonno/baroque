#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_hud.h"
#include "baroque/brq_items.h"
#include "baroque/brq_player.h"
#include "baroque/render.h"
#include "baroque/brq_dungeon.h"

#define PAD g_brq_pads[0]
#define AXIS PAD.analog_axes
#define DEAD_ZONE ((Sint32)BRQ_PLAYER->analog_dead_zone)

Uint32 g_brq_turn_speed_factor __attribute__((section(".b0"))) = 0;
BrqOverlay g_brq_overlay_state __attribute__((section(".b1"))) = { 0 };

enum {
    BRQ_RANDOM_MOVE_LEFT = 0,
    BRQ_RANDOM_MOVE_RIGHT = 1,
    BRQ_RANDOM_MOVE_UP = 2,
    BRQ_RANDOM_MOVE_DOWN = 3,
    BRQ_RANDOM_MOVE_SHOULDER = 4,
    BRQ_RANDOM_MOVE_LAST = 5,
    BRQ_PAD_STRAFE_LEFT = 8,
    BRQ_PAD_STRAFE_RIGHT = 128,
    BRQ_PICKUP_EFFECT_HP = 0,
    BRQ_PICKUP_EFFECT_VITALITY = 0x1000,
    BRQ_PICKUP_EFFECT_EXPERIENCE = 0x2000
};

/* 0605b53c */
BrqObject *brq_create_player(void)
{
    BrqObject *player;

    player = brq_create_object(brq_update_player, BRQ_OBJECT_POOL_PLAYER, 0);
    player->shape = &g_brq_player_shape;
    player->y = -51 * FIXED_ONE;
    player->state = 0;
    player->spread.word = 0;
    player->work_x = 0;
    player->work_z = 0;
    player->work_word = 0;
    g_brq_contact_item = NULL;
    return player;
}

/* 0605b598 */
void brq_update_player(BrqObject *player)
{
    Uint32 mode;
    Uint16 *buttons;

    if ((player->flags & 0x1000) || g_brq_overlay_state.update != NULL) {
        return;
    }
    if (!(BRQ_PLAYER->flags & 2)) {
        buttons = BRQ_PLAYER->buttons;
        if (g_brq_pad_trigger & buttons[1]) {
            brq_open_inventory();
            player->state = 0;
            return;
        }
        if (g_brq_pad_trigger & buttons[3]) {
            brq_open_map();
            return;
        }
    }
    mode = g_brq_floor_music ? 4 : 0;
    if ((BRQ_PLAYER->progress_flags & 0x20000) && g_brq_floor_music != 0x2fcd &&
        brq_object_room(player) == 7) {
        g_brq_floor_music = 0x2fcd;
    } else {
        mode = 0xffff;
    }
    if (mode != 0xffff) {
        aaa_play_sfx(g_brq_floor_music, mode, 0);
    }
    brq_update_player_motion(player);
    brq_pick_up_contact_item(player);
    brq_update_player_attack(player);
    brq_check_player_triggers(player);
}

/* 0605b6a8 */
void brq_update_player_motion(BrqObject *p)
{
    Vec3Fx position, velocity;
    Uint16 result, i, sound;
    Fixed32 speed, angle, x, y, left, right, side, negative, distance;
    Fixed32 forward, back, strafe;
    BrqObject *hit;

    p->velocity.x = p->velocity.y = p->velocity.z = angle = 0;
    result = 0;
    speed = 0;
    if (p->flags & 0x1000000) {
        forward = back = strafe = 0;
    } else if (p->flags & 0x40000000) {
        forward = 0x48000;
        back = 0x20000;
        strafe = 0x30000;
    } else {
        forward = 0x90000;
        back = 0x40000;
        strafe = 0x60000;
    }

    /* Analog pad: shoulder pressure controls strafing. */
    if (PAD.pad_id == BRQ_PAD_ID_ANALOG_3D) {
        if ((p->flags & BRQ_STATUS_EFFECT_02) &&
            ((AXIS[2] | (*(SaturnUint16Alias *)AXIS != 0x8080)) | AXIS[3])) {
            if (!(g_brq_floor_start_timer & 7))
                g_brq_random_move_direction = brq_random_range(BRQ_RANDOM_MOVE_LEFT, BRQ_RANDOM_MOVE_LAST);
            AXIS[0] = BRQ_ANALOG_AXIS_NEUTRAL;
            AXIS[1] = BRQ_ANALOG_AXIS_NEUTRAL;
            AXIS[2] = BRQ_ANALOG_AXIS_MIN;
            AXIS[3] = BRQ_ANALOG_AXIS_MIN;
            switch (g_brq_random_move_direction) {
            case BRQ_RANDOM_MOVE_LEFT: AXIS[0] = BRQ_ANALOG_AXIS_MIN; break;
            case BRQ_RANDOM_MOVE_RIGHT: AXIS[0] = BRQ_ANALOG_AXIS_MAX; break;
            case BRQ_RANDOM_MOVE_UP: AXIS[1] = BRQ_ANALOG_AXIS_MIN; break;
            case BRQ_RANDOM_MOVE_DOWN: AXIS[1] = BRQ_ANALOG_AXIS_MAX; break;
            case BRQ_RANDOM_MOVE_SHOULDER: AXIS[2] = BRQ_ANALOG_AXIS_MIN; break;
            default: AXIS[3] = BRQ_ANALOG_AXIS_MAX; break;
            }
        }
        x = (AXIS[0] << 16) - 0x800000;
        y = (AXIS[1] << 16) - 0x800000;
        left = AXIS[2] << 16;
        right = AXIS[3] << 16;
        if (!left || !right) {
            if (left) {
                angle = (p->angles.y - 0x400000) & 0xff0000;
                speed = MTH_Div(MTH_Mul(strafe, left), 0xff0000);
                result += brq_try_player_step(p, angle, speed);
            } else if (right) {
                angle = (p->angles.y + 0x400000) & 0xff0000;
                speed = MTH_Div(MTH_Mul(strafe, right), 0xff0000);
                result += brq_try_player_step(p, angle, speed);
            }
        }
        if (y) {
            if (y < 0) {
                if (y < -DEAD_ZONE) {
                    angle = p->angles.y;
                    speed = MTH_Div(MTH_Mul(forward, -y - DEAD_ZONE), 0x800000 - DEAD_ZONE);
                    result += brq_try_player_step(p, angle, speed);
                }
            } else if (y > DEAD_ZONE) {
                angle = p->angles.y ^ 0x800000;
                speed = MTH_Div(MTH_Mul(back, y - DEAD_ZONE), 0x7e0000 - DEAD_ZONE);
                result += brq_try_player_step(p, angle, speed);
            }
        }
        if (x) {
            if (x < 0) {
                if (x < -DEAD_ZONE)
                    p->angles.y = (p->angles.y - MTH_Div(MTH_Mul(0x45000, -x - DEAD_ZONE), 0x800000 - DEAD_ZONE)) & 0xffffff;
            } else if (x > DEAD_ZONE) {
                p->angles.y = (p->angles.y + MTH_Div(MTH_Mul(0x45000, x - DEAD_ZONE), 0x7e0000 - DEAD_ZONE)) & 0xffffff;
            }
        }
        p->heading = p->angles.y;
    }

    /* Digital pad: ramp the turn rate while a direction is held. */
    if (PAD.pad_id == 2) {
        if ((p->flags & 0x2000000) && (PAD.held & 0xf088)) {
            if (!(g_brq_floor_start_timer & 7))
                g_brq_random_move_direction = brq_random_range(BRQ_RANDOM_MOVE_LEFT, BRQ_RANDOM_MOVE_LAST);
            switch (g_brq_random_move_direction) {
            case BRQ_RANDOM_MOVE_LEFT: PAD.held = PAD_LEFT; break;
            case BRQ_RANDOM_MOVE_RIGHT: PAD.held = PAD_RIGHT; break;
            case BRQ_RANDOM_MOVE_UP: PAD.held = PAD_UP; break;
            case BRQ_RANDOM_MOVE_DOWN: PAD.held = PAD_DOWN; break;
            case BRQ_RANDOM_MOVE_SHOULDER: PAD.held = BRQ_PAD_STRAFE_LEFT; break;
            default: PAD.held = 128; break;
            }
        }
        i = PAD.held;
        i &= 0xc000;
        switch (i) {
        case PAD_LEFT:
            if (PAD.trigger & 0x4000)
                g_brq_turn_speed_factor = 0x4000;
            p->angles.y -= MTH_Mul(0x45000, g_brq_turn_speed_factor);
            g_brq_turn_speed_factor += 0x10a3;
            if (g_brq_turn_speed_factor > 0x10000)
                g_brq_turn_speed_factor = 0x10000;
            p->angles.y &= 0xff0000;
            break;
        case PAD_RIGHT:
            if (PAD.trigger & PAD_RIGHT)
                g_brq_turn_speed_factor = 0x4000;
            p->angles.y += MTH_Mul(0x45000, g_brq_turn_speed_factor);
            g_brq_turn_speed_factor += 0x10a3;
            if (g_brq_turn_speed_factor > 0x10000)
                g_brq_turn_speed_factor = 0x10000;
            p->angles.y &= 0xff0000;
            break;
        default: g_brq_turn_speed_factor = 0x10000; break;
        }
        p->heading = p->angles.y;
        switch (PAD.held & 0x88) {
        case BRQ_PAD_STRAFE_LEFT:
            angle = (p->angles.y - 0x400000) & 0xff0000;
            speed = MTH_Mul(strafe, g_brq_turn_speed_factor);
            result += brq_try_player_step(p, angle, speed);
            break;
        case BRQ_PAD_STRAFE_RIGHT:
            angle = (p->angles.y + 0x400000) & 0xff0000;
            speed = MTH_Mul(strafe, g_brq_turn_speed_factor);
            result += brq_try_player_step(p, angle, speed);
            break;
        }
        switch (PAD.held & 0x3000) {
        case PAD_UP:
            angle = p->angles.y;
            speed = forward;
            result += brq_try_player_step(p, angle, speed);
            break;
        case PAD_DOWN:
            angle = p->angles.y ^ 0x800000;
            speed = back;
            result += brq_try_player_step(p, angle, speed);
            break;
        }
    }

    /* One or two blocked steps: try sliding along the contact plane. */
    if (result && result <= 2) {
        i = PAD.held;
        i &= 0xc000;
        if (!i) {
            side = g_brq_contact.z;
            if (side == 0x400000)
                side = 0;
            x = angle + 0x400000;
            x = (x - side) & 0xffffff;
            negative = angle - 0x400000;
            negative = (negative - side) & 0xffffff;
            if (side) {
                if (side < 0) {
                    y = negative;
                    x = -0x10000;
                } else {
                    y = x;
                    x = 0x10000;
                }
            } else {
                /* With no slide angle, probe both sides and retry the original step. */
                position.x = p->x;
                position.y = p->y;
                position.z = p->z;
                velocity.x = p->velocity.x;
                velocity.y = p->velocity.y;
                velocity.z = p->velocity.z;
                y = 0x80000000;
                distance = 0;
                result = 0;
                for (i = 1; i < 8; i++) {
                    distance += speed;
                    if (!(result & 1)) {
                        brq_set_velocity(distance, 0, x, p);
                        hit = brq_trace_object_and_world(p, g_brq_objects + 1, 0);
                        if (!hit) {
                            p->x += p->velocity.x;
                            p->y += p->velocity.y;
                            p->z += p->velocity.z;
                            p->velocity.x = velocity.x;
                            p->velocity.y = velocity.y;
                            p->velocity.z = velocity.z;
                            hit = brq_trace_object_and_world(p, g_brq_objects + 1, 0);
                            p->x = position.x;
                            p->y = position.y;
                            p->z = position.z;
                            if (!hit) {
                                y = x;
                                x = 0x10000;
                                break;
                            }
                        } else {
                            result |= 1;
                        }
                    }
                    if (!(result & 2)) {
                        brq_set_velocity(distance, 0, negative, p);
                        hit = brq_trace_object_and_world(p, g_brq_objects + 1, 0);
                        if (!hit) {
                            p->x += p->velocity.x;
                            p->y += p->velocity.y;
                            p->z += p->velocity.z;
                            p->velocity.x = velocity.x;
                            p->velocity.y = velocity.y;
                            p->velocity.z = velocity.z;
                            hit = brq_trace_object_and_world(p, g_brq_objects + 1, 0);
                            p->x = position.x;
                            p->y = position.y;
                            p->z = position.z;
                            if (!hit) {
                                y = negative;
                                x = -0x10000;
                                break;
                            }
                        } else {
                            result |= 2;
                        }
                    }
                }
            }
            /* y now holds the slide heading, x its signed retry increment. */
            if (!(y & 0x80000000)) {
                if (side < 0)
                    side = -side;
                distance = speed - (speed / 72) * (64 - (side >> 16));
                for (i = 0; i < 2; i++) {
                    brq_set_velocity(distance, 0, y, p);
                    if (!brq_trace_object_and_world(p, g_brq_objects + 1, 0)) {
                        brq_actor_integrate_velocity((BrqActor *)p);
                        break;
                    }
                    y = (y + x) & 0xffffff;
                }
            }
        }
    } else if (result == 3) {
        p->work_z = 0;
    }

    /* Alternate footsteps after each 72 units of movement. */
    if (speed)
        p->spread.word += speed;
    else
        p->spread.word = 0;
    if (p->spread.word > 0x480000) {
        p->spread.word = 0;
        switch (g_brq_stage_key & 0xff00) {
        case 0: aaa_play_sfx(g_brq_player_step_sounds[p->work_x], 0, NULL); break;
        case 0x200: aaa_play_sfx(g_brq_player_alt_step_sounds[p->work_x], 0, NULL); break;
        default:
            if (BRQ_PLAYER->progress_flags & 0x40000)
                sound = 44;
            else if (BRQ_PLAYER->progress_flags & 0x20000)
                sound = 42;
            else if (!(BRQ_PLAYER->flags & 0x400000) &&
                     ((Uint16)(BRQ_PLAYER->floor - 0x10a) <= 1 || (Uint16)(BRQ_PLAYER->floor - 0x10c) <= 1)) {
                sound = ((BRQ_PLAYER->floor & 255) - 10) * 2;
                sound |= 0x8000;
            } else {
                sound = (g_brq_stage_key & 255) * 2;
            }
            sound += p->work_x;
            if (sound & 0x8000) {
                sound &= 0x7fff;
                aaa_play_sfx(g_brq_player_action_sounds[sound], 0, NULL);
            } else if (brq_object_room(p) != 0xffff) {
                aaa_play_sfx(g_brq_player_alt_step_sounds[sound], 0, NULL);
            } else {
                aaa_play_sfx(g_brq_player_motion_sounds[sound], 0, NULL);
            }
            break;
        }
        p->work_x ^= 1;
    }
    brq_mark_player_room();
}

/* 0605bf50 */
Uint16 brq_try_player_step(BrqObject *player, Fixed32 heading, Fixed32 speed)
{
    BrqObject *hit;

    brq_set_velocity(speed, 0, heading, player);
    hit = brq_trace_object_and_world(player, g_brq_objects + 1, 0);
    if (!hit) {
        brq_actor_integrate_velocity((BrqActor *)player);
        return 3;
    }
    if (hit != (BrqObject *)1) {
        hit->flags |= 0x2000;
    } else if (!player->work_z) {
        player->work_z = 1;
        if (BRQ_PLAYER->flags & 8)
            aaa_play_sfx(0x120, 0, 0);
        else
            aaa_play_sfx(0x12c, 0, 0);
    }
    if (g_brq_contact.distance > 0x8000) {
        brq_set_velocity(g_brq_contact.distance, 0, heading, player);
        if (!brq_trace_object_and_world(player, g_brq_objects + 1, 0))
            brq_actor_integrate_velocity((BrqActor *)player);
    }
    return 1;
}

/* 0605c018 */
void brq_mark_player_room(void)
{
    Uint16 room = brq_object_room(g_brq_objects);
    Uint16 x, z;

    if (room != 0xffff) {
        brq_room(room)->flags |= 0x4000;
    } else {
        x = (g_brq_objects->x >> 23) + 32;
        z = 31 - (g_brq_objects->z >> 23);
        g_brq_floor_grid[z * BRQ_GRID_WIDTH + x] |= 0x80000000;
    }
}

/* 0605c094 */
void brq_pick_up_contact_item(BrqObject *player)
{
    BrqObjectStats *stats;
    Uint16 amount;
    Uint16 *effect;
    Uint32 text;

    if (g_brq_contact_item) {
        stats = brq_object_stats(g_brq_contact_item);
        if ((stats->item & 0xff00) == 0xe00 && (stats->item & 255) >= 128) {
            /* These pickups grant a stat directly instead of occupying a slot. */
            effect = g_brq_item_sounds[stats->item & 255];
            amount = *effect;
            amount &= 0xfff;
            switch (*effect & 0xf000) {
            case BRQ_PICKUP_EFFECT_HP:
                aaa_play_sfx(0xaa11, 0, NULL);
                brq_gain_hp(amount);
                break;
            case BRQ_PICKUP_EFFECT_VITALITY:
                aaa_play_sfx(0xaa29, 0, NULL);
                brq_gain_vitality(amount);
                break;
            case BRQ_PICKUP_EFFECT_EXPERIENCE:
                aaa_play_sfx(0xaa2b, 0, NULL);
                brq_add_experience(amount);
                break;
            }
            brq_release_object(g_brq_contact_item);
        } else {
            if ((stats->flags & BRQ_ITEM_IDENTIFIED) || BRQ_PLAYER->condition == 5)
                stats->flags |= BRQ_ITEM_IDENTIFIED;
            text = brq_item_message_text((BrqInventorySlot *)&stats->flags);
            if (brq_try_pick_up_item(g_brq_contact_item)) {
                aaa_play_sfx(0xaa22, 0, NULL);
                brq_draw_message(g_brq_msg_pickup, 0, text);
                brq_release_object(g_brq_contact_item);
            } else if (player->work_word != (Uint32)g_brq_contact_item) {
                /* Do not repeat the full-inventory message while in contact. */
                brq_draw_message(g_brq_msg_inventory_full, 0, text);
                player->work_word = (Uint32)g_brq_contact_item;
            }
        }
        g_brq_contact_item = NULL;
    } else {
        player->work_word = 0;
    }
}

/* 0605c210 */
void brq_update_player_attack(BrqObject *player)
{
    BrqInventorySlot *slot;
    Uint16 damage;

    if (BRQ_PLAYER->flags & 2) {
        if (!(player->flags & 0x40)) {
            BRQ_PLAYER->flags &= ~2;
            if (BRQ_PLAYER->equipped == 23 && BRQ_PLAYER->hp > 1) {
                /* The attack costs up to five HP but cannot kill the player. */
                damage = 5;
                if (BRQ_PLAYER->hp <= damage)
                    damage = BRQ_PLAYER->hp - 1;
                brq_lose_hp(damage);
            }
        }
        return;
    }
    if (player->state) {
        player->state--;
        return;
    }
    if (!(g_brq_pad_trigger & BRQ_PLAYER->buttons[0]) || (BRQ_PLAYER->flags & 16))
        return;

    if (BRQ_PLAYER->equipped) {
        if (BRQ_PLAYER->equipped == 0x201) {
            slot = brq_find_item(BRQ_PLAYER->equipped, 1);
            if (slot->level && !BRQ_PLAYER->records[27].data[11] &&
                !BRQ_PLAYER->records[27].data[5]) {
                if (BRQ_PLAYER->run_count || !(BRQ_PLAYER->progress_flags & 0x80000))
                    slot->level--;
                player->update = brq_update_player_recoil;
                player->param = 0x80000;
                BRQ_PLAYER->flags |= 0x800000;
                BRQ_PLAYER->saved_floor = BRQ_PLAYER->floor;
            } else {
                if (BRQ_PLAYER->records[27].data[5])
                    brq_draw_message(g_brq_msg_floor_blocked_record_5, 0, 0);
                else if (BRQ_PLAYER->records[27].data[11])
                    brq_draw_message(g_brq_msg_floor_blocked_record_11, 0, 0);
                aaa_play_sfx(0x105, 0, NULL);
                return;
            }
        }
        player->state = 1;
    } else {
        player->state = (BRQ_PLAYER->attributes & 0x10000) ? 5 : 10;
    }
    if (player->flags & 0x40000000)
        player->state <<= 3;
    player->flags |= 0x40;
    BRQ_PLAYER->flags |= 2;
    brq_create_equipped_effect(player);
}

/* 0605c3f0 */
void brq_update_player_recoil(BrqObject *player)
{
    if (player->param > 0) {
        brq_set_velocity(player->param, 0, player->heading ^ 0x800000, player);
        if (!brq_trace_object_and_world(player, g_brq_objects + 1, 0))
            brq_actor_integrate_velocity((BrqActor *)player);
        player->param -= 0x10000;
    } else {
        player->update = brq_update_player;
    }
}

/* 0605c460 */
void brq_check_player_triggers(BrqObject *player)
{
    Fixed32 x, z, tx, tz;

    if (g_brq_exit_marker) {
        x = player->x & 0xff800000;
        tx = g_brq_exit_marker->x & 0xff800000;
        z = player->z & 0xff800000;
        tz = g_brq_exit_marker->z & 0xff800000;
        if (x == tx && z == tz) {
            if (!(BRQ_PLAYER->flags & 1)) {
                x = player->x & 0x7f0000;
                z = player->z & 0x7f0000;
                if (x > 32 * FIXED_ONE && x < 96 * FIXED_ONE &&
                    z > 32 * FIXED_ONE && z < 96 * FIXED_ONE) {
                    BRQ_PLAYER->flags |= 1;
                    brq_start_text_overlay(0);
                }
            }
            return;
        }
    } else {
        switch (BRQ_PLAYER->floor & 0xff00) {
        case 0:
            if (player->x > -1920 * FIXED_ONE && player->x < -1664 * FIXED_ONE &&
                player->z > 3200 * FIXED_ONE && player->z < 3328 * FIXED_ONE) {
                if (!(BRQ_PLAYER->flags & 1)) {
                    BRQ_PLAYER->flags |= 1;
                    brq_start_text_overlay(1);
                }
                return;
            }
            if (player->x > -288 * FIXED_ONE && player->x < -224 * FIXED_ONE &&
                player->z > 3232 * FIXED_ONE && player->z < 3296 * FIXED_ONE) {
                if (!(BRQ_PLAYER->flags & 1)) {
                    BRQ_PLAYER->flags |= 1;
                    brq_start_text_overlay(2);
                }
                return;
            }
            if (!BRQ_PLAYER->records[20].data[4] &&
                player->x > -1824 * FIXED_ONE && player->x < -1760 * FIXED_ONE &&
                player->z > -96 * FIXED_ONE && player->z < -32 * FIXED_ONE) {
                if (!(BRQ_PLAYER->flags & 1)) {
                    BRQ_PLAYER->flags |= 1;
                    brq_start_text_overlay(3);
                }
                return;
            }
            break;
        case 0x200:
            if ((BRQ_PLAYER->progress_flags & 0x80000) &&
                player->x > -3664 * FIXED_ONE && player->x < -3632 * FIXED_ONE &&
                player->z > 3632 * FIXED_ONE && player->z < 3664 * FIXED_ONE) {
                player->update = brq_prepare_drop;
                return;
            }
        }
    }
    /* Rearm the overlay only after leaving its trigger area. */
    BRQ_PLAYER->flags &= ~1;
}
