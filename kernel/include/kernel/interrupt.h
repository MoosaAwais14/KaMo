#ifndef _KERNEL_INTERRUPT_H
#define _KERNEL_INTERRUPT_H

#include <kernel/types.h>
#include <kernel/spinlock.h>

#define INTERRUPT_VECTOR_COUNT 256

typedef enum interrupt_type {
  INTERRUPT_NONE = 0,
  INTERRUPT_IRQ,
  INTERRUPT_EXCEPTION,
  INTERRUPT_NMI,
  INTERRUPT_SOFTWARE,
} interrupt_type_t;

typedef struct interrupt_context_s {
  u32 vector;
  void* arch;
} interrupt_context_t;

typedef struct interrupt_desc_s {
  u32 vector;
  interrupt_type_t type;
  u32 irq;
  spinlock_t lock;
} interrupt_desc_t;

extern int interrupt_setup(void);
extern int interrupt_set_type(u32 vector, interrupt_type_t type);
extern int interrupt_set_irq(u32 vector, u32 irq);
extern void interrupt_dispatch(interrupt_context_t* context);

#endif
