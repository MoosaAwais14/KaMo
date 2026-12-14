#ifndef _ASM_IDT_32_H
#define _ASM_IDT_32_H

#define IDT_IRQ_VECTOR_BASE_32 0x20

#define IDT_DEFAULT_INTERRUPT_GATE_32 0x8E
#define IDT_DEFAULT_TRAP_GATE_32      0x8F
#define IDT_USER_TRAP_GATE_32         0xEF

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/types.h>
#include <compiler/attributes.h>
#include <asm/desc_types_32.h>

typedef struct idt_frame_32_s {
  u32 gs;
  u32 fs;
  u32 es;
  u32 ds;

  u32 edi;
  u32 esi;
  u32 ebp;
  u32 esp;
  u32 ebx;
  u32 edx;
  u32 ecx;
  u32 eax;

  u32 vector;
  u32 error_code;

  u32 eip;
  u32 cs;
  u32 eflags;
} __packed idt_frame_32_t;

typedef struct idt_user_frame_32 {
  idt_frame_32_t base;
  u32 useresp;
  u32 ss;
} __packed idt_user_frame_32_t;

static inline void idt_set_gate_32(idt_entry_32_t* entry, u32 base, u16 selector, u8 flags)
{
  entry->base_high = (base >> 16) & 0xFFFF;
  entry->base_low = (base & 0xFFFF);
  entry->always0 = 0;
  entry->selector = selector;
  entry->flags = flags;
}

static inline void idt_load_32(const void* idt_ptr) 
{
  __asm__ volatile(
    "lidt (%0)"
    :
    : "r"(idt_ptr)
    : "ax", "memory"
  );
}

#include <asm/percpu.h>

extern int idt_early_setup_32(arch_cpu_info_32_t* arch_cpu);

extern void idt_dispatch_32(idt_frame_32_t* idt_frame);

#endif

#endif
