#ifndef _ASM_GDT_32_H
#define _ASM_GDT_32_H

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/types.h>
#include <compiler/attributes.h>
#include <asm/desc_types_32.h>

static inline void gdt_set_gate_32(gdt_entry_32_t* entry, u32 base, u32 limit, u8 access, u8 granularity)
{
  entry->base_low = (base & 0xFFFF);
  entry->base_middle = (base >> 16) & 0xFF;
  entry->base_high = (base >> 24) & 0xFF;

  entry->limit_low = (limit & 0xFFFF);
  entry->granularity = ((limit >> 16) & 0x0F);

  entry->granularity |= (granularity & 0xF0);
  entry->access = access;
}

static inline void gdt_load_32(const void *gdt_ptr, u16 code_sel, u16 data_sel) 
{
  __asm__ volatile (
    "lgdt (%0)\n\t"

    "mov %1, %%ax\n\t"
    "mov %%ax, %%ds\n\t"
    "mov %%ax, %%es\n\t"
    "mov %%ax, %%fs\n\t"
    "mov %%ax, %%gs\n\t"
    "mov %%ax, %%ss\n\t"

    "push %2\n\t"
    "push $1f\n\t"
    "lretl\n\t"

    "1:\n\t"

    :
    : "r"(gdt_ptr), "r"(data_sel), "r"(code_sel)
    : "ax", "memory"
  );
}

static inline void gdt_load_segments_32(u16 code_sel, u16 data_sel)
{
  __asm__ volatile (
    "movw %0, %%ax\n\t"
    "movw %%ax, %%ds\n\t"
    "movw %%ax, %%es\n\t"
    "movw %%ax, %%ss\n\t"

    "pushl %1\n\t"
    "pushl $1f\n\t"
    "lretl\n\t"
    "1:\n\t"
    :
    : "r" (data_sel), "r" (code_sel)
    : "ax", "memory"
  );
}

static inline void seg_set_gs_32(u16 gs_sel)
{
  __asm__ volatile ("movw %0, %%gs" : : "r"(gs_sel) : "memory");
}

static inline void seg_set_fs_32(u16 fs_sel)
{
  __asm__ volatile ("movw %0, %%fs" : : "r"(fs_sel) : "memory");
}

#include <asm/percpu.h>

extern int gdt_early_setup_32(arch_cpu_info_32_t* arch_cpu);

#endif

#endif
