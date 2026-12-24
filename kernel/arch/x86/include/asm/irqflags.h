#ifndef _ASM_IRQFLAGS_H
#define _ASM_IRQFLAGS_H

#include <asm/irqflags_32.h>

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

static __always_inline void local_irq_disable(void)
{
  arch_local_irq_disable_32();
}

static __always_inline void local_irq_enable(void)
{
  arch_local_irq_enable_32();
}

static __always_inline void local_irq_restore(irq_flags_t flags)
{
  arch_local_irq_restore_32(flags);
}

static __always_inline irq_flags_t local_irq_save(void)
{
  return arch_local_irq_save_32();
}

#endif

#endif
