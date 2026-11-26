#include <drivers/console/console.h>

static console_device_t* console_head = NULL;

int console_register(console_device_t* dev)
{
  if (!dev)
    return -1;

  console_device_t** phead = &console_head;

  while (*phead)
  {
    if (*phead == dev)
      return -1;

    phead = &(*phead)->next;
  }

  dev->next = NULL;
  *phead = dev;

  return 0;
}

int console_write(const char* buf, size_t len)
{
  if (!buf || len == 0)
    return -1;

  int ret = 0;

  console_device_t* dev = console_head;

  while (dev)
  {
    if (dev->write)
    {
      if (dev->write(dev, buf, len) < 0)
        ret = -1;
    }

    dev = dev->next;
  }

  return ret;
}

int console_putc(char c)
{
  int ret = 0;

  console_device_t* dev = console_head;

  while (dev)
  {
    if (dev->putc)
    {
      if (dev->putc(dev, c) < 0)
        ret = -1;
    }

    dev = dev->next;
  }

  return ret;
}
