#ifndef _BOOT_X86_INCLUDE_CPU_H
#define _BOOT_X86_INCLUDE_CPU_H

#include <kernel/types.h>
#include <compiler/attributes.h>
#include <cpuid.h>

static __always_inline void x86_cpu_cli(void)
{
  __asm__ volatile("cli" ::: "memory");
}

static __always_inline void x86_cpu_sti(void)
{
  __asm__ volatile("sti" ::: "memory");
}

static __always_inline void x86_cpu_pause(void)
{
  __asm__ volatile("pause" ::: "memory");
}

static __always_inline void x86_cpu_halt(void)
{
  __asm__ volatile("hlt" ::: "memory");
}

static __always_inline u32 x86_cpu_read_cr0(void)
{
  u32 val;
  __asm__ volatile ("mov %%cr0, %0" : "=r"(val) :: "memory");
  return val;
}

static __always_inline void x86_cpu_write_cr0(u32 cr0)
{
  __asm__ volatile("mov %0, %%cr0" ::"r"(cr0) : "memory");
}

static __always_inline u32 x86_cpu_read_cr4(void)
{
  u32 val;
  __asm__ volatile ("mov %%cr4, %0" : "=r"(val) :: "memory");
  return val;
}

static __always_inline void x86_cpu_write_cr4(u32 cr4)
{
  __asm__ volatile("mov %0, %%cr4" ::"r"(cr4) : "memory");
}

static __always_inline void x86_cpu_cpuid(unsigned int* eax, unsigned int* ebx, unsigned int* ecx, unsigned int* edx)
{
  __get_cpuid(1, eax, ebx, ecx, edx);
}

static __always_inline u8 x86_cpu_pse_support(void)
{
  unsigned int eax, ebx, ecx, edx;
  x86_cpu_cpuid(&eax, &ebx, &ecx, &edx);
  return (edx & (1u << 3u));
}

#endif
