# KaMo

KaMo is an kernel and operating system built from scratch.

This repository contains the source code and development files for KaMo.

## Building

The recommended build method uses Docker, so you do not need to install the
cross-compiler or GRUB build tools on your host. The default profile is
`x86-grub`. Install Docker, then run these commands from the repository root:

```sh
make PROFILE=x86-grub docker-toolchain
make PROFILE=x86-grub docker-package
```

`docker-toolchain` builds the profile's Docker image, installing a bare-metal
`i686-elf` cross-toolchain from pinned GNU Binutils and GCC releases into that
image. This leaves your host unchanged. The first build takes longer, but Docker
caches the toolchain layer. The profile contains the required target, versions,
and SHA-256 checksums; missing or malformed build arguments make the image build
fail. `docker-install-toolchain` is an alias.

`docker-package` uses that image to compile the kernel and bootloader and create
the bootable ISO at `out/x86/grub/kamo.iso`. It also builds the image first if
needed, so you can run it directly.

`make PROFILE=x86-grub docker-build` is an alias for building the toolchain image.
Profiles live in `config/profiles/` as shared `.conf` files read by both Make
and Docker. Docker setup helpers are in `docker/`; the root `Dockerfile` only
assembles the stages. Architecture settings remain in `config/arch/`, and
bootloader sources remain in `boot/<arch>/<bootloader>/`.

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
