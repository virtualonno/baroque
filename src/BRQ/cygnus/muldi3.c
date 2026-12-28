/* Cygnus libgcc, SH-1 multiply modulo 2^64. The SH ABI passes and
 * returns a two-word struct in the same registers as a double word. */
#include "cygnus/reent.h"

typedef unsigned int Word;
typedef union {
    unsigned long long value;
    struct {
        Word high, low;
    } words;
} BrqDoubleWord;

#define BASE (1L << 16)
#define LOW(x) ((Word)(x) % BASE)
#define HIGH(x) ((Word)(x) / BASE)

/* Form a full product from four 16-bit partial products. */
#define MUL_WORDS(product, a, b) do { \
    Word saved, ll, lh, hl, hh; \
    Word al, ah, bl, bh; \
    al = LOW(a); \
    ah = HIGH(a); \
    bl = LOW(b); \
    bh = HIGH(b); \
    ll = __mulsi3(al, bl); \
    saved = ll; \
    lh = __mulsi3(al, bh); \
    hl = __mulsi3(ah, bl); \
    hh = __mulsi3(ah, bh); \
    lh += HIGH(ll); \
    lh += hl; \
    if (lh < hl) \
        hh += BASE; \
    (product).words.high = hh + HIGH(lh); \
    (product).words.low = LOW(lh) * BASE + LOW(saved); \
} while (0)

/* 0608ac78 */
BrqDoubleWord __muldi3(BrqDoubleWord a, BrqDoubleWord b)
{
    BrqDoubleWord result, product;

    MUL_WORDS(product, a.words.low, b.words.low);
    result = product;
    result.words.high += __mulsi3(a.words.low, b.words.high) +
                          __mulsi3(a.words.high, b.words.low);
    return result;
}
