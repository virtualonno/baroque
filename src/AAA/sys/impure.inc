/* Cygnus newlib: empty environment and initial process-wide reentrancy
 * state. The three standard streams are embedded in the state itself. */
#include "cygnus/reent.h"

static char *empty_environment[1];
char **environ = empty_environment;
static char *empty_environment[1] = { NULL };

static struct _reent impure_data = {
    0, &impure_data.__sf[0], &impure_data.__sf[1], &impure_data.__sf[2],
    NULL, { 0 }, 1L /* initial random seed */
};
struct _reent *_impure_ptr = &impure_data;
