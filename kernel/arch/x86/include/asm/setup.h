#ifndef _ASM_SETUP_H
#define _ASM_SETUP_H

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <compiler/attributes.h>

extern void __noreturn setup_arch(void);

#endif

#endif
