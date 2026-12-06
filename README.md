# KaMo

KaMo is an kernel and operating system built from scratch.

This repository contains the source code and development files for KaMo.

## Building

The recommended build method uses Docker, so you do not need to install the
cross-compiler or GRUB build tools on your host. The default profile is
`x86-grub`. Install Docker, then run these commands from the repository root:

```sh
make PROFILE=x86-grub docker-package
```

`docker-package` builds the image if needed, compiles the kernel and bootloader,
and creates the bootable ISO at `out/x86/grub/kamo.iso`.

To build just the container image, run `make PROFILE=x86-grub docker-build`.
Build profiles are defined in `config/profiles/`; existing architecture
settings remain in `config/arch/`, and bootloader sources remain in
`boot/<arch>/<bootloader>/`.

To open a shell in the build container, run:

```sh
make PROFILE=x86-grub docker-shell
```

For a native build, install the required i686 cross-compilation and GRUB tools,
then run:

```sh
make PROFILE=x86-grub package
```

The generated build files are in `out/`. Remove them with `make clean`.

## Repository Structure

- **kernel/**: Kernel source code.
- **boot/**: Bootloader compliance/entry source code.
- **config/**: Project building configurations.
- **build/**: Project building scripts.
