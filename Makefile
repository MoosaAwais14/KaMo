ifeq ($(strip $(MAKECMDGOALS)),clean)
else
include config.mk
endif

export PROFILE
export ARCH
export KERNEL_BOOTLOADER
export TOOLCHAIN_TARGET
export CC
export LD
export OBJCOPY
export OBJDUMP

export COMMON_FLAGS
export CFLAGS
export ASFLAGS
export LDFLAGS

PROJECT_DIR := $(CURDIR)
export PROJECT_DIR

PROJECT_OUT := $(PROJECT_DIR)/out/$(ARCH)/$(KERNEL_BOOTLOADER)
export PROJECT_OUT

DOCKER ?= docker
DOCKER_IMAGE ?= kamo:latest
DOCKER_USER ?= $(shell id -u):$(shell id -g)
DOCKER_CROSS_COMPILE ?= $(TOOLCHAIN_TARGET)-

.PHONY: all kamo boot kernel build package clean compile_commands docker docker-build docker-toolchain docker-install-toolchain docker-package docker-shell

all: boot kernel build

kamo: all

build: boot kernel
	$(MAKE) -C build

boot:
	$(MAKE) -C boot

kernel:
	$(MAKE) -C kernel

package: boot kernel
	$(MAKE) -C build package

compile_commands:
	$(MAKE) -C boot compile_commands
	$(MAKE) -C kernel compile_commands

docker: docker-build

docker-build: docker-toolchain

docker-toolchain:
	$(DOCKER) build \
		--build-arg "PROFILE=$(PROFILE)" \
		--tag $(DOCKER_IMAGE) .

docker-install-toolchain: docker-toolchain

docker-package: docker-toolchain
	$(DOCKER) run --rm \
		--user "$(DOCKER_USER)" \
		-e PROFILE="$(PROFILE)" \
		-e ARCH="$(ARCH)" \
		-e KERNEL_BOOTLOADER="$(KERNEL_BOOTLOADER)" \
		-v "$(PROJECT_DIR):/src" \
		-w /src \
		$(DOCKER_IMAGE) \
		make package PROFILE="$(PROFILE)" ARCH="$(ARCH)" KERNEL_BOOTLOADER="$(KERNEL_BOOTLOADER)" CROSS_COMPILE="$(DOCKER_CROSS_COMPILE)"

docker-shell: docker-build
	$(DOCKER) run --rm -it \
		--user "$(DOCKER_USER)" \
		-e PROFILE="$(PROFILE)" \
		-e ARCH="$(ARCH)" \
		-e KERNEL_BOOTLOADER="$(KERNEL_BOOTLOADER)" \
		-e CROSS_COMPILE="$(DOCKER_CROSS_COMPILE)" \
		-v "$(PROJECT_DIR):/src" \
		-w /src \
		$(DOCKER_IMAGE) \
		/bin/bash

clean:
	rm -rf $(PROJECT_DIR)/out
