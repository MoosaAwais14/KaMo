#include <kernel/start_kernel.h>
#include <compiler/attributes.h>

boot_info_t kernel_boot_info;

void __noreturn start_kernel(void)
{
  for(;;);
}
