#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "effect_models.inc"

/* 0606505c */
BrqEntityRecord *brq_spawn_effect(BrqObject *owner, BrqRecordFn update)
{
    BrqEntityRecord *record;
    Uint16 i;

    if (g_brq_effect_record_index >= BRQ_RECORD_COUNT) {
        g_brq_effect_record_index = 0;
    }
    record = brq_attach_record(owner, update);
    if (record != NULL) {
        record->scale.x = record->scale.y = record->scale.z = FIXED_ONE;
        return record;
    }
    /* The pool is full. Recycle a marked record, but never the caller. */
    record = &g_brq_effect_records[g_brq_effect_record_index];
    for (i = 0; i < BRQ_RECORD_COUNT; i++) {
        if ((BrqObject *)record != owner && (record->flags & 0x8000)) {
            brq_clear_record(record);
            brq_attach_record(owner, update);
            if (++g_brq_effect_record_index >= BRQ_RECORD_COUNT) {
                g_brq_effect_record_index = 0;
            }
            record->scale.x = record->scale.y = record->scale.z = FIXED_ONE;
            return record;
        }
        record++;
        if (++g_brq_effect_record_index >= BRQ_RECORD_COUNT) {
            g_brq_effect_record_index = 0;
            record = g_brq_effect_records;
        }
    }
    return NULL;
}
