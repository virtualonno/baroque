/* Cygnus newlib 2.7-96Q3 signal/raise.c */
#include "cygnus/reent.h"

int raise(int sig)
{
    return _raise_r(_REENT, sig);
}

int _raise_r(struct _reent *reent, int sig)
{
    return _kill_r(reent, _getpid_r(reent), sig);
}
