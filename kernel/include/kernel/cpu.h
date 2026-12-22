#ifndef _KERNEL_CPU_H
#define _KERNEL_CPU_H

#include <kernel/types.h>
#include <kernel/atomic.h>
#include <compiler/attributes.h>
#include <asm/percpu.h>

#define NR_CPU  16

typedef struct cpu_info_s {
  u32 cpu_id;
  i8 online;
  atomic_t preempt;
  atomic_t in_irq;

  arch_cpu_info_t arch;
} cpu_info_t;

extern int cpu_early_init(u32 cpu_id);

static __always_inline cpu_info_t* get_current_cpu(void)
{
  return arch_percpu_get_cpu();
}

#endif
