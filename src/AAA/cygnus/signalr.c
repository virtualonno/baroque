/* Cygnus newlib 2.7-96Q3 reent/signalr.c */
#include "cygnus/reent.h"

int _kill_r(struct _reent *ptr, int pid, int sig)
{
    int ret;

    errno = 0;
    ret = _kill(pid, sig);
    if (errno != 0)
        ptr->_errno = errno;
    return ret;
}

int _getpid_r(struct _reent *ptr)
{
    int ret;
    ret = _getpid();
    return ret;
}
