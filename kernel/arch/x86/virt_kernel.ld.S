#include <asm/page.h>
#include <asm/sizes.h>

ENTRY(_start)

PHDRS
{
  boot_text   PT_LOAD FLAGS(5);
  boot_rodata PT_LOAD FLAGS(4);
  boot_data   PT_LOAD FLAGS(6);

  kernel_text   PT_LOAD FLAGS(5);
  kernel_rodata PT_LOAD FLAGS(4);
  kernel_data   PT_LOAD FLAGS(6);
}

SECTIONS
{
  . = LOAD_PHYSICAL_ADDR;

  .boot.text ALIGN(4K) :
  {
    *(.boot.text)
  } :boot_text

  .boot.rodata ALIGN(4K) :
  {
    *(.boot.rodata)
  } :boot_rodata

  .boot.data ALIGN(4K) :
  {
    *(.boot.data)
  } :boot_data

  .boot.bss ALIGN(4K) (NOLOAD) :
  {
    *(.boot.bss)
  } :boot_data

  . = ALIGN(4K);
  . += PAGE_OFFSET;

  .text ALIGN(4K) : AT(ADDR(.text) - PAGE_OFFSET)
  {
    _stext = .;

    *(.text*)
  } :kernel_text
  _etext = .;

  .rodata ALIGN(4K) : AT(ADDR(.rodata) - PAGE_OFFSET)
  {
    _srodata = .;

    *(.rodata*)
  } :kernel_rodata
  _erodata = .;

  .data ALIGN(4K) : AT(ADDR(.data) - PAGE_OFFSET)
  {
    _sdata = .;

    __stack_bottom = .;
    . += KERNEL_STACK_SIZE;
    . = ALIGN(KERNEL_STACK_ALIGN);
    __stack_top = .;

    *(.data*)
  } :kernel_data
  _edata = .;

  .bss ALIGN(4K) (NOLOAD) : AT(ADDR(.bss) - PAGE_OFFSET)
  {
    _sbss = .;

    *(.bss*)
    *(COMMON)
  } :kernel_data
  _ebss = .;

  . = ALIGN(4K);
}
