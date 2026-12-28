/* Cygnus newlib 2.7-96Q3 stdlib/malloc.c */
#include "cygnus/reent.h"

void *malloc(unsigned int nbytes)
{
    return _malloc_r(_REENT, nbytes);
}

void free(void *aptr)
{
    _free_r(_REENT, aptr);
}

void *realloc(void *ap, unsigned int nbytes)
{
    return _realloc_r(_REENT, ap, nbytes);
}
