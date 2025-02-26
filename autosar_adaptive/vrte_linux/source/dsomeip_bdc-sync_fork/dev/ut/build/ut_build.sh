#!/usr/bin/env bash
set -euxo pipefail
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

source "${SCRIPT_DIR}/../../system_variant_profiles_settings.sh"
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

COV="ON"
if [ $# -eq 2 ]
then
  if [ "$2" == "${DISABLE_COV}" ]
  then
    COV="OFF"
  else
    usage
  fi
fi

export VARIANT_ID
export DOMAIN
export VARIANTDATAPACKAGENAME="system_variant_profiles"

conan install system_variant_profiles/"${SYSTEM_VARIANT_PROFILES_VERSION}"@vrte-ci-prj4/stable --generator deploy
conan install tests/VRTE_UT -u -g txt -g virtualenv -pr:b=default -pr:h system_variant_profiles/"${VARIANT_ID}"_"${DOMAIN}".quality -o:h coverage="${COV}"
set +u
source activate.sh
set -u
conan build tests/VRTE_UT
