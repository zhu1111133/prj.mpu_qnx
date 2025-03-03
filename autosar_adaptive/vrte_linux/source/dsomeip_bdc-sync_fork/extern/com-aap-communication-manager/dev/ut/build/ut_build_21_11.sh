#!/usr/bin/env bash
set -euxo pipefail
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

source "${SCRIPT_DIR}/../../system_variant_profiles_settings.sh"

usage() {
  echo "Usage: $0 (qnx|linux)"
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

conan install system_variant_profiles/"${SYSTEM_VARIANT_PROFILES_VERSION}"@vrte-ci-prj4/stable --generator deploy
conan install . -u -pr:b=default -pr:h system_variant_profiles/"${VARIANT_ID}"_"${DOMAIN}".quality -o:h ARA_VERSION=ar-21-11
set +u
source activate.sh
set -u
cmake -B./_build -DCMAKE_TOOLCHAIN_FILE=$CONAN_CMAKE_TOOLCHAIN_FILE
cmake --build _build --target UTs
cmake --install _build --component COM_TEST_UT
set +u
source deactivate.sh
set -u
python3 tests/UTs/scripts/ut_setup.py -v "${VARIANT_ID}" -d "${DOMAIN}" -p "${VARIANTDATAPACKAGENAME}" --debug
