#ifndef _KERNEL_SPINLOCK_H
#define _KERNEL_SPINLOCK_H

#include <kernel/cpu.h>
#include <compiler/attributes.h>
#include <asm-generic/spinlock_types.h>
#include <asm/spinlock.h>
#include <asm/irqflags.h>

typedef struct spinlock_s {
  arch_spinlock_t raw;
} spinlock_t;

#define SPINLOCK_INIT (spinlock_t){ .raw = ARCH_SPINLOCK_INIT }

static __always_inline u8 spinlock_test(spinlock_t* lock)
{
  return arch_spinlock_test(&lock->raw);
}

static __always_inline u8 spin_trylock(spinlock_t *lock) 
{
  local_preempt_disable();
  if(arch_spin_trylock(&lock->raw)) 
  {
    return 1;
  }
  local_preempt_enable();
  return 0;
}

static __always_inline void spin_lock(spinlock_t *lock) 
{
  local_preempt_disable();
  arch_spin_lock(&lock->raw);
}

static __always_inline void spin_unlock(spinlock_t *lock) 
{
  arch_spin_unlock(&lock->raw);
  local_preempt_enable();
}

static __always_inline u8 spin_trylock_irqsave(spinlock_t* lock, irq_flags_t* flags)
{
  *flags = local_irq_save();
  local_preempt_disable();
  if (arch_spin_trylock(&lock->raw))
    return 1;
  local_preempt_enable();
  local_irq_restore(*flags);
  return 0;
}

static __always_inline irq_flags_t spin_lock_irqsave(spinlock_t* lock)
{
  irq_flags_t flags = local_irq_save();
  local_preempt_disable();
  local_irq_disable();
  arch_spin_lock(&lock->raw);
  return flags;
}

static __always_inline void spin_unlock_irqrestore(spinlock_t* lock, irq_flags_t flags)
{
  arch_spin_unlock(&lock->raw);
  local_preempt_enable();
  local_irq_restore(flags);
}

#endif
