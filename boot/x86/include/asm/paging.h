#ifndef _BOOT_X86_INCLUDE_ASM_PAGING_H
#define _BOOT_X86_INCLUDE_ASM_PAGING_H

#include <kernel/types.h>
#include <compiler/attributes.h>

#define PAGE_DIRECTORY_ENTRIES  1024

typedef struct page_directory_entry_ps1_s {
  u32 present      : 1;
  u32 rw           : 1;
  u32 user         : 1;
  u32 pwt          : 1;
  u32 pcd          : 1;
  u32 accessed     : 1;
  u32 dirty        : 1;
  u32 page_size    : 1; 
  u32 global       : 1;
  u32 available    : 3;
  u32 pat          : 1;
  u32 reserved     : 9;
  u32 frame        : 10;
} page_directory_entry_ps1_t;

typedef union {
  u32 value;
  struct page_directory_entry_ps1_s ps1;
} page_directory_entry_t;

typedef struct page_directory_s
{
  page_directory_entry_t entries[PAGE_DIRECTORY_ENTRIES];
} page_directory_t __aligned(4096);

static __always_inline void x86_cpu_write_cr3(u32 cr3)
{
  __asm__ volatile("mov %0, %%cr3" ::"r"(cr3) : "memory");
}

static __always_inline u32 x86_cpu_read_cr3(void)
{
  u32 val;
  __asm__ volatile ("mov %%cr3, %0" : "=r"(val) :: "memory");
  return val;
}

#endif
