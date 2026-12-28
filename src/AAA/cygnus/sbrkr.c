/* Cygnus newlib 2.7-96Q3 reent/sbrkr.c */
#include "cygnus/reent.h"

int errno;

void *_sbrk_r(struct _reent *ptr, unsigned int incr)
{
    char *ret;
    errno = 0;
    ret = (char *)(_sbrk((int)incr));
    if (errno != 0)
        ptr->_errno = errno;
    return ret;
}
