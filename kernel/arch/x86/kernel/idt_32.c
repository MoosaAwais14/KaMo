#include <asm/idt_32.h>
#include <kernel/interrupt.h>

static inline u8 idt_default_flags(u32 vector);

static void idt_init_defaults(idt_entry_32_t* table);

extern const void* idt_default_stubs[IDT_ENTRY_COUNT_32];

int idt_early_setup_32(arch_cpu_info_32_t* arch_cpu)
{
  if(!arch_cpu)
    return -1;
  
  idt_entry_32_t* table = arch_cpu->idt.entries;
  idt_ptr_32_t* idtr = &arch_cpu->idt.ptr;

  idtr->base = (u32)table;
  idtr->limit = sizeof(idt_entry_32_t) * IDT_ENTRY_COUNT_32 - 1;
  
  idt_init_defaults(table);
  idt_load_32(idtr);

  return 0;
}

void idt_dispatch_32(idt_frame_32_t* idt_frame)
{
  interrupt_context_t ctx = {
    .vector = idt_frame->vector,
    .arch = idt_frame
  };
  interrupt_dispatch(&ctx);
}

static void idt_init_defaults(idt_entry_32_t* table)
{
  for (u32 vector = 0; vector < IDT_ENTRY_COUNT_32; vector++) 
  {
    idt_entry_32_t* entry = &table[vector];
    u32 stub_entry = (u32)idt_default_stubs[vector];
    u8 flags = idt_default_flags(vector);
    
    idt_set_gate_32(entry, stub_entry, GDT_SEL(GDT_INDEX_KERNEL_CS, 0),flags);
  }
}

static inline u8 idt_default_flags(u32 vector)
{
  if (vector == 3 || vector == 4)
    return IDT_USER_TRAP_GATE_32;

  if (vector < IDT_IRQ_VECTOR_BASE_32)
    return IDT_DEFAULT_INTERRUPT_GATE_32;

  return IDT_DEFAULT_INTERRUPT_GATE_32;
}
