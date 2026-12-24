#include <asm/i8259.h>
#include <asm/io.h>
#include <kernel/spinlock.h>

static inline void io_wait(void);

static spinlock_t lock = SPINLOCK_INIT;

static int legacy_init(void* __unused__)
{
  unsigned long irq_flags = spin_lock_irqsave(&lock);
  outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
  io_wait();
  outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
  io_wait();

  outb(PIC1_DATA, PIC_MASTER_OFFSET);
  io_wait();
  outb(PIC2_DATA, PIC_SLAVE_OFFSET);
  io_wait();

  outb(PIC1_DATA, 1 << CASCADE_IRQ);
  io_wait();
  outb(PIC2_DATA, CASCADE_IRQ);
  io_wait();

  outb(PIC1_DATA, ICW4_8086);
  io_wait();
  outb(PIC2_DATA, ICW4_8086);
  io_wait();

  outb(PIC1_DATA, 0xFF);
  outb(PIC2_DATA, 0xFF);

  spin_unlock_irqrestore(&lock, irq_flags);
  return 0;
}

static void legacy_shutdown(void)
{
  irq_flags_t irq_flags = spin_lock_irqsave(&lock);
  outb(PIC1_DATA, 0xFF);
  outb(PIC2_DATA, 0xFF);
  spin_unlock_irqrestore(&lock, irq_flags);
}

static int legacy_configure(u32 irq, irq_cfg_t cfg)
{
  return 0;
}

static int legacy_mask(u32 irq)
{
  irq_flags_t irq_flags = spin_lock_irqsave(&lock);
  u16 port = (irq < 8) ? PIC1_DATA : PIC2_DATA;
  u8 value = inb(port) | (1 << (irq % 8));
  outb(port, value);
  spin_unlock_irqrestore(&lock, irq_flags);
  return 0;
}

static int legacy_unmask(uint32_t irq)
{
  irq_flags_t irq_flags = spin_lock_irqsave(&lock);
  u16 port = (irq < 8) ? PIC1_DATA : PIC2_DATA;
  u8 value = inb(port) & ~(1 << (irq % 8));
  outb(port, value);
  spin_unlock_irqrestore(&lock, irq_flags);
  return 0;
}

static void legacy_eoi(uint32_t irq)
{
  irq_flags_t irq_flags = spin_lock_irqsave(&lock);
  if (irq >= 8)
  {
    outb(PIC2_COMMAND, PIC_EOI);
  }

  outb(PIC1_COMMAND, PIC_EOI);
  spin_unlock_irqrestore(&lock, irq_flags);
}

static inline void io_wait(void)
{
  outb(0x80, 0);
}

const irq_chip_t legacy_pic = {
  .name = "i8259",

  .init = legacy_init,
  .shutdown = legacy_shutdown,

  .configure = legacy_configure,

  .mask = legacy_mask,
  .unmask = legacy_unmask,

  .eoi = legacy_eoi
};
