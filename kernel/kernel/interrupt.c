#include <kernel/interrupt.h>
#include <kernel/irq.h>

static interrupt_desc_t interrupt_descs[INTERRUPT_VECTOR_COUNT];

int interrupt_setup(void)
{
  for(u32 vector = 0; vector < INTERRUPT_VECTOR_COUNT; vector++) 
  {
    interrupt_desc_t* desc = &interrupt_descs[vector]; 

    desc->vector = vector;
    desc->type = INTERRUPT_NONE;
    desc->lock = SPINLOCK_INIT;
    desc->irq = 0;
  }

  return 0;
}

int interrupt_set_type(u32 vector, interrupt_type_t type)
{
  if(vector >= INTERRUPT_VECTOR_COUNT)
    return -1;

  interrupt_desc_t* desc = &interrupt_descs[vector]; 

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  desc->type = type;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  return 0;
}

int interrupt_set_irq(u32 vector, u32 irq)
{
  if(vector >= INTERRUPT_VECTOR_COUNT)
    return -1;

  interrupt_desc_t* desc = &interrupt_descs[vector]; 

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  desc->type = INTERRUPT_IRQ;
  desc->irq = irq;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  return 0;
}

void interrupt_dispatch(interrupt_context_t* context)
{
  if(!context || context->vector >= INTERRUPT_VECTOR_COUNT)
    return;
  
  interrupt_desc_t* desc = &interrupt_descs[context->vector];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  interrupt_type_t type = desc->type;
  u32 irq = desc->irq;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  if(type == INTERRUPT_NONE)
    return;

  if(type == INTERRUPT_IRQ)
    irq_dispatch(irq);
}
