#!/bin/sh
set -eu

PROFILE=${1:?PROFILE is required}
case "$PROFILE" in
	*[!a-zA-Z0-9._-]*|'') echo "Invalid PROFILE" >&2; exit 1 ;;
esac

PROFILE_CONFIG="/etc/kamo/profiles/${PROFILE}.conf"
if [ ! -f "$PROFILE_CONFIG" ]; then
	echo "No profile configuration found: $PROFILE_CONFIG" >&2
	exit 1
fi

. "$PROFILE_CONFIG"

: "${TOOLCHAIN_TARGET:?TOOLCHAIN_TARGET is required by profile $PROFILE}"
: "${BINUTILS_VERSION:?BINUTILS_VERSION is required by profile $PROFILE}"
: "${BINUTILS_SHA256:?BINUTILS_SHA256 is required by profile $PROFILE}"
: "${GCC_VERSION:?GCC_VERSION is required by profile $PROFILE}"
: "${GCC_SHA256:?GCC_SHA256 is required by profile $PROFILE}"

case "$TOOLCHAIN_TARGET" in *[!a-zA-Z0-9._+-]*|'') echo "Invalid TOOLCHAIN_TARGET" >&2; exit 1 ;; esac
case "$BINUTILS_VERSION" in *[!0-9.]*|'') echo "Invalid BINUTILS_VERSION" >&2; exit 1 ;; esac
case "$GCC_VERSION" in *[!0-9.]*|'') echo "Invalid GCC_VERSION" >&2; exit 1 ;; esac

for checksum in "$BINUTILS_SHA256" "$GCC_SHA256"; do
	case "$checksum" in *[!0-9a-fA-F]*|'') echo "Invalid SHA-256 checksum" >&2; exit 1 ;; esac
	if [ "${#checksum}" -ne 64 ]; then
		echo "SHA-256 checksums must contain 64 hexadecimal characters" >&2
		exit 1
	fi
done

apt-get update
DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
	bison \
	build-essential \
	ca-certificates \
	curl \
	flex \
	libgmp-dev \
	libmpc-dev \
	libmpfr-dev \
	texinfo \
	xz-utils
rm -rf /var/lib/apt/lists/*

PREFIX=/opt/cross
BUILD_DIR=/tmp/toolchain
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

curl -fsSLo binutils.tar.xz "https://ftp.gnu.org/gnu/binutils/binutils-${BINUTILS_VERSION}.tar.xz"
echo "${BINUTILS_SHA256}  binutils.tar.xz" | sha256sum -c -
tar -xf binutils.tar.xz
mkdir build-binutils
cd build-binutils
"../binutils-${BINUTILS_VERSION}/configure" \
	--target="$TOOLCHAIN_TARGET" \
	--prefix="$PREFIX" \
	--with-sysroot \
	--disable-nls \
	--disable-werror \
	--enable-default-execstack=no
make -j2
make install

PATH="$PREFIX/bin:$PATH"
export PATH
command -v "${TOOLCHAIN_TARGET}-as" >/dev/null

cd "$BUILD_DIR"
curl -fsSLo gcc.tar.xz "https://ftp.gnu.org/gnu/gcc/gcc-${GCC_VERSION}/gcc-${GCC_VERSION}.tar.xz"
echo "${GCC_SHA256}  gcc.tar.xz" | sha256sum -c -
tar -xf gcc.tar.xz
mkdir build-gcc
cd build-gcc
"../gcc-${GCC_VERSION}/configure" \
	--target="$TOOLCHAIN_TARGET" \
	--prefix="$PREFIX" \
	--disable-nls \
	--enable-languages=c,c++ \
	--without-headers \
	--enable-initfini-array \
	--disable-hosted-libstdcxx
make -j2 all-gcc
make -j2 all-target-libgcc
make -j2 all-target-libstdc++-v3
make install-gcc
make install-target-libgcc
make install-target-libstdc++-v3
"$PREFIX/bin/${TOOLCHAIN_TARGET}-gcc" --version
rm -rf "$BUILD_DIR"
