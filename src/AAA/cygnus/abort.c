/* Cygnus newlib 2.7-96Q3 stdlib/abort.c */
#include "cygnus/reent.h"

int abort(void)
{
    while (1) {
        raise(SIGABRT);
        _exit(1);
    }
}
