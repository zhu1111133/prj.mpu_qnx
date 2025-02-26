#!/usr/bin/env bash
set -euxo pipefail
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

source "${SCRIPT_DIR}/../system_variant_profiles_settings.sh"

usage() {
  echo "Usage: $0 (qnx|linux)"
  exit 1
}

if [ $# -lt 1 ]
then
  usage
fi

export VAR=$1
if [ "${VAR}" = "qnx" ]
then
  DOMAIN=VRTEonQNX
  VARIANT_ID=prp_class1_qnx_qemu_x86
elif [ "${VAR}" = "linux" ]
then
  DOMAIN=VRTEonLinux
  VARIANT_ID=prp_class1_linux_qemu_x86_dunfell
else
  echo "Unsupported build variant: $VAR"
fi # VAR

export VARIANT_ID
export DOMAIN
export VARIANTDATAPACKAGENAME="system_variant_profiles"

# this lock implementation is for local usage only
# system variants is not included in the lock at this point
conan install -u system_variant_profiles/"${SYSTEM_VARIANT_PROFILES_VERSION}" --generator deploy
# create and export com-someip package to local cache
./dev/lib/lib_build.sh
