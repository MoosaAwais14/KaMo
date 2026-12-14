#ifndef _KERNEL_CPU_H
#define _KERNEL_CPU_H

#include <kernel/types.h>
#include <asm/percpu.h>

#define NR_CPU  24

typedef struct cpu_info_s {
  u32 cpu_id;
  i8 online;
  
  arch_cpu_info_t arch;
} cpu_info_t;

extern int cpu_early_init(u32 cpu_id);

#endif
