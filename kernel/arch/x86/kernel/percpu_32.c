#include <asm/percpu_32.h>
#include <asm/gdt_32.h>
#include <asm/idt_32.h>
#include <kernel/cpu.h>
#include <kernel/containerof.h>

int arch_percpu_early_init_32(arch_cpu_info_32_t* arch_cpu)
{
  if(!arch_cpu)
    return -1;
  
  arch_cpu->self = container_of(arch_cpu, cpu_info_t, arch);
  arch_cpu->kernel_stack = 0;

  if(gdt_early_setup_32(arch_cpu))
    return -2;
  
  if(idt_early_setup_32(arch_cpu))
    return -3;

  if(gdt_percpu_setup_32(arch_cpu))
    return -4;

  return 0;
}
