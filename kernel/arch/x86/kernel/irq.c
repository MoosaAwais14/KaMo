#include <asm/irq.h>
#include <kernel/interrupt.h>
#include <asm/i8259.h>
#include <asm/idt_32.h>


static void irqchip_handle(irq_desc_t* desc);

int arch_irq_init(void)
{
  int ret = legacy_pic.init(NULL);
  if (ret != 0)
    return ret;

  for(u32 i = 0; i < 16; i++)
  {
    u32 vector = IDT_IRQ_VECTOR_BASE_32 + i;

    if (irq_set_chip(i, &legacy_pic) != 0 ||
        irq_set_vector(i, vector) != 0 ||
        irq_register(i, irqchip_handle) != 0 ||
        irq_set_cfg(i, IRQ_TRIGGER_DEFAULT | IRQ_POLARITY_DEFAULT) != 0 ||
        interrupt_set_irq(vector, i) != 0 ||
        irq_disable(i) != 0)
      return -1;
  }

  return 0;
}

static void irqchip_handle(irq_desc_t* desc)
{
  if (!desc)
    return;

  irq_flags_t irq_flags = spin_lock_irqsave(&desc->lock);
  const irq_chip_t* chip = desc->chip;
  const u32 irq = desc->irq;
  irq_action_t action = desc->action;
  void* arg = desc->arg;
  spin_unlock_irqrestore(&desc->lock, irq_flags);

  if (!chip)
    return;

  if (chip->mask)
    chip->mask(irq);

  if (action)
    action(irq, arg);

  if (chip->eoi)
    chip->eoi(irq);

  irq_flags = spin_lock_irqsave(&desc->lock);
  if (desc->chip == chip && desc->enabled && chip->unmask)
    chip->unmask(irq);
  spin_unlock_irqrestore(&desc->lock, irq_flags);
}
