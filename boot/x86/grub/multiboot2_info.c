#include "grub.h"
#include <string.h>

grub_err_t multiboot2_to_boot_info(u32 magic, uptr ptr, boot_info_t* boot_info)
{
  if(!boot_info || !ptr)
    return GRUB_ERR_BAD_ARGS;

  memset(boot_info, 0, sizeof(boot_info_t));

  if(MULTIBOOT2_BOOTLOADER_MAGIC != magic)
    return GRUB_ERR_BAD_MAGIC;

  void* mb2 = (void*)(uptr)ptr;

  struct multiboot_tag* tag;                                                                                      
  for(tag = (void*)((uptr)ptr + 0x08); tag->type != MULTIBOOT_TAG_TYPE_END; tag = (void*)((((uptr)tag + tag->size) + (MULTIBOOT_TAG_ALIGN - 1)) & ~(MULTIBOOT_TAG_ALIGN - 1)))
  {
    if (tag->size == 0)
      break;

    switch(tag->type)
    {
      case MULTIBOOT_TAG_TYPE_CMDLINE:
        {
          struct multiboot_tag_string* cmdline = (void*)tag;

          if(strlen(cmdline->string) > BOOT_INFO_CMDLINE_MAX)
            return GRUB_ERR_CMDLINE_MAXED;

          strcpy(boot_info->cmdline, cmdline->string);

          break;
        }

      case MULTIBOOT_TAG_TYPE_MMAP:
        {
          struct multiboot_tag_mmap* mmap = (void*)tag;

          for(multiboot_memory_map_t* entry = mmap->entries; (uptr)entry < (uptr)mmap + mmap->size; entry = (void*)((uptr)entry + mmap->entry_size))
          {
            if(boot_info->memory_map.count >= BOOT_INFO_MEMORY_MAP_COUNT_MAX)
            {
              return GRUB_ERR_MMAP_MAXED;
            }

            u64 address = entry->addr;
            u64 length = entry->len;

            if (length == 0 || address > UINTPTR_MAX)
              continue;

            u64 addressable_length = (u64)UINTPTR_MAX - address + 1;
            if (length > addressable_length)
              length = addressable_length;

            boot_info_memory_map_entry_t* e = &boot_info->memory_map.map[boot_info->memory_map.count++];
            e->phys_range.start = address;
            e->phys_range.end = (address + length) - 1;

            if(entry->type == MULTIBOOT_MEMORY_AVAILABLE)
            {
              e->type = BOOT_INFO_MEMORY_TYPE_USABLE;
            }
            else if(entry->type == MULTIBOOT_MEMORY_RESERVED)
            {
              e->type = BOOT_INFO_MEMORY_TYPE_RESERVED;
            }
            else
            {
              e->type = BOOT_INFO_MEMORY_TYPE_UNKOWN;
            }
          }

          break;
        }

      case MULTIBOOT_TAG_TYPE_FRAMEBUFFER:
        {
          struct multiboot_tag_framebuffer* fb = (void*)tag;

          boot_info->framebuffer.type = BOOT_INFO_FRAMEBUFFER_TYPE_NONE;

          if(fb->common.framebuffer_addr >= UINTPTR_MAX)
            continue;

          if(fb->common.framebuffer_type == MULTIBOOT_FRAMEBUFFER_TYPE_RGB)
          {
            boot_info->framebuffer.type = BOOT_INFO_FRAMEBUFFER_TYPE_GRAPHICS;

            boot_info->framebuffer.framebuffer_addr = fb->common.framebuffer_addr;
            boot_info->framebuffer.width            = fb->common.framebuffer_width;
            boot_info->framebuffer.height           = fb->common.framebuffer_height;
            boot_info->framebuffer.pitch            = fb->common.framebuffer_pitch;
            boot_info->framebuffer.bpp              = fb->common.framebuffer_bpp;

            boot_info->framebuffer.rgb.red_field_pos    = fb->framebuffer_red_field_position;
            boot_info->framebuffer.rgb.red_mask_size    = fb->framebuffer_red_mask_size;
            boot_info->framebuffer.rgb.green_field_pos  = fb->framebuffer_green_field_position;
            boot_info->framebuffer.rgb.green_mask_size  = fb->framebuffer_green_mask_size;
            boot_info->framebuffer.rgb.blue_field_pos   = fb->framebuffer_blue_field_position;
            boot_info->framebuffer.rgb.blue_mask_size   = fb->framebuffer_blue_mask_size;
          }
          else if(fb->common.framebuffer_type == MULTIBOOT_FRAMEBUFFER_TYPE_EGA_TEXT)
          {
            boot_info->framebuffer.type = BOOT_INFO_FRAMEBUFFER_TYPE_TEXT;

            boot_info->framebuffer.framebuffer_addr = fb->common.framebuffer_addr;
            boot_info->framebuffer.width  = fb->common.framebuffer_width;
            boot_info->framebuffer.height = fb->common.framebuffer_height;
            boot_info->framebuffer.pitch  = fb->common.framebuffer_pitch;
            boot_info->framebuffer.bpp = sizeof(u16) * 8; 
          }

          break;
        }

      case MULTIBOOT_TAG_TYPE_ACPI_OLD:
        {
          struct multiboot_tag_old_acpi* acpi = (void*)tag;
          boot_info->firmware.acpi_rsdp = (u64)acpi->rsdp;
          break;
        }
      case MULTIBOOT_TAG_TYPE_ACPI_NEW:
        {
          struct multiboot_tag_new_acpi* acpi = (void*)tag;
          boot_info->firmware.acpi_rsdp = (u64)acpi->rsdp;
          break;
        }
    }
  }

  return GRUB_OK;
}
