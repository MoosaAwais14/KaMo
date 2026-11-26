#ifndef DRIVERS_CONSOLE_CONSOLE_H
#define DRIVERS_CONSOLE_CONSOLE_H

#include <stddef.h>

typedef struct console_device_s {
  const char* name;

  int (*write)(struct console_device_s* dev, const char* buf, size_t len);
  int (*putc)(struct console_device_s* dev, char c);

  struct console_device_s* next;
} console_device_t;

extern int console_register(console_device_t* dev);
extern int console_write(const char* buf, size_t len);
extern int console_putc(char c);
#endif
