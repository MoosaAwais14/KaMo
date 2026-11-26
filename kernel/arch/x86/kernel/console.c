#include <kernel/start_kernel.h>
#include <kernel/initcall.h>

#include <drivers/console/console.h>
#include <drivers/video/vga/vga_text.h>

static int vga_text_console_write(console_device_t *dev, const char *buf, size_t len);
static int vga_text_console_putc(console_device_t *dev, char c);

static console_device_t vga_text_console = {
  .name  = "VGA TEXT",
  .write = vga_text_console_write,
  .putc  = vga_text_console_putc,
};

static __init int kernel_console_init(void)
{
  if (kernel_boot_info.framebuffer.type == BOOT_INFO_FRAMEBUFFER_TYPE_TEXT)
  {
    if(vga_text_init(kernel_boot_info.framebuffer.framebuffer_addr, kernel_boot_info.framebuffer.width, kernel_boot_info.framebuffer.height) == 0)
    {
      console_register(&vga_text_console);
    }
  }

  // TODO:
  // add Serial and Framebuffer support

  return 0;
}
__initcall(kernel_console_init, 1);

static int vga_text_console_write(console_device_t *dev, const char *buf, size_t len)
{
  if (!buf)
    return -1;

  for (size_t i = 0; i < len; i++) {
    if (vga_text_putc(buf[i]) != 0)
      return -1;
  }

  return (int)len;
}

static int vga_text_console_putc(console_device_t *dev, char c)
{
  return vga_text_putc(c);
}
