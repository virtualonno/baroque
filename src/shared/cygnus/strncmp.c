/* Cygnus newlib 2.7-96Q3 string/strncmp.c */
#include "cygnus/reent.h"

int strncmp(const char *left, const char *right, unsigned int n);

int strncmp(const char *left, const char *right, unsigned int n)
{
    if (n == 0)
        return 0;

    while (n-- != 0 && *left == *right) {
        if (n == 0 || *left == '\0' || *right == '\0')
            break;
        left++;
        right++;
    }

    return (*(unsigned char *)left) - (*(unsigned char *)right);
}
