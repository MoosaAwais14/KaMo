#ifndef _ASM_PERCPU_H
#define _ASM_PERCPU_H

#include <asm/percpu_32.h>

static inline int arch_percpu_early_init(arch_cpu_info_t* arch_info)
{
  return arch_percpu_early_init_32(arch_info);
}

#endif
