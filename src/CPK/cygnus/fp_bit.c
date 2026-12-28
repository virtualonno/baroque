/* Keep the single-precision local helpers distinct in the link map. */
#define _fpadd_parts _fpadd_parts_f
#define _fpmul_parts _fpmul_parts_f
#define _fpdiv_parts _fpdiv_parts_f
#define _fpcmp_parts _fpcmp_parts_f
#define FLOAT
#include "../../shared/cygnus/fp_bit.c"
