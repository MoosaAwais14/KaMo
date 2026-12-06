#include "grub.h"

#include <compiler/attributes.h>
#include <kernel/start_kernel.h>
#include <string.h>
#include <asm/cpu.h>
#include <asm/paging.h>

static void print_int32(i32 value);
static void print_hex64(u64 value);

static void fail(const char* file, int line, const char* msg);

static grub_err_t check_cpu_support(void);
static void create_page_directory(void);
static void enable_paging(void);

static boot_info_t grub2_boot_info = { 0 };
static page_directory_t grub2_page_directory = { 0 };

#define FAIL(msg) \
  fail(__FILE__, __LINE__, msg)

__noreturn void grub2_start32(u32 magic, u32 ptr)
{
  x86_cpu_cli();

  grub_err_t err;

  if((err = multiboot2_to_boot_info(magic, ptr, &grub2_boot_info)) != GRUB_OK)
    FAIL("multiboot2_to_boot_info");

  err = uart_init(0x3F8, 9600);
  puts("\nBooted to i386/grub\n\n");
  puts("UART Enabled (io:0x3F8 baud:9600)\n");

  if((err = check_cpu_support()) != GRUB_OK)
    FAIL("check_cpu_support");

  {
    puts("Memory map:\n");

    for (u16 i = 0; i < grub2_boot_info.memory_map.count; i++) {
        const boot_info_memory_map_entry_t *entry = &grub2_boot_info.memory_map.map[i];

        puts("  [");
        print_hex64(entry->phys_range.start);

        puts(" - ");
        print_hex64(entry->phys_range.end);

        puts("] ");

        if (entry->type == BOOT_INFO_MEMORY_TYPE_USABLE)
            puts("USABLE\n");
        else
            puts("UNUSABLE\n");
    }
  }

  create_page_directory();
  puts("Created page_directory\n");

  enable_paging();
  puts("Enabled paging\n");

  {
    extern char __stack_bottom[], __stack_top[];
    __asm__ volatile (
        "movl %0, %%esp\n\t"
        "xorl %%ebp, %%ebp\n\t"
        :
        : "r" (__stack_top)
        : "memory"
    );
  }
  puts("Kernel stack region is now active\n");

  puts("Copying boot_info to kernel\n");
  memcpy(&kernel_boot_info, &grub2_boot_info, sizeof(boot_info_t));

  puts("\nReady to go to kernel\n\n");

  puts("UART Shut down\n\n");
  uart_shutdown();

  start_kernel();
}

static grub_err_t check_cpu_support(void)
{
  if(!x86_cpu_pse_support())
  {
    puts("CPU does not support PSE\n");
    return GRUB_ERR_GENERIC;
  }

  puts("CPU passed checks\n");
  return GRUB_OK;
}

static void create_page_directory(void)
{
  extern char PAGE_OFFSET[];
  uptr page_offset = (uptr)PAGE_OFFSET;
  usize page_offset_idx = page_offset >> 22u;

  memset(&grub2_page_directory, 0, sizeof(grub2_page_directory));

  usize i;

  for(i = 0; i < page_offset_idx; i++)
  {
    u32 pa = (u32)(i << 22);

    grub2_page_directory.entries[i].ps1.present = 1;
    grub2_page_directory.entries[i].ps1.page_size = 1;
    grub2_page_directory.entries[i].ps1.rw = 1;

    grub2_page_directory.entries[i].value |= pa;
  }

  for(i = page_offset_idx; i < PAGE_DIRECTORY_ENTRIES; i++)
  {
    u32 pa = (u32)((i - page_offset_idx) << 22);

    grub2_page_directory.entries[i].ps1.present = 1;
    grub2_page_directory.entries[i].ps1.page_size = 1;
    grub2_page_directory.entries[i].ps1.rw = 1;

    grub2_page_directory.entries[i].value |= pa;
  }
}

static void enable_paging(void)
{
  u32 cr4 = x86_cpu_read_cr4();
  cr4 |= (1 << 4);
  x86_cpu_write_cr4(cr4);

  u32 page_directory = (u32)&grub2_page_directory;
  x86_cpu_write_cr3(page_directory);

  u32 cr0 = x86_cpu_read_cr0();
  cr0 |= (1 << 31);
  x86_cpu_write_cr0(cr0);
}

static void fail(const char* file, int line, const char* msg)
{
  puts("\nFailed\n\nFile:");
  puts(file);
  puts("\nLine:");
  print_int32(line);
  puts("\n\n");
  puts(msg);

  for(;;)
    x86_cpu_halt();
}

static void print_int32(i32 value)
{
  char buf[12];
  int i = 11;
  i32 n;

  buf[i] = '\0';

  if (value < 0) n = (i32)(-(value + 1)) + 1;
  else n = (i32)value;

  do 
  {
    buf[--i] = '0' + (n % 10);
    n /= 10;
  } while (n > 0);

  if (value < 0) buf[--i] = '-';

  puts(&buf[i]);
}

static void print_hex64(u64 value)
{
  char buf[17];
  const char *hex = "0123456789abcdef";

  buf[16] = '\0';

  for (int i = 15; i >= 0; i--) 
  {
    buf[i] = hex[value & 0xF];
    value >>= 4;
  }

  puts(buf);
}

__boot grub_multiboot_header_t multiboot2_header = {
  .header = GRUB_MULTIBOOT_HEADER(0, sizeof(multiboot2_header)),
  .tags_raw = {
    GRUB_MULTIBOOT_HEADER_TAG(0, 0, 8)
  }
};
