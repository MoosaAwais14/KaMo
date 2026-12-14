#ifndef _ASM_DESC_DEFS_H
#define _ASM_DESC_DEFS_H

#define IDT_ENTRY_COUNT_32  256

#define GDT_INDEX_NULL          0
#define GDT_INDEX_KERNEL_CS     1
#define GDT_INDEX_KERNEL_DS     2
#define GDT_INDEX_USER_CS       3
#define GDT_INDEX_USER_DS       4
#define GDT_INDEX_TSS           5
#define GDT_INDEX_PERCPU        6
#define GDT_ENTRY_COUNT_32      7

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/types.h>

#define GDT_SEL(index, rpl) \
  ((u16)((((u32)(index)) << 3) | (((u32)(rpl)) & 0x3u)))

#else

#define GDT_SEL(index, rpl)  \
  ((index << 3) | (rpl & 0x3))

#endif

#endif
