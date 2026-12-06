PROJECT_ROOT := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))

PROFILE ?= x86-grub
PROFILE_CONFIG := $(PROJECT_ROOT)config/profiles/$(PROFILE).conf
ifeq ($(wildcard $(PROFILE_CONFIG)),)
$(error Unsupported PROFILE '$(PROFILE)': expected configuration at $(PROFILE_CONFIG))
endif
include $(PROFILE_CONFIG)

ifndef TOOLCHAIN_TARGET
$(error PROFILE '$(PROFILE)' must define TOOLCHAIN_TARGET)
endif
ifndef BINUTILS_VERSION
$(error PROFILE '$(PROFILE)' must define BINUTILS_VERSION)
endif
ifndef BINUTILS_SHA256
$(error PROFILE '$(PROFILE)' must define BINUTILS_SHA256)
endif
ifndef GCC_VERSION
$(error PROFILE '$(PROFILE)' must define GCC_VERSION)
endif
ifndef GCC_SHA256
$(error PROFILE '$(PROFILE)' must define GCC_SHA256)
endif

ifndef ARCH
$(error ARCH is required. Select PROFILE=<profile> or set ARCH=<architecture>)
endif

ARCH_CONFIG := $(PROJECT_ROOT)config/arch/$(ARCH).mk
ifeq ($(wildcard $(ARCH_CONFIG)),)
$(error Unsupported ARCH '$(ARCH)': expected configuration at $(ARCH_CONFIG))
endif
include $(ARCH_CONFIG)

ifeq ($(origin CROSS_COMPILE),undefined)
$(error $(ARCH_CONFIG) must define CROSS_COMPILE; use an empty value for host tools)
endif

ifndef KERNEL_BOOTLOADER
$(error KERNEL_BOOTLOADER is required. Select PROFILE=<profile> or set KERNEL_BOOTLOADER=<bootloader>)
endif

BOOTLOADER_MAKEFILE := $(PROJECT_ROOT)boot/$(ARCH)/$(KERNEL_BOOTLOADER)/Makefile
ifeq ($(wildcard $(BOOTLOADER_MAKEFILE)),)
$(error Unsupported KERNEL_BOOTLOADER '$(KERNEL_BOOTLOADER)' for ARCH '$(ARCH)')
endif

CC := $(CROSS_COMPILE)gcc
LD := $(CROSS_COMPILE)ld
OBJCOPY := $(CROSS_COMPILE)objcopy
OBJDUMP := $(CROSS_COMPILE)objdump

COMMON_FLAGS := 				\
	-ffreestanding 				\
	-fno-stack-protector 	\
	-fno-pie 							\
	-O2										\
	$(ARCH_FLAGS)

CFLAGS := $(COMMON_FLAGS) -std=gnu11
ASFLAGS := $(COMMON_FLAGS)

LDFLAGS := 	\
	-nostdlib \
	-static
