#ifndef _KERNEL_SPINLOCK_H
#define _KERNEL_SPINLOCK_H

#include <compiler/attributes.h>
#include <asm-generic/spinlock_types.h>
#include <asm/spinlock.h>

typedef struct spinlock_s {
  arch_spinlock_t raw;
} spinlock_t;

#define SPINLOCK_INIT { .raw = ARCH_SPINLOCK_INIT }

static __always_inline u8 spinlock_test(spinlock_t* lock)
{
  return arch_spinlock_test(&lock->raw);
}

static __always_inline u8 spin_trylock(spinlock_t *lock) 
{
  // TODO: Add preempt disabling/enabling
  if(arch_spin_trylock(&lock->raw)) 
  {
    return 1;
  }
  return 0;
}

static __always_inline void spin_lock(spinlock_t *lock) 
{
  // TODO: Add preempt disabling
  arch_spin_lock(&lock->raw);
}

static __always_inline void spin_unlock(spinlock_t *lock) 
{
  // TODO: Add preempt enabling
  arch_spin_unlock(&lock->raw);
}

#endif
