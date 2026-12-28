/* Cygnus newlib 2.7-96Q3 string/memcmp.c */
#include "cygnus/reent.h"

int memcmp(const Uint8 *m1, const Uint8 *m2, unsigned int n);

int memcmp(const Uint8 *m1, const Uint8 *m2, unsigned int n)
{
    const Uint8 *left = m1;
    const Uint8 *right = m2;

    while (n--) {
        if (*left != *right) {
            return *left - *right;
        }
        left++;
        right++;
    }
    return 0;
}
