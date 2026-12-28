#include "baroque/sys.h"
#include "baroque/brq_object.h"

typedef struct BrqModelFrame {
    Uint16 duration;
    const struct BrqMesh *model;
} BrqModelFrame;

/* 0605e8b8 */
void brq_release_linked_object(BrqObject *object)
{
    if (object->flags & 64) {
        object->flags &= ~64;
        brq_release_object(object->target);
    }
}

/* 0605e8e4 */
void brq_detach_object(BrqObject *object, BrqObjectFn action)
{
    object->flags &= ~64;
    action(object->target);
}

/* 0605e900 */
void brq_start_model_animation(BrqObject *object)
{
    object->state = 1;
    object->sub_state = 0;
}

/* 0605e918 */
Uint16 brq_animate_model(BrqObject *object, BrqModelFrame *frames)
{
    BrqModelFrame *frame;
    Uint32 duration;
    Uint16 result = 0;

    if (!--object->state) {
        frame = &frames[object->sub_state];
        duration = frame->duration;
        if (duration == 0xffff) {
            object->state = 1;
            result = 0xffff;
            frame--;
        } else {
            if ((Uint16)(duration & 0xff00) == 0xff00) {
                object->sub_state = frame->duration & 255;
                frame = &frames[object->sub_state];
            }
            object->state = frame->duration;
            object->sub_state++;
        }
    } else {
        frame = &frames[object->sub_state - 1];
    }
    brq_draw_visible_actor(object, 0, frame->model, &object->angles,
                           (Vec3Fx *)&object->x, NULL, object->effect_flags & 255,
                           object->effect_flags >> 8, 0, 0);
    return result;
}
