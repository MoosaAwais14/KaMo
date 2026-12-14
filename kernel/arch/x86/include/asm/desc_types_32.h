#ifndef _ASM_DESC_TYPES_32_H
#define _ASM_DESC_TYPES_32_H

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/types.h>
#include <compiler/attributes.h>

typedef struct gdt_entry_32_s {
  u16 limit_low;
  u16 base_low;
  u8  base_middle;
  u8  access;
  u8  granularity;
  u8  base_high;
} __packed gdt_entry_32_t;

typedef struct gdt_ptr_32_s {
  u16 limit;
  u32 base;
} __packed gdt_ptr_32_t;

typedef struct idt_entry_32_s {
  u16 base_low;
  u16 selector;
  u8  always0;
  u8  flags;
  u16 base_high;
} __packed idt_entry_32_t;

typedef struct idt_ptr_32_s {
  u16 limit;
  u32 base;
} __packed idt_ptr_32_t;

#endif

#endif
