#ifndef _ASM_PERCPU_H
#define _ASM_PERCPU_H

#include <compiler/attributes.h>
#include <asm/percpu_32.h>

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

static inline int arch_percpu_early_init(arch_cpu_info_t* arch_info)
{
  return arch_percpu_early_init_32(arch_info);
}

static __always_inline struct cpu_info_s* arch_percpu_get_cpu(void)
{
  return arch_percpu_get_cpu_32();
}

#endif

#endif
