#include <asm/desc_defs.h>

  .section .text
  .extern idt_dispatch_32
isr_common_stub_32:
  pushal
  xorl %eax, %eax
  movw %ds, %ax
  pushl %eax
  movw %es, %ax
  pushl %eax
  movw %fs, %ax
  pushl %eax
  movw %gs, %ax
  pushl %eax

  movw $GDT_SEL(GDT_INDEX_KERNEL_DS, 0), %ax
  movw %ax, %ds
  movw %ax, %es

  cld
  pushl %esp
  call idt_dispatch_32
  addl $4, %esp

  popl %eax
  movw %ax, %gs
  popl %eax
  movw %ax, %fs
  popl %eax
  movw %ax, %es
  popl %eax
  movw %ax, %ds
  popal

  addl $8, %esp
  iret

  .section .text
  .altmacro

.macro GEN_ISR_32 n
isr_32_\n:
  .if (\n == 8)  || \
    (\n == 10) || \
    (\n == 11) || \
    (\n == 12) || \
    (\n == 13) || \
    (\n == 14) || \
    (\n == 17) || \
    (\n == 21) || \
    (\n == 29) || \
    (\n == 30)
    pushl $\n
  .else
    pushl $0
    pushl $\n
  .endif
  jmp isr_common_stub_32
.endm

.macro GEN_ALL_ISR_32 i, n
  GEN_ISR_32 \i
  .if \i < \n
    GEN_ALL_ISR_32 %(\i + 1), \n
  .endif
.endm

  .align 4
GEN_ALL_ISR_32 0, 99
GEN_ALL_ISR_32 100, 199
GEN_ALL_ISR_32 200, 255

  .section .data
  .global idt_default_stubs

.macro ADD_ALL_ISR_32 i, n
  .long isr_32_\i
  .if \i < \n
    ADD_ALL_ISR_32 %(\i + 1), \n
  .endif
.endm

  .align 4
idt_default_stubs:
  ADD_ALL_ISR_32 0, 99
  ADD_ALL_ISR_32 100, 199
  ADD_ALL_ISR_32 200, 255

