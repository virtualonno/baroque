#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 0607e778 */
void brq_copy_item_effect(BrqObject *object)
{
    if (!object->param && (brq_object_stats(object)->flags & 0x1000)) {
        object->attack = 60;
        object->element_flags = 0x1000;
    }
}

/* 0607e7b8 */
void brq_choose_item_variant(BrqObject *object)
{
    if (!object->param) {
        object->effect_flags = brq_random_range(0, 1);
    } else {
        object->effect_flags = 1;
    }
}

/* 0607e7f0 */
void brq_check_special_item(BrqObject *object)
{
    if (!object->param && brq_object_stats(object)->item == 0xc03) {
        brq_begin_thrown_item(object);
    }
}

/* 0607e830 */
void brq_copy_item_flags(BrqObject *object)
{
    BrqObjectStats *stats;

    if (object->param == 0) {
        stats = brq_object_stats(object);
        if (stats->item_attributes & 0x0002) {
            object->element_flags |= 0x0001;
        }
        if (stats->item_attributes & 0x0004) {
            object->element_flags |= 0x0002;
        }
        if (stats->item_attributes & 0x0008) {
            object->element_flags |= 0x0004;
        }
        if (stats->item_attributes & 0x0200) {
            object->element_flags |= 0x0100;
        }
        if (stats->item_attributes & 0x0400) {
            object->element_flags |= 0x0200;
        }
        if (stats->item_attributes & 0x0800) {
            object->element_flags |= 0x0400;
        }
        if (stats->item_attributes & 0x1000) {
            object->element_flags |= 0x0800;
        }
        if (stats->item_attributes & 0x2000) {
            object->element_flags |= 0x1000;
        }
        if (stats->item_attributes & 0x4000) {
            object->element_flags |= 0x2000;
        }
        if (stats->item_attributes & 0x8000) {
            object->element_flags |= 0x4000;
        }
    }
}
