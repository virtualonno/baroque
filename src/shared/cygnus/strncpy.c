/* Cygnus newlib 2.7-96Q3 string/strncpy.c */
#include "cygnus/reent.h"

char *strncpy(char *destination, const char *source, unsigned int count)
{
    char *dscan;
    const char *sscan;

    dscan = destination;
    sscan = source;
    while (count > 0) {
        --count;
        if ((*dscan++ = *sscan++) == '\0')
            break;
    }
    while (count-- > 0)
        *dscan++ = '\0';

    return destination;
}
