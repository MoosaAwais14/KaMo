#ifndef _KERNEL_BOOT_INFO_H
#define _KERNEL_BOOT_INFO_H

#include <kernel/range.h>

typedef struct boot_info_memory_map_entry_s {
  range_t phys_range;
#define BOOT_INFO_MEMORY_TYPE_UNKOWN   0
#define BOOT_INFO_MEMORY_TYPE_USABLE   1
#define BOOT_INFO_MEMORY_TYPE_RESERVED 2
  u8 type;
} boot_info_memory_map_entry_t;

typedef struct boot_info_memory_map_s {
#define BOOT_INFO_MEMORY_MAP_COUNT_MAX 256
  u16 count;
  boot_info_memory_map_entry_t map[BOOT_INFO_MEMORY_MAP_COUNT_MAX];
} boot_info_memory_map_t;

typedef struct boot_info_framebuffer_s {
#define BOOT_INFO_FRAMEBUFFER_TYPE_NONE     0
#define BOOT_INFO_FRAMEBUFFER_TYPE_TEXT     1
#define BOOT_INFO_FRAMEBUFFER_TYPE_GRAPHICS 2
    u8 type;

    u16 width;
    u16 height;
    u32 pitch;
    u8 bpp;

    phys_addr_t framebuffer_addr;

    struct {
        u8 red_mask_size;
        u8 red_field_pos;
        u8 green_mask_size;
        u8 green_field_pos;
        u8 blue_mask_size;
        u8 blue_field_pos;
    } rgb;
} boot_info_framebuffer_t;

typedef struct boot_info_firmwares {
    phys_addr_t acpi_rsdp;
} boot_info_firmware_t;

typedef struct boot_info_s {
#define BOOT_INFO_CMDLINE_MAX 256
  char cmdline[BOOT_INFO_CMDLINE_MAX];

  boot_info_memory_map_t memory_map;

  boot_info_framebuffer_t framebuffer;
  
  boot_info_firmware_t firmware;
} boot_info_t;

#endif
