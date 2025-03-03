#!/usr/bin/env bash
set -euxo pipefail

LOCK_FILE=locks/binary/${VAR}/conan.lock #ex: locks/binary/linux/conan.lock
echo "Trying to use lockfile: ${LOCK_FILE}"
if test -f "$LOCK_FILE"; then
  echo "Using lockfile ${LOCK_FILE} for download"
  conan install . --lockfile="$LOCK_FILE"
else
  echo "Failed to use lockfile.. Downloading latest packages instead"
  conan install . -u -pr:b=default -pr:h system_variant_profiles/"${VARIANT_ID}"_"${DOMAIN}".quality
fi
conan build .
conan export-pkg . com-someip/current@pipeline/build -f