#ifndef _KERNEL_IRQ_H
#define _KERNEL_IRQ_H

#include <kernel/types.h>
#include <kernel/spinlock.h>

#define IRQ_MAX 256

#define IRQ_VECTOR_INVALID ((u32)-1)

struct irq_desc_s;

typedef enum irq_cfg_e {
  IRQ_TRIGGER_DEFAULT = 0x00,
  IRQ_TRIGGER_EDGE    = 0x01,
  IRQ_TRIGGER_LEVEL   = 0x02,

  IRQ_POLARITY_DEFAULT = 0x00,
  IRQ_POLARITY_HIGH    = 0x04,
  IRQ_POLARITY_LOW     = 0x08,
} irq_cfg_t;

typedef struct irq_chip_s {
  const char *name;

  int  (*init)(void *arg);
  void (*shutdown)(void);

  int  (*configure)(u32 irq, irq_cfg_t cfg);

  int  (*mask)(u32 irq);
  int  (*unmask)(u32 irq);

  void (*eoi)(u32 irq);
} irq_chip_t;

typedef void (*irq_handler_t)(struct irq_desc_s* desc);
typedef void (*irq_action_t)(u32 irq, void *arg);

typedef struct irq_desc_s {
  u32 irq;
  u32 vector;

  spinlock_t lock;

  const irq_chip_t* chip;
  irq_cfg_t cfg;

  irq_handler_t handler;
  irq_action_t action;

  void *arg;

  u8 enabled;
} irq_desc_t;

extern void irq_init(void);

extern int irq_set_vector(u32 irq, u32 vector);
extern int irq_set_chip(u32 irq, const irq_chip_t* chip);
extern int irq_set_cfg(u32 irq, irq_cfg_t cfg);

extern int irq_register(u32 irq, irq_handler_t handler);
extern int irq_unregister(u32 irq);

extern int irq_register_action(u32 irq, irq_action_t action, void* arg);
extern int irq_unregister_action(u32 irq);

extern int irq_enable(u32 irq);
extern int irq_disable(u32 irq);

extern void irq_dispatch(u32 irq);

extern u32 irq_get_vector(u32 irq);

#endif
