#include "baroque/brq_internal.h"
#include "baroque/brq_player.h"
#include "baroque/bright.h"

enum {
    DIALOG_FAILED = 1,
    DIALOG_CLEAR = 2,
    DIALOG_ACTIVE = 4,
    DIALOG_HANDLED = 8,
    DIALOG_REPEAT = 16,
    DIALOG_RECHECK = 32,
    DIALOG_CHECK_RECORD = 64,
    DIALOG_MARK_RECORD = 128
};

enum {
    BRQ_SCRIPT_COMPARE_NONE = 0,
    BRQ_SCRIPT_COMPARE_EQUAL = 0x04000000,
    BRQ_SCRIPT_COMPARE_NOT_EQUAL = 0x05000000,
    BRQ_SCRIPT_COMPARE_GREATER = 0x06000000,
    BRQ_SCRIPT_COMPARE_LESS = 0x07000000,
    BRQ_SCRIPT_COMPARE_HAS_BITS = 0x02000000,
    BRQ_SCRIPT_COMPARE_LACKS_BITS = 0x03000000,
    BRQ_SCRIPT_COMPARE_DISTANCE_CLOSE = 0x01000000,
    BRQ_SCRIPT_COMPARE_DISTANCE_FAR = 0x07000000,
    BRQ_SCRIPT_TEXT_NONE = 0,
    BRQ_SCRIPT_TEXT_WORD = 0x0200,
    BRQ_SCRIPT_TEXT_OPERAND = 0x0300,
    BRQ_SCRIPT_TEXT_OPERAND_ALT = 0x0400,
    BRQ_SCRIPT_TEXT_OPERAND_FINAL = 0x0500,
    BRQ_SCRIPT_DIALOG_STATE = 0,
    BRQ_SCRIPT_DIALOG_DISTANCE = 1,
    BRQ_SCRIPT_DIALOG_HEADING = 2,
    BRQ_SCRIPT_DIALOG_FLAGS = 3,
    BRQ_SCRIPT_DIALOG_RECORD_CLEAR = 11,
    BRQ_SCRIPT_DIALOG_RECORD_STATE = 4,
    BRQ_SCRIPT_DIALOG_RECORD_VALUE = 5,
    BRQ_SCRIPT_DIALOG_COUNTER = 6,
    BRQ_SCRIPT_DIALOG_BYTE = 7,
    BRQ_SCRIPT_DIALOG_HALFWORD = 8,
    BRQ_SCRIPT_DIALOG_WORD = 9,
    BRQ_SCRIPT_DIALOG_CALLBACK = 10,
    BRQ_SCRIPT_OPCODE_STATE_BEGIN = 0,
    BRQ_SCRIPT_OPCODE_FRAME_DIRECTIONAL = 1,
    BRQ_SCRIPT_OPCODE_FRAME_DIRECTIONAL_ADVANCE = 2,
    BRQ_SCRIPT_OPCODE_FRAME_SEQUENCE = 3,
    BRQ_SCRIPT_OPCODE_FRAME_SEQUENCE_ADVANCE = 4,
    BRQ_SCRIPT_OPCODE_FACE_TARGET = 5,
    BRQ_SCRIPT_OPCODE_PURSUIT_TARGET = 6,
    BRQ_SCRIPT_OPCODE_PURSUIT_GOAL = 7,
    BRQ_SCRIPT_OPCODE_WANDER = 8,
    BRQ_SCRIPT_OPCODE_CHECK_SHOT = 9,
    BRQ_SCRIPT_OPCODE_FACE_OBJECT = 10,
    BRQ_SCRIPT_OPCODE_SET_EFFECT = 11,
    BRQ_SCRIPT_OPCODE_CLEAR_COLLISION = 12,
    BRQ_SCRIPT_OPCODE_SET_COLLISION = 13,
    BRQ_SCRIPT_OPCODE_CALLBACK = 14,
    BRQ_SCRIPT_OPCODE_DIALOG = 15,
    BRQ_SCRIPT_OPCODE_REPEAT = 16,
    BRQ_SCRIPT_OPCODE_STOP_REPEAT = 17,
    BRQ_SCRIPT_OPCODE_FRAME_CONTINUE = 18,
    BRQ_SCRIPT_OPCODE_DIALOG_BEGIN = 19,
    BRQ_SCRIPT_OPCODE_SCALE = 20,
    BRQ_SCRIPT_OPCODE_SCALE_SEQUENCE = 21
};

