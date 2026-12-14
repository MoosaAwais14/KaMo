#ifndef _ASM_PAGING_TYPES_32_H
#define _ASM_PAGING_TYPES_32_H

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/types.h>
#include <asm/page.h>
#include <compiler/attributes.h>

#define PAGE_TABLES_ENTRIES     1024
#define PAGE_DIRECTORY_ENTRIES  1024

#define PTE_PRESENT  (1u << 0)
#define PTE_RW       (1u << 1)
#define PTE_USER     (1u << 2)
#define PTE_PWT      (1u << 3)
#define PTE_PCD      (1u << 4)
#define PTE_ACCESSED (1u << 5)
#define PTE_DIRTY    (1u << 6)
#define PTE_PAT_4K   (1u << 7)
#define PTE_GLOBAL   (1u << 8)

#define PDE_PS       (1u << 7)
#define PDE_PAT_4M   (1u << 12)

typedef union {
  u32 value;
} pde_t;

typedef union {
  u32 value;
} pd_huge_t;

typedef union {
  u32 value;
} pte_t;

typedef struct pt_s
{
  pte_t pages[PAGE_TABLES_ENTRIES];
} pt_t __aligned(PAGE_SIZE);

typedef struct pd_s
{
  pde_t entries[PAGE_DIRECTORY_ENTRIES];
} pd_t __aligned(PAGE_SIZE);

#endif

#endif
