#!/bin/sh
set -eu

: "${PROFILE:?PROFILE is required}"
case "$PROFILE" in
	*[!a-zA-Z0-9._-]*|'') echo "Invalid PROFILE" >&2; exit 1 ;;
esac

PROFILE_CONFIG="/etc/kamo/profiles/${PROFILE}.conf"
if [ ! -f "$PROFILE_CONFIG" ]; then
	echo "No profile configuration found: $PROFILE_CONFIG" >&2
	exit 1
fi

. "$PROFILE_CONFIG"
: "${ARCH:?ARCH is required by profile $PROFILE}"
: "${KERNEL_BOOTLOADER:?KERNEL_BOOTLOADER is required by profile $PROFILE}"
: "${TOOLCHAIN_TARGET:?TOOLCHAIN_TARGET is required by profile $PROFILE}"

CROSS_COMPILE="${TOOLCHAIN_TARGET}-"
export PROFILE ARCH KERNEL_BOOTLOADER TOOLCHAIN_TARGET CROSS_COMPILE

exec "$@"
