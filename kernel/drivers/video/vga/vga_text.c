#include <drivers/video/vga/vga_text.h>
#include <mm/ioremap.h>
#include <lib/string.h>

struct vga_text_s {
  volatile uint16_t *buffer;
  size_t width;
  size_t height;
  size_t cursor_x;
  size_t cursor_y;
  uint8_t foreground;
  uint8_t background;
};

#define VGA_ENTRY(ch, fg, bg) \
  ((uint16_t)(ch) | ((uint16_t)((fg) | ((bg) << 4)) << 8))

static struct vga_text_s vga_text = { 0 };

static uint16_t vga_entry(char c);

static void vga_scroll(void);

int vga_text_init(phys_addr_t phys_addr, size_t width, size_t height)
{
  if (!phys_addr || width == 0 || height == 0)
    return -1;

  if (width > SIZE_MAX / height)
    return -1;

  size_t cells = width * height;

  if (cells > SIZE_MAX / sizeof(uint16_t))
    return -1;

  size_t buffer_size = cells * sizeof(uint16_t);

  if (ioremap(phys_addr, buffer_size, MMU_FLAG_READ | MMU_FLAG_WRITE, (void *)&vga_text.buffer) != MMU_OK)
    return -1;

  vga_text.width = width;
  vga_text.height = height;
  vga_text.cursor_x = 0;
  vga_text.cursor_y = 0;
  vga_text.foreground = 0x07;
  vga_text.background = 0x00;

  return vga_text_clear();
}

int vga_text_putc(char c)
{
  if (!vga_text.buffer)
    return -1;

  switch (c) {
    case '\n':
      vga_text.cursor_x = 0;
      vga_text.cursor_y++;
      break;

    case '\r':
      vga_text.cursor_x = 0;
      break;

    case '\b':
      if (vga_text.cursor_x > 0)
        vga_text.cursor_x--;
      else if (vga_text.cursor_y > 0) {
        vga_text.cursor_y--;
        vga_text.cursor_x = vga_text.width - 1;
      }

      vga_text.buffer[vga_text.cursor_y * vga_text.width +
        vga_text.cursor_x] = vga_entry(' ');
      break;

    case '\t':
    vga_text_cursor:
      for (size_t i = 0; i < 4; i++) {
        if (vga_text_putc(' ') != 0)
          return -1;
      }
      break;

    default:
      vga_text.buffer[vga_text.cursor_y * vga_text.width +
        vga_text.cursor_x] = vga_entry(c);

      vga_text.cursor_x++;
      break;
  }

  if (vga_text.cursor_x >= vga_text.width) {
    vga_text.cursor_x = 0;
    vga_text.cursor_y++;
  }

  if (vga_text.cursor_y >= vga_text.height)
    vga_scroll();

  return 0;
}

int vga_text_clear(void)
{
  if (!vga_text.buffer)
    return -1;

  uint16_t blank = vga_entry(' ');

  for (size_t i = 0; i < vga_text.width * vga_text.height; i++)
    vga_text.buffer[i] = blank;

  vga_text.cursor_x = 0;
  vga_text.cursor_y = 0;

  return 0;
}

int vga_text_set_color(uint8_t foreground, uint8_t background)
{
  if (foreground > 15 || background > 15)
    return -1;

  vga_text.foreground = foreground;
  vga_text.background = background;

  return 0;
}

static uint16_t vga_entry(char c)
{
  return VGA_ENTRY(c, vga_text.foreground, vga_text.background);
}

static void vga_scroll(void)
{
  size_t cells = vga_text.width * vga_text.height;

  for (size_t i = 0; i < cells - vga_text.width; i++)
    vga_text.buffer[i] = vga_text.buffer[i + vga_text.width];

  uint16_t blank = vga_entry(' ');

  for (size_t i = cells - vga_text.width; i < cells; i++)
    vga_text.buffer[i] = blank;

  vga_text.cursor_y = vga_text.height - 1;
}
