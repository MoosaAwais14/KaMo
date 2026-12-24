#include <kernel/irq.h>

static irq_desc_t irq_descs[IRQ_MAX];

void irq_init(void)
{
  for (u32 irq = 0; irq < IRQ_MAX; irq++) 
  {
    irq_desc_t* desc = &irq_descs[irq];

    desc->irq = irq;
    desc->vector = IRQ_VECTOR_INVALID;
    desc->chip = NULL;
    desc->lock = SPINLOCK_INIT;
    desc->cfg = IRQ_TRIGGER_DEFAULT | IRQ_POLARITY_DEFAULT;
    desc->enabled = 0;
  }
}

int irq_set_vector(u32 irq, u32 vector)
{
  if(irq >= IRQ_MAX)
    return -1;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  desc->vector = vector;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  return 0;
}


int irq_set_chip(u32 irq, const irq_chip_t *chip)
{
  if(irq >= IRQ_MAX)
    return -1;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  desc->chip = chip;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  return 0;
}

int irq_set_cfg(u32 irq, irq_cfg_t cfg)
{
  if(irq >= IRQ_MAX)
    return -1;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);

  desc->cfg = cfg;

  if (desc->chip && desc->chip->configure)
  {
    int ret = desc->chip->configure(irq, cfg);
    spin_unlock_irqrestore(&desc->lock, irq_flags);
    return ret;
  }

  spin_unlock_irqrestore(&desc->lock, irq_flags);
  return 0;
}

int irq_register(u32 irq, irq_handler_t handler)
{
  if(irq >= IRQ_MAX)
    return -1;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  desc->handler = handler;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  return 0;
}

int irq_unregister(u32 irq)
{
  if(irq >= IRQ_MAX)
    return -1;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  desc->handler = NULL;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  return 0;
}

int irq_register_action(u32 irq, irq_action_t action, void* arg)
{
  if(irq >= IRQ_MAX)
    return -1;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  desc->action = action;
  desc->arg = arg;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  return 0;
}

int irq_unregister_action(u32 irq)
{
  if(irq >= IRQ_MAX)
    return -1;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  desc->action = NULL;
  desc->arg = NULL;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  return 0;
}

int irq_enable(u32 irq)
{
  if(irq >= IRQ_MAX)
    return -1;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);

  if (!desc->chip)
  {
    spin_unlock_irqrestore(&desc->lock, irq_flags);
    return 1;
  }

  int ret = desc->chip->unmask ? desc->chip->unmask(irq) : 0;
  if (ret != 0)
  {
    spin_unlock_irqrestore(&desc->lock, irq_flags);
    return ret;
  }

  desc->enabled = 1;

  spin_unlock_irqrestore(&desc->lock, irq_flags);
  return 0;
}

int irq_disable(u32 irq)
{
  if(irq >= IRQ_MAX)
    return -1;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);

  if (!desc->chip)
  {
    spin_unlock_irqrestore(&desc->lock, irq_flags);

    return 1;
  }

  int ret = desc->chip->mask ? desc->chip->mask(irq) : 0;
  if (ret != 0)
  {
    spin_unlock_irqrestore(&desc->lock, irq_flags);
    return ret;
  }

  desc->enabled = 0;

  spin_unlock_irqrestore(&desc->lock, irq_flags);
  return 0;
}

void irq_dispatch(u32 irq)
{
  if(irq >= IRQ_MAX)
    return;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  irq_handler_t handler = desc->handler;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  if (handler) {
    handler(desc);
  }
}

u32 irq_get_vector(u32 irq)
{
  if(irq >= IRQ_MAX)
    return IRQ_VECTOR_INVALID;

  irq_desc_t* desc = &irq_descs[irq];

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  u32 vector = desc->vector;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  return vector;
}
