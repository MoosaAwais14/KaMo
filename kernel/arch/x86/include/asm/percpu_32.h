#ifndef _ASM_PERCPU_32_H
#define _ASM_PERCPU_32_H

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/types.h>
#include <kernel/address.h>
#include <compiler/attributes.h>
#include <asm/desc_defs.h>
#include <asm/desc_types_32.h>

typedef struct cpu_info_s cpu_info_t;

typedef struct arch_cpu_info_32_s {
  cpu_info_t *self;
  virt_addr_t kernel_stack;
  u16 gs_sel;

  struct {
    gdt_entry_32_t entries[GDT_ENTRY_COUNT_32];
    gdt_ptr_32_t ptr;
  } gdt;

  struct {
    idt_entry_32_t entries[IDT_ENTRY_COUNT_32];
    idt_ptr_32_t ptr;
  } idt;
} arch_cpu_info_32_t;

extern int arch_percpu_early_init_32(arch_cpu_info_32_t* arch_cpu);

typedef arch_cpu_info_32_t arch_cpu_info_t;

#endif

#endif
