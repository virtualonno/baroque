/* Big-endian word order on the Saturn. */
typedef union {
    unsigned long long value;
    struct {
        unsigned int high, low;
    } words;
} DoubleWord;

unsigned long long __lshrdi3(unsigned long long value, int count)
{
    DoubleWord src, result;
    int remaining;

    if (!count)
        return value;
    src.value = value;
    remaining = 32 - count;
    if (remaining <= 0) {
        result.words.high = 0;
        result.words.low = src.words.high >> -remaining;
    } else {
        unsigned int carry = src.words.high << remaining;
        result.words.high = src.words.high >> count;
        result.words.low = (src.words.low >> count) | carry;
    }
    return result.value;
}
