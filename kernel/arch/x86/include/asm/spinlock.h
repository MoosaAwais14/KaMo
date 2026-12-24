#ifndef _ASM_SPINLOCK_H
#define _ASM_SPINLOCK_H

#include <compiler/attributes.h>
#include <asm-generic/spinlock_types.h>
#include <asm/processor.h>

static __always_inline u8 arch_spinlock_test(arch_spinlock_t* lock)
{
  return atomic_read(&lock->val) != 0;
}

static __always_inline u8 arch_spin_trylock(arch_spinlock_t* lock) 
{
  int expected = 0;
  return atomic_try_cmpxchg(&lock->val, &expected, 1);
}

static __always_inline void arch_spin_lock(arch_spinlock_t* lock) 
{
  while (!arch_spin_trylock(lock)) 
  {
    while (atomic_read(&lock->val) != 0) 
    {
      arch_cpu_relax();
    }
  }
}

static __always_inline void arch_spin_unlock(arch_spinlock_t* lock) 
{
  atomic_set_release(&lock->val, 0);
}

#endif
