#include <kernel/start_kernel.h>
#include <compiler/attributes.h>
#include <kernel/interrupt.h>
#include <kernel/cpu.h>
#include <kernel/irq.h>
#include <asm/setup.h>
#include <asm/processor.h>
#include <asm/irqflags.h>

boot_info_t kernel_boot_info;

void __noreturn start_kernel(void)
{
  local_irq_disable();

  interrupt_setup();
  cpu_early_init(0);
  irq_init();

  setup_arch();
  
  for(;;)
  {
    arch_cpu_idle();
  }
}
