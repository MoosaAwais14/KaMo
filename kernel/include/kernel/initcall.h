#ifndef KERNEL_INITCALL_H
#define KERNEL_INITCALL_H

// TODO:
// Unsloppify..

typedef int (*initcall_func_t)(void);

typedef struct initcall_s {
  int level;
  initcall_func_t func;
} initcall_t;

#define __init      __attribute__((section(".init.text"), used))
#define __initdata  __attribute__((section(".init.data"), used))
#define __initconst __attribute__((section(".init.rodata"), used))

#define __initcall(fn, lvl)                         \
    static const initcall_t __initcall_##fn         \
    __attribute__((section(".initcall"), used,      \
                   aligned(8))) = {                 \
        .level = (lvl),                             \
        .func = fn,                                 \
    }

extern int do_initcalls(void);

#endif
