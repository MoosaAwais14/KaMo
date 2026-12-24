#ifndef _ASM_IRQFLAGS_32_H
#define _ASM_IRQFLAGS_32_H

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/types.h>
#include <compiler/attributes.h>

static __always_inline void arch_local_irq_disable_32(void)
{
  __asm__ volatile("cli" ::: "memory");
}

static __always_inline void arch_local_irq_enable_32(void)
{
  __asm__ volatile("sti" ::: "memory");
}

static __always_inline u32 arch_local_irq_save_32(void)
{
  u32 flags;
  __asm__ volatile(
    "pushfl\n\t"
    "popl %0"
    : "=r"(flags)
    :
    : "memory"
  );

  arch_local_irq_disable_32();
  return flags;
}

static __always_inline void arch_local_irq_restore_32(u32 flags)
{
  if(flags & (1 << 9))
    arch_local_irq_enable_32();
  else
    arch_local_irq_disable_32();
}

typedef u32 irq_flags_t;

#endif

#endif
