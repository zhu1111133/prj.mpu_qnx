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

rm -f .build_info && echo > .build_info
export VARIANT_ID
echo "export VARIANT_ID=\"${VARIANT_ID}\"" >> .build_info
export DOMAIN
echo "export DOMAIN=\"${DOMAIN}\"" >> .build_info
export VARIANTDATAPACKAGENAME="system_variant_profiles"
echo "export VARIANTDATAPACKAGENAME=\"${VARIANTDATAPACKAGENAME}\"" >> .build_info

conan install -u system_variant_profiles/"${SYSTEM_VARIANT_PROFILES_VERSION}"@vrte-ci-prj4/stable --generator deploy
conan install tests/COMMON_BT/ -u -pr:b=default -pr:h system_variant_profiles/"${VARIANT_ID}"_"${DOMAIN}".quality
printf "\nsource .build_info\n" >> activate.sh
echo "source \"${SCRIPT_DIR}\"/container_settings.sh" >> activate.sh
set +e
conan build tests/COMMON_BT/
set -e
"${SCRIPT_DIR}"/bt_test_image.sh
