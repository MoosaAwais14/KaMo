#ifndef _ASM_PROCESSOR_H
#define _ASM_PROCESSOR_H

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/types.h>
#include <compiler/attributes.h>

static __always_inline void arch_cpu_relax(void)
{
  __asm__ volatile("pause" ::: "memory");
}

static __always_inline void arch_cpu_idle(void)
{
  __asm__ volatile("hlt" ::: "memory");
}

#endif

#endif