/* The comparison specifies when the script condition fails. */
#define COMPARISON (op & 0x7f000000)
#define VALUE_TESTS(val, ref)       \
    case BRQ_SCRIPT_COMPARE_EQUAL:  \
        if ((ref) != (val))         \
            flags |= DIALOG_FAILED; \
        break;                      \
    case BRQ_SCRIPT_COMPARE_NOT_EQUAL: \
        if ((ref) == (val))         \
            flags |= DIALOG_FAILED; \
        break;                      \
    case BRQ_SCRIPT_COMPARE_GREATER: \
        if ((ref) > (val))          \
            flags |= DIALOG_FAILED; \
        break;                      \
    case BRQ_SCRIPT_COMPARE_LESS:   \
        if ((ref) < (val))          \
            flags |= DIALOG_FAILED; \
        break
#define CHECK_VALUE(val, ref)  \
    switch (COMPARISON) {      \
        VALUE_TESTS(val, ref); \
    }
#define CHECK_MEMORY(val, ref)      \
    switch (COMPARISON) {           \
        VALUE_TESTS(val, ref);      \
    case BRQ_SCRIPT_COMPARE_HAS_BITS: \
        if (!((ref) & (val)))       \
            flags |= DIALOG_FAILED; \
        break;                      \
    case BRQ_SCRIPT_COMPARE_LACKS_BITS: \
        if ((ref) & (val))          \
            flags |= DIALOG_FAILED; \
        break;                      \
    }

