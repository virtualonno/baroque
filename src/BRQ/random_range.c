#include "baroque/brq_object.h"

/* 0605d670 */
Uint32 brq_random_range(Uint32 first, Uint32 last)
{
    Uint32 value, span, mask;

    if (first == last)
        return first;
    if (first > last) {
        span = first;
        first = last;
        last = span;
    }
    value = brq_rng_next();
    span = last - first;
    if (span <= 0xffff) {
        value >>= 16;
        value &= 0xffff;
        value *= span + 1;
        value >>= 16;
        value &= 0xffff;
        return value + first;
    }
    if (span <= 0xfffff) {
        value >>= 12;
        mask = 0xfffff;
    } else if (span <= 0xffffff) {
        value >>= 8;
        mask = 0xffffff;
    } else if (span <= 0xfffffff) {
        value >>= 4;
        mask = 0xfffffff;
    } else {
        mask = 0xffffffff;
    }
    while (value > span)
        value = (value - span) & mask;
    return value + first;
}
