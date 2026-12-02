#include <kernel/kprint.h>
#include <lib/string.h>
#include <lib/printf.h>
#include <drivers/console/console.h>

#include <lib/printf.h>

int kprint(const char *str)
{
  return console_write(str, strlen(str));
}

int kprintf(const char *fmt, ...)
{
  char buffer[1024];

  va_list va;
  va_start(va, fmt);

  int ret = vsnprintf(buffer, sizeof(buffer), fmt, va);

  va_end(va);

  if (ret < 0)
    return ret;

  size_t len = (size_t)ret;

  if (len >= sizeof(buffer))
    len = sizeof(buffer) - 1;

  if (len > 0)
    return console_write(buffer, len);

  return 0;
}
