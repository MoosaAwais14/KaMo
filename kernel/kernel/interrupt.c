#include <kernel/interrupt.h>

static interrupt_desc_t interrupt_descs[INTERRUPT_VECTOR_COUNT];

int interrupt_setup(void)
{
  for (u32 vector = 0; vector < INTERRUPT_VECTOR_COUNT; vector++) 
  {
    interrupt_desc_t* desc = &interrupt_descs[vector]; 

    desc->vector = vector;
    desc->type = INTERRUPT_NONE;
    desc->irq = 0;
  }

  return 0;
}

void interrupt_dispatch(interrupt_context_t* context)
{
  if (!context || context->vector >= INTERRUPT_VECTOR_COUNT)
    return;

  // TODO: Implement
}
