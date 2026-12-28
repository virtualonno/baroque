#include "saturn/cpk.h"

/* Memory-backed movies need neither sector loads nor transfer setup. */
void cpk_mem_ignore_load_num(CpkHn hn, Sint32 load_sct)
{
}
