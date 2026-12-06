#ifndef _ASM_IO_H
#define _ASM_IO_H

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/address.h>
#include <compiler/attributes.h>

static __always_inline u8 inb(u16 port)
{
  u8 rv;
  __asm__ volatile("inb %1, %0" : "=a"(rv) : "dN"(port) : "memory");
  return rv;
}

static __always_inline void outb(u16 port, u8 data)
{
  __asm__ volatile("outb %1, %0" ::"dN"(port), "a"(data) : "memory");
}

static __always_inline u16 inw(u16 port)
{
  u16 rv;
  __asm__ volatile("inw %1, %0" : "=a"(rv) : "dN"(port) : "memory");
  return rv;
}

static __always_inline void outw(u16 port, u16 data)
{
  __asm__ volatile("outw %1, %0" ::"dN"(port), "a"(data) : "memory");
}

static __always_inline u32 inl(u16 port) 
{
  u32 rv;
  __asm__ volatile ("inl %1, %0" : "=a"(rv) : "dN"(port) : "memory");
  return rv;
}

static __always_inline void outl(u16 port, u32 data) 
{
  __asm__ volatile ("outl %1, %0" :: "dN"(port), "a"(data) : "memory");
}

static __always_inline void writeb(virt_addr_t addr, u8 val) 
{
  *(volatile u8*)addr = val;
}

static __always_inline u8 readb(virt_addr_t addr) 
{
  return *(volatile u8*)addr;
}

static __always_inline void writew(virt_addr_t addr, u16 val) 
{
  *(volatile u16*)addr = val;
}

static __always_inline u16 readw(virt_addr_t addr) 
{
  return *(volatile u16*)addr;
}

static __always_inline void writel(virt_addr_t addr, u32 val) 
{
  *(volatile u32*)addr = val;
}

static __always_inline u32 readl(virt_addr_t addr) 
{
  return *(volatile u32*)addr;
}

static __always_inline void writeq(virt_addr_t addr, u64 val) 
{
  *(volatile u64*)addr = val;
}

static __always_inline u64 readq(virt_addr_t addr) 
{
  return *(volatile u64*)addr;
}

#endif

#endif
