#ifndef DRIVERS_VIDEO_VGA_VGA_TEXT_H
#define DRIVERS_VIDEO_VGA_VGA_TEXT_H

#include <stdint.h>
#include <stddef.h>
#include <kernel/address.h>

extern int vga_text_init(phys_addr_t phys_addr, size_t width, size_t height);
extern int vga_text_putc(char c);
extern int vga_text_clear(void);
extern int vga_text_set_color(uint8_t foreground, uint8_t background);

#endif
