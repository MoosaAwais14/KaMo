#include <asm/gdt_32.h>
#include <asm/desc_defs.h>

int gdt_early_setup_32(arch_cpu_info_32_t* arch_cpu)
{
  if(!arch_cpu)
    return -1;
  
  arch_cpu->gs_sel = GDT_SEL(GDT_INDEX_NULL, 0);

  gdt_entry_32_t* table = arch_cpu->gdt.entries;
  gdt_ptr_32_t* gdtr = &arch_cpu->gdt.ptr;

  gdtr->base = (u32)table;
  gdtr->limit = sizeof(gdt_entry_32_t) * GDT_ENTRY_COUNT_32 - 1;

  gdt_set_gate_32(&table[GDT_INDEX_NULL], 0x00000000, 0x00000000, 0x00, 0x00);

  gdt_set_gate_32(&table[GDT_INDEX_KERNEL_CS], 0x00000000, 0xFFFFFFFF, 0x9A, 0xCF);
  gdt_set_gate_32(&table[GDT_INDEX_KERNEL_DS], 0x00000000, 0xFFFFFFFF, 0x92, 0xCF);

  gdt_set_gate_32(&table[GDT_INDEX_USER_CS], 0x00000000, 0xFFFFFFFF, 0xFA, 0xCF);
  gdt_set_gate_32(&table[GDT_INDEX_USER_DS], 0x00000000, 0xFFFFFFFF, 0xF2, 0xCF);
  
  gdtr_load_32(gdtr, GDT_SEL(GDT_INDEX_KERNEL_CS, 0), GDT_SEL(GDT_INDEX_KERNEL_DS, 0)); 
  return 0;
}

int gdt_percpu_setup_32(arch_cpu_info_32_t* arch_cpu)
{
  if(!arch_cpu)
    return -1;
  
  gdt_entry_32_t* table = arch_cpu->gdt.entries;

  gdt_set_gate_32(&table[GDT_INDEX_PERCPU], (u32)arch_cpu, (u32)(sizeof(*arch_cpu) - 1), 0x92, 0x40);
  arch_cpu->gs_sel = GDT_SEL(GDT_INDEX_PERCPU, 0);
  gdt_load_gs_32(arch_cpu->gs_sel);

  return 0;
}
