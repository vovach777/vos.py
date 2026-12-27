/* Called in a loop under if (ARCH_X86), which is 0 here: tcc throws dead code away, but not its loops. */
#include <stdlib.h>
void ff_transpose_init_x86(void *v, int pixstep) { abort(); }
