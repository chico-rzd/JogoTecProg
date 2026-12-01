#include <stdlib.h>

#if defined(__MINGW32__) && defined(_UCRT)
__asm__(
    ".text\n"
    ".globl _setjmp\n"
    "_setjmp:\n"
    "    xorl %edx, %edx\n"
    "    jmp __intrinsic_setjmp\n"
);
#endif