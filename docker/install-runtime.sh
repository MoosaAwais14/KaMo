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
: "${RUNTIME_PACKAGES:?RUNTIME_PACKAGES is required by profile $PROFILE}"

set -f
set -- $RUNTIME_PACKAGES
set +f

apt-get update
DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends "$@"
rm -rf /var/lib/apt/lists/*