/* 06060048 */
void brq_run_actor_script(BrqObject *object, Uint32 **states)
{
    Uint32 *code, *dialog;
    Uint8 *text;
    Uint8 *address;
    Uint16 *counter = &g_brq_run_count;
    Uint32 width;
    Uint32 sequence = 0;
    Uint32 op;
    Sint32 arg, value;
    Uint16 flags, arc, first, last, result;
    BrqObjectStats *stats;
    BrqObjectFn callback;
    BrqPlayerWork *player = BRQ_PLAYER;

    stats = brq_object_stats(object);
    code = states[stats->state];
    flags = 0;
    /* Small entries redirect to a different state in the same table. */
    if (!((Uint32)code & 0xffffff00)) {
        stats->state = (Uint16)((Uint32)code);
        code = states[(Uint16)((Uint32)code)];
    }

    while ((op = *code) != 255) {
        if (op == 254) {
            if (object->flags & 1)
                brq_advance_object_state(object);
            return;
        }
        code++;
        switch (op & 255) {
        /* Run the state or dialogue entry actions only once. */
        case BRQ_SCRIPT_OPCODE_STATE_BEGIN:
        case BRQ_SCRIPT_OPCODE_DIALOG_BEGIN:
            callback = 0;
            if (op & 0x20000000)
                callback = (BrqObjectFn)*code++;
            result = 0;
            switch (op & 255) {
            case BRQ_SCRIPT_OPCODE_STATE_BEGIN:
                if (!(object->flags & 1)) {
                    object->flags |= 1;
                    result = 1;
                }
                break;
            case BRQ_SCRIPT_OPCODE_DIALOG_BEGIN:
                if (!(object->flags & 0x8000)) {
                    object->flags |= 0x8000;
                    result = 1;
                }
                break;
            }
            if (!result)
                break;
            if (op & 0x100)
                brq_reset_object_params(object);
            if (op & 0x200)
                brq_invalidate_heading(object);
            if (op & 0x400)
                brq_reset_object_counter(object);
            if (op & 0x800)
                brq_init_object_counters(object);
            if (callback)
                callback(object);
            break;
        case BRQ_SCRIPT_OPCODE_FRAME_DIRECTIONAL:
            address = (Uint8 *)*code++;
            brq_tick_directional_frame(object, (BrqAnimFrame **)address, 8);
            break;
        case BRQ_SCRIPT_OPCODE_FRAME_DIRECTIONAL_ADVANCE:
            result = brq_tick_directional_frame(object, (BrqAnimFrame **)*code++, 8);
            callback = 0;
            if (op & 0x800)
                callback = (BrqObjectFn)*code++;
            if (result == 0xffff) {
                if (callback)
                    callback(object);
                if (op & 0x2000)
                    brq_advance_object_state(object);
            }
            break;
        case BRQ_SCRIPT_OPCODE_FRAME_SEQUENCE:
            brq_tick_frame_sequence(object, *code++);
            break;
        case BRQ_SCRIPT_OPCODE_FRAME_SEQUENCE_ADVANCE:
            result = brq_tick_frame_sequence(object, *code++);
            callback = 0;
            if (op & 0x800)
                callback = (BrqObjectFn)*code++;
            if (result == 0xffff) {
                if (callback)
                    callback(object);
                if (op & 0x2000)
                    brq_advance_object_state(object);
            }
            break;
        case BRQ_SCRIPT_OPCODE_FACE_TARGET:
            if (object->flags & 0x2700)
                object->flags |= 0x4000;
            result = 0;
            if (op & 0xff0100) {
                width = op >> 16;
                width &= 255;
                if ((Uint8)(brq_relative_heading(object, g_brq_objects) + width) > width * 2)
                    result = 1;
            }
            if ((op & 0x200) && !brq_target_distance(object, g_brq_objects, op & 0xffff0000))
                result = 1;
            if ((op & 0x400) && brq_shared_room(object, g_brq_objects) == 0xffff)
                result = 1;
            callback = 0;
            if (op & 0x800)
                callback = (BrqObjectFn)*code++;
            if ((object->flags & 0x4000) || !result) {
                object->flags |= 0x4000;
                if (callback)
                    callback(object);
                if (op & 0x2000)
                    brq_advance_object_state(object);
            }
            break;
        case BRQ_SCRIPT_OPCODE_PURSUIT_TARGET:
            brq_pursue_target(object, g_brq_objects, code[0], code[1]);
            code += 2;
            break;
        case BRQ_SCRIPT_OPCODE_PURSUIT_GOAL:
            brq_pursue_goal(object, g_brq_objects, code[0], code[1]);
            code += 2;
            break;
        case BRQ_SCRIPT_OPCODE_WANDER:
            brq_wander(object, code[0], code[1]);
            code += 2;
            break;
        case BRQ_SCRIPT_OPCODE_CHECK_SHOT:
            if (op & 0x4000)
                value = brq_check_object_pair(object, g_brq_objects, code[0], code[1]);
            else
                value = brq_clear_shot(object, g_brq_objects, code[0], code[1], object->shape->radius);
            code += 2;
            if (op & 0x800)
                callback = (BrqObjectFn)*code++;
            else
                callback = 0;
            if (value) {
                if (callback)
                    callback(object);
                if (op & 0x2000)
                    brq_advance_object_state(object);
            }
            break;
        case BRQ_SCRIPT_OPCODE_FACE_OBJECT:
            object->heading = (Uint32)brq_heading_to_object(object, g_brq_objects) << 16;
            break;
        case BRQ_SCRIPT_OPCODE_SET_EFFECT:
            brq_set_object_effect(object, *code, *code >> 16);
            code++;
            break;
        case BRQ_SCRIPT_OPCODE_CLEAR_COLLISION:
            object->flags &= ~2;
            break;
        case BRQ_SCRIPT_OPCODE_SET_COLLISION:
            object->flags |= 2;
            break;
        case BRQ_SCRIPT_OPCODE_CALLBACK:
            callback = (BrqObjectFn)*code++;
            callback(object);
            break;

        case BRQ_SCRIPT_OPCODE_DIALOG:
            /* Test the dialogue conditions, then execute the commands after
             * the -1 separator. Keep the active box until its exit test fires. */
            dialog = (Uint32 *)*code++;
            if ((flags & (DIALOG_HANDLED | DIALOG_REPEAT)) == DIALOG_HANDLED)
                break;
            text = (Uint8 *)(*dialog + BRQ_LWRAM_DIALOG_BASE);
            flags &= (DIALOG_HANDLED | DIALOG_REPEAT);
            if ((Uint32)text == g_brq_text_command_address)
                flags |= DIALOG_ACTIVE;
            dialog++;
            first = 1;
            last = 200;
            for (;;) {
                if (flags & DIALOG_FAILED) {
                    if (!(flags & DIALOG_ACTIVE))
                        break;
                }
                if (flags & DIALOG_CLEAR)
                    goto clear_dialog;
                op = *dialog++;
                if (op == 0xffffffff) {
                    if ((flags & (DIALOG_FAILED | DIALOG_RECHECK)) == DIALOG_RECHECK)
                        flags &= ~DIALOG_ACTIVE;
                    for (;;) {
                        op = *dialog++;
                        if ((op & 0xffff0000) == 0xffff0000) {
                            if (!(flags & DIALOG_ACTIVE)) {
                                g_brq_text_command = op;
                                g_brq_text_record_index = brq_object_type(object) - 27;
                                if (g_brq_text_command & 4) {
                                    g_brq_text_callback = (void (*)(BrqObject *))*dialog++;
                                    g_brq_text_callback_object = object;
                                }
                                switch (g_brq_text_command & 0xff00) {
                                case BRQ_SCRIPT_TEXT_NONE:
                                    break;
                                case BRQ_SCRIPT_TEXT_OPERAND:
                                case BRQ_SCRIPT_TEXT_OPERAND_ALT:
                                case BRQ_SCRIPT_TEXT_OPERAND_FINAL:
                                    g_brq_text_operand = (Uint8 *)*dialog;
                                    break;
                                default:
                                    g_brq_text_operand = (Uint8 *)*dialog++;
                                    /* fall through */
                                case BRQ_SCRIPT_TEXT_WORD:
                                    g_brq_text_value = *dialog;
                                    break;
                                }
                                object->flags &= ~0x8000;
                                if (flags & DIALOG_MARK_RECORD) {
                                    result = brq_object_type(object) - 27;
                                    player->records[result].value |= 0x8000;
                                }
                            } else {
                                if (op & 4)
                                    dialog++;
                                switch (op & 0xff00) {
                                case BRQ_SCRIPT_TEXT_NONE:
                                    break;
                                case BRQ_SCRIPT_TEXT_WORD:
                                case BRQ_SCRIPT_TEXT_OPERAND:
                                case BRQ_SCRIPT_TEXT_OPERAND_ALT:
                                case BRQ_SCRIPT_TEXT_OPERAND_FINAL:
                                    dialog++;
                                    break;
                                default:
                                    dialog += 2;
                                }
                            }
                            flags |= DIALOG_HANDLED;
                            break;
                        }
                        switch ((Uint16)op) {
                        case BRQ_SCRIPT_OPCODE_CLEAR_COLLISION:
                            if (!(flags & DIALOG_ACTIVE))
                                first = op >> 16;
                            break;
                        case BRQ_SCRIPT_OPCODE_SET_COLLISION:
                            if (!(flags & DIALOG_ACTIVE))
                                last = op >> 16;
                            break;
                        case BRQ_SCRIPT_OPCODE_CALLBACK:
                            if (!(flags & DIALOG_ACTIVE)) {
                                g_brq_text_command_address = (Uint32)text;
                                text_begin_box(text, *dialog >> 16, *dialog, op >> 16, 0, first,
                                               last);
                            }
                            dialog++;
                            break;
                        case BRQ_SCRIPT_OPCODE_DIALOG:
                            if (!(flags & DIALOG_ACTIVE))
                                brq_reset_object_params(object);
                            sequence = *dialog++;
                            break;
                        case BRQ_SCRIPT_OPCODE_FACE_OBJECT:
                            ((Uint16 (*)(BrqObject *, Uint16))*dialog++)(object, flags);
                            break;
                        }
                    }
                    break;
                }

                /* Conditions use bits 16..23 for the test and 24..30 for
                 * its comparison. An active box has wider exit thresholds. */
                switch ((op & 0xff0000) >> 16) {
                case BRQ_SCRIPT_DIALOG_STATE:
                    flags |= DIALOG_RECHECK;
                    break;
                case BRQ_SCRIPT_DIALOG_DISTANCE:
                    arg = op << 16;
                    value = brq_ground_distance(object, g_brq_objects);
                    if (flags & DIALOG_ACTIVE) {
                        if (op & 0x80000000)
                            break;
                        switch (COMPARISON) {
                        case BRQ_SCRIPT_COMPARE_NONE:
                        case BRQ_SCRIPT_COMPARE_DISTANCE_FAR:
                            if (value > arg + 0x400000)
                                flags |= DIALOG_CLEAR;
                            break;
                        case BRQ_SCRIPT_COMPARE_DISTANCE_CLOSE:
                        case BRQ_SCRIPT_COMPARE_GREATER:
                            if (value < arg - 0x400000)
                                flags |= DIALOG_CLEAR;
                            break;
                        }
                    } else {
                        switch (COMPARISON) {
                        case BRQ_SCRIPT_COMPARE_NONE:
                        case BRQ_SCRIPT_COMPARE_DISTANCE_FAR:
                            if (arg < value)
                                flags |= DIALOG_FAILED;
                            break;
                        case BRQ_SCRIPT_COMPARE_DISTANCE_CLOSE:
                        case BRQ_SCRIPT_COMPARE_GREATER:
                            if (arg > value)
                                flags |= DIALOG_FAILED;
                            break;
                        }
                        flags |= brq_check_actor_record(object, flags);
                    }
                    break;
                case BRQ_SCRIPT_DIALOG_HEADING:
                    arc = op;
                    if (flags & DIALOG_ACTIVE) {
                        if (op & 0x80000000)
                            break;
                        switch (COMPARISON) {
                        case BRQ_SCRIPT_COMPARE_NONE:
                            arg = op & 0xff00;
                            arg += 0x2000;
                            if (arg > 0xff00)
                                arg = 0xff00;
                            arc = op & 255;
                            result = brq_heading_in_arc(g_brq_objects, object, arc | arg);
                            if (result == 0xffff)
                                flags |= DIALOG_CLEAR;
                            break;
                        case BRQ_SCRIPT_COMPARE_DISTANCE_CLOSE:
                            arg = op & 0xff00;
                            arg -= 0x2000;
                            if (arg < 0x100)
                                arg = 0;
                            arc = op & 255;
                            result = brq_heading_in_arc(g_brq_objects, object, arc | arg);
                            if (result != 0xffff)
                                flags |= DIALOG_CLEAR;
                            break;
                        }
                    } else {
                        result = brq_heading_in_arc(g_brq_objects, object, arc);
                        switch (COMPARISON) {
                        case BRQ_SCRIPT_COMPARE_NONE:
                            if (result == 0xffff)
                                flags |= DIALOG_FAILED;
                            break;
                        case BRQ_SCRIPT_COMPARE_DISTANCE_CLOSE:
                            if (result != 0xffff)
                                flags |= DIALOG_FAILED;
                            break;
                        }
                        flags |= brq_check_actor_record(object, flags);
                    }
                    break;
                case BRQ_SCRIPT_DIALOG_FLAGS:
                    arg = *dialog++;
                    if ((flags & (DIALOG_ACTIVE | DIALOG_RECHECK)) == DIALOG_ACTIVE)
                        break;
                    switch (COMPARISON) {
                    case BRQ_SCRIPT_COMPARE_HAS_BITS:
                        if (!(object->flags & arg))
                            flags |= DIALOG_FAILED;
                        break;
                    case BRQ_SCRIPT_COMPARE_LACKS_BITS:
                        if (object->flags & arg)
                            flags |= DIALOG_FAILED;
                        break;
                    }
                    break;
                case BRQ_SCRIPT_DIALOG_RECORD_CLEAR:
                    result = brq_object_type(object) - 27;
                    player->records[result].state &= 0x7fff;
                    break;
                case BRQ_SCRIPT_DIALOG_RECORD_STATE:
                    if (flags & DIALOG_ACTIVE)
                        break;
                    flags |= DIALOG_CHECK_RECORD;
                    result = brq_object_type(object) - 27;
                    value = player->records[result].state & 0x7fff;
                    result = (Uint16)op;
                    CHECK_VALUE((Uint32)value, result);
                    break;
                case BRQ_SCRIPT_DIALOG_RECORD_VALUE:
                    if ((flags & (DIALOG_ACTIVE | DIALOG_RECHECK)) == DIALOG_ACTIVE)
                        break;
                    flags |= DIALOG_MARK_RECORD;
                    result = brq_object_type(object) - 27;
                    value = player->records[result].value;
                    result = (Uint16)op;
                    CHECK_VALUE((Uint32)value, result);
                    break;
                case BRQ_SCRIPT_DIALOG_COUNTER:
                    if (flags & DIALOG_ACTIVE)
                        break;
                    result = (Uint16)op;
                    CHECK_VALUE((Uint32)*counter, result);
                    break;
                case BRQ_SCRIPT_DIALOG_BYTE:
                    if ((flags & (DIALOG_ACTIVE | DIALOG_RECHECK)) != DIALOG_ACTIVE) {
                        address = (Uint8 *)*dialog;
                        value = *address;
                        result = (Uint8)op;
                        CHECK_MEMORY((Uint32)value, result);
                    }
                    dialog++;
                    break;
                case BRQ_SCRIPT_DIALOG_HALFWORD:
                    if ((flags & (DIALOG_ACTIVE | DIALOG_RECHECK)) != DIALOG_ACTIVE) {
                        address = (Uint8 *)*dialog;
                        value = *(SaturnUint16Alias *)address;
                        result = (Uint16)op;
                        CHECK_MEMORY((Uint32)value, result);
                    }
                    dialog++;
                    break;
                case BRQ_SCRIPT_DIALOG_WORD:
                    if ((flags & (DIALOG_ACTIVE | DIALOG_RECHECK)) != DIALOG_ACTIVE) {
                        arg = *dialog++;
                        address = (Uint8 *)*dialog++;
                        value = *(SaturnSint32Alias *)address;
                        CHECK_MEMORY(value, arg);
                    } else
                        dialog += 2;
                    break;
                case BRQ_SCRIPT_DIALOG_CALLBACK:
                    if ((flags & (DIALOG_ACTIVE | DIALOG_RECHECK)) != DIALOG_ACTIVE)
                        flags |= ((Uint16 (*)(BrqObject *))*dialog)(object);
                    dialog++;
                    break;
                }
            }
            break;

        case BRQ_SCRIPT_OPCODE_REPEAT:
            flags |= DIALOG_REPEAT;
            break;
        case BRQ_SCRIPT_OPCODE_STOP_REPEAT:
            flags &= ~DIALOG_REPEAT;
            break;
        case BRQ_SCRIPT_OPCODE_FRAME_CONTINUE:
            if (sequence) {
                brq_tick_frame_sequence(object, sequence);
                return;
            }
            break;
        case BRQ_SCRIPT_OPCODE_SCALE:
            brq_tick_scale_sequence(object, NULL);
            break;
        clear_dialog:
            text_clear_and_flush(0, 0, 63, 63);
            g_brq_text_command_address = 0;
            flags &= DIALOG_REPEAT;
            sequence = 0;
            object->flags &= ~0x8000;
            break;
        case BRQ_SCRIPT_OPCODE_SCALE_SEQUENCE:
            brq_tick_scale_sequence(object, (BrqScaleWord *)*code++);
            break;
        }
    }
}
