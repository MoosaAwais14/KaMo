#include <kernel/percpu.h>

int percpu_early_init(cpu_info_t* cpu_info)
{
  if(!cpu_info)
    return -1;

  if(arch_percpu_early_init(&cpu_info->arch))
    return -2;

  return 0;
}
