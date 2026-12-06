#ifndef _BOOT_X86_INCLUDE_ASM_IO_H
#define _BOOT_X86_INCLUDE_ASM_IO_H

#include <kernel/types.h>
#include <compiler/attributes.h>

static __always_inline u8 x86_inb(u16 port)
{
  u8 rv;
  __asm__ volatile("inb %1, %0" : "=a"(rv) : "dN"(port) : "memory");
  return rv;
}

static __always_inline void x86_outb(u16 port, u8 data)
{
  __asm__ volatile("outb %1, %0" ::"dN"(port), "a"(data) : "memory");
}

#endif
