#ifndef _ASM_GENERIC_SPINLOCK_TYPES_H
#define _ASM_GENERIC_SPINLOCK_TYPES_H

#include <kernel/types.h>
#include <kernel/atomic.h>

typedef struct arch_spinlock_s {
    atomic_t val;
} arch_spinlock_t;

#define ARCH_SPINLOCK_INIT { .val = ATOMIC_INIT(0) }

#endif
