# KaMo

KaMo is an kernel and operating system built from scratch.

This repository contains the source code and development files for KaMo.

## Building

The recommended build method uses Docker, so you do not need to install the
cross-compiler or GRUB build tools on your host. The default profile is
`x86-grub`. Install Docker, then run these commands from the repository root:

```sh
make PROFILE=x86-grub docker-toolchain
```

To build in the container, run:

```sh
make PROFILE=x86-grub docker-package
```

To open a shell in the build container, run:

```sh
make PROFILE=x86-grub docker-shell
```

For a native build, install an `i686-elf` cross-toolchain and the GRUB build
tools, then run:

```sh
make PROFILE=x86-grub package
```

The generated build files are in `out/`. Remove them with `make clean`.

## Repository Structure

- **kernel/**: Kernel source code.
- **boot/**: Bootloader compliance/entry source code.
- **config/**: Project building configurations.
- **build/**: Project building scripts.
