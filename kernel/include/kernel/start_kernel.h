#ifndef _KERNEL_START_KERNEL
#define _KERNEL_START_KERNEL

#include <kernel/boot_info.h>
#include <compiler/attributes.h>

extern boot_info_t kernel_boot_info;

extern void __noreturn start_kernel(void);

#endif
