#ifndef _KERNEL_ADDRESS_H
#define _KERNEL_ADDRESS_H

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/types.h>

typedef uptr  addr_t;
typedef u64   phys_addr_t;
typedef uptr  virt_addr_t;

#endif

#endif
