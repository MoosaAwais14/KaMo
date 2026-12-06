#ifndef _GRUB_H
#define _GRUB_H

#include <kernel/types.h>

typedef enum grub_err_e {
  GRUB_ERR_MMAP_MAXED = 3,
  GRUB_ERR_CMDLINE_MAXED = 2,
  GRUB_ERR_BAD_MAGIC = 1,

  GRUB_OK = 0,

  GRUB_ERR_GENERIC = -1,
  GRUB_ERR_BAD_ARGS = -2,
  GRUB_ERR_UNK = -3,
  GRUB_ERR_NOT_INITIALIZED = -4,
  GRUB_ERR_ALREADY_INITIALIZED = -5
} grub_err_t;

#define __boot __attribute__((section(".boot")))

#include "platform.h"

#include "multiboot2.h"

#define GRUB_MULTIBOOT_HEADER(arch, length)                             \
  (struct multiboot_header){                                            \
    .magic = (u32)MULTIBOOT2_HEADER_MAGIC,                              \
    .architecture = (u32)arch,                                          \
    .header_length = (u32)length,                                       \
    .checksum = (u32)(-(u32)(MULTIBOOT2_HEADER_MAGIC + arch + length))  \
  }

#define GRUB_MULTIBOOT_HEADER_TAG(type, flags, size, ...) \
  INT16_TO_LE_BYTES(type),                                \
  INT16_TO_LE_BYTES(flags),                               \
  INT32_TO_LE_BYTES(size),                                \
  __VA_ARGS__

typedef struct grub_multiboot_header_s 
{
  struct multiboot_header header;
  u8 tags_raw[];
} __attribute__ ((__packed__)) grub_multiboot_header_t;

/*
  * 
  * UART
  *
*/

extern grub_err_t uart_init(u16 port_address, u16 baud_rate);
extern void uart_shutdown(void);
extern grub_err_t uart_write_byte(i8 data);

/*
  * 
  * MULTIBOOT2_TO_BOOT_INFO
  *
*/

#include <kernel/boot_info.h>

extern grub_err_t multiboot2_to_boot_info(u32 magic, uptr ptr, boot_info_t* boot_info);

/*
  * 
  * UART Implemention
  *
*/

static inline void putc(char c)
{
  if(c == '\n')
    uart_write_byte('\r');

  uart_write_byte(c);
}

static inline void puts(const char* str)
{
  while(*str)
  {
    putc(*str++);
  }
}

#endif
