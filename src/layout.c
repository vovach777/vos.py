/* What vos knows about the inside of CPython.  gcc -w -I$INC -I$INC/internal layout.c && ./a.out
   INC: python3 -c "import sysconfig; print(sysconfig.get_path(\"include\"))" */
#define Py_BUILD_CORE
#include <Python.h>
#include "internal/pycore_frame.h"
#if PY_VERSION_HEX >= 0x030e0000
#include "internal/pycore_interpframe.h"
#include "internal/pycore_stackref.h"
#endif
#include <stddef.h>
#include <stdio.h>
#define T(f) printf(" %s %zu", #f, offsetof(PyThreadState, f))
#define F(f) printf(" %s %zu", #f, offsetof(_PyInterpreterFrame, f))
int main(void)
{
    printf("%s\nstacks.py LAYOUT:", PY_VERSION);
#if PY_VERSION_HEX >= 0x030d0000
    T(current_frame);
#else
    T(cframe);
#endif
    T(py_recursion_remaining); T(py_recursion_limit); T(exc_info);
    printf("\nstacks.py probe, three in a row from 200 to 256:");
    T(datastack_chunk); T(datastack_top); T(datastack_limit);
    printf("\nstacks.py, vos_kernel.py clone, 0 8 16 40 48:");
#if PY_VERSION_HEX >= 0x030d0000
    F(f_executable);
#else
    F(f_code);
#endif
    F(previous); F(f_funcobj); F(f_locals); F(frame_obj);
    printf("\nvos_kernel.py LOCALS * 8:"); F(localsplus);
#if PY_VERSION_HEX >= 0x030e0000
    printf("\nvos_kernel.py clone, the top of the stack 64:"); F(stackpointer);
    printf("\nmarks of references: NULL %zx, borrowed %x, a number %x\n", (size_t)PyStackRef_NULL.bits, Py_TAG_REFCNT, Py_INT_TAG);
#else
    printf("\nvos_kernel.py clone, how many on the stack 64:"); F(stacktop); puts("");
#endif
    return 0;
}
