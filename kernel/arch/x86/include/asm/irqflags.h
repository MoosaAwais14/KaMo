#ifndef _ASM_IRQFLAGS_H
#define _ASM_IRQFLAGS_H

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/types.h>
#include <compiler/attributes.h>

static __always_inline void local_irq_disable(void)
{
  __asm__ volatile("cli" ::: "memory");
}

static __always_inline void local_irq_enable(void)
{
  __asm__ volatile("sti" ::: "memory");
}

static __always_inline u32 local_save_flags(void) {
  u32 flags;
  __asm__ volatile(
    "pushfl\n\t"
    "popl %0"
    : "=r"(flags)
    :
    : "memory"
  );
  return flags;
}

static __always_inline void local_restore_flags(u32 flags) {
  __asm__ volatile(
    "pushl %0\n\t"
    "popfl"
    :
    : "r"(flags)
    : "memory", "cc"
  );
}

static __always_inline u32 local_irq_save(void)
{
  u32 flags = local_save_flags();
  local_irq_disable();
  return flags;
}

#endif

#endif
