#include <asm/page.h>
#include <asm/sizes.h>

ENTRY(_start)

SECTIONS
{
  . = LOAD_PHYSICAL_ADDR;

  .boot.text ALIGN(4K) :
  {
    *(.boot.text)
  }

  .boot.rodata ALIGN(4K) :
  {
    *(.boot.rodata)
  }

  .boot.data ALIGN(4K) :
  {
    *(.boot.data)
  }

  .boot.bss ALIGN(4K) (NOLOAD) :
  {
    *(.boot.bss)
  }

  . = ALIGN(4K);
  . += PAGE_OFFSET;

  .text ALIGN(4K) : AT(ADDR(.text) - PAGE_OFFSET)
  {
    _stext = .;

    *(.text*)
  }
  _etext = .;

  .rodata ALIGN(4K) : AT(ADDR(.rodata) - PAGE_OFFSET)
  {
    _srodata = .;

    *(.rodata*)
  }
  _erodata = .;

  .data ALIGN(4K) : AT(ADDR(.data) - PAGE_OFFSET)
  {
    _sdata = .;

    __stack_bottom = .;
    . += KERNEL_STACK_SIZE;
    . = ALIGN(KERNEL_STACK_ALIGN);
    __stack_top = .;

    *(.data*)
  }
  _edata = .;

  .init ALIGN(4K) : AT(ADDR(.init) - PAGE_OFFSET)
  {
    _sinit = .;

    __init_begin = .;

    *(.init.text)
      *(.init.text.*)

      *(.init.data)
      *(.init.data.*)

      *(.init.rodata)
      *(.init.rodata.*)

      . = ALIGN(8);

    __initcall_start = .;

    KEEP(*(.initcall))
    KEEP(*(.initcall.*))

      . = ALIGN(8);

    __initcall_end = .;

    __init_end = .;
  }
    _einit = .;

  .bss ALIGN(4K) (NOLOAD) : AT(ADDR(.bss) - PAGE_OFFSET)
  {
    _sbss = .;

    *(.bss*)
    *(COMMON)
  }
  _ebss = .;

  . = ALIGN(4K);
}
