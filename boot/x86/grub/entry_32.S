#include <asm/sizes.h>

  .section .data

  .align KERNEL_BOOT_STACK_ALIGN
stack_bottom:
  .skip KERNEL_BOOT_STACK_SIZE
stack_top:

  .section .text
  .global _start

_start:
  cli
  cld

  movl $stack_top, %esp

  pushl %ebx
  pushl %eax

  .extern grub2_start32
  call grub2_start32
  addl $8, %esp

.hang:
  hlt
  jmp .hang
