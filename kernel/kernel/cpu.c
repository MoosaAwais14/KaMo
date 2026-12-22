#include <kernel/cpu.h>
#include <kernel/percpu.h>

static cpu_info_t cpu_cache[NR_CPU];

int cpu_early_init(u32 cpu_id)
{
  if(cpu_id > NR_CPU)
    return -1;

  cpu_info_t* cpu = &cpu_cache[cpu_id];
  
  if(cpu->online)
    return -2;

  cpu->cpu_id = cpu_id;
  cpu->online = 0;
  atomic_init_val(&cpu->preempt, 0);
  atomic_init_val(&cpu->in_irq, 0);

  if(percpu_early_init(cpu))
    return -3;

  cpu->online = -1;

  return 0;
}
