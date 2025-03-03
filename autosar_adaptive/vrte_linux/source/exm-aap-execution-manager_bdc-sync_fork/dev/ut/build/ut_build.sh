#!/usr/bin/env bash
set -euxo pipefail
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
SYSTEM_VARIANT_PROFILES_VERSION="$(conan search "system_variant_profiles" -r=all | grep "stable" | tail -1)
"
DISABLE_COV="nocov"

usage() {
  echo "Usage: $0 (qnx|linux) [${DISABLE_COV}]"
  exit 1
}

if [ $# -lt 1 ]
then
  usage
fi

VAR=$1
if [ "${VAR}" = "qnx" ]
then
  DOMAIN=VRTEonQNX
  VARIANT_ID=prp_class1_qnx_qemu_x86
elif [ "${VAR}" = "linux" ]
then
  DOMAIN=VRTEonLinux
  VARIANT_ID=prp_class1_linux_qemu_x86
else
  echo "Unsupported build variant: $VAR"
fi # VAR

export VARIANT_ID
export DOMAIN
export VARIANTDATAPACKAGENAME="system_variant_profiles"
export CMAKE_EXPORT_COMPILE_COMMANDS=1

conan install ${SYSTEM_VARIANT_PROFILES_VERSION} --generator deploy
conan install ./conanfile-unittest.py -u -g txt -g virtualenv -pr:b=default -pr:h system_variant_profiles/"${VARIANT_ID}"_"${DOMAIN}".quality
conan build ./conanfile-unittest.py