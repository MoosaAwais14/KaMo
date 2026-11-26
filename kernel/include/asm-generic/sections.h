#ifndef ASM_GENERIC_SECTIONS_H
#define ASM_GENERIC_SECTIONS_H

extern char _stext[], _etext[];
extern char _sdata[], _edata[];
extern char _srodata[], _erodata[];
extern char _sinit[], __init_begin[], __initcall_start[], 
  __initcall_end[], __init_end[], _einit[];
extern char _sbss[], _ebss[];

#endif
