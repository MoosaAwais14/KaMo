#ifndef KERNEL_KPRINT_H
#define KERNEL_KPRINT_H

#include <stdarg.h>

extern int kprint(const char* str);
extern int kprintf(const char *fmt, ...);

#endif
