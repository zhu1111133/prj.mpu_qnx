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

conan install -u system_variant_profiles/"${SYSTEM_VARIANT_PROFILES_VERSION}"@vrte-ci-prj10/stable --generator deploy
conan install . -u -pr:b=default -pr:h system_variant_profiles/"${VARIANT_ID}"_"${DOMAIN}".quality -o:h ARA_VERSION=ar-21-11
conan build .
set +u
export PYTHONPATH=$PYTHONPATH:`pwd`
set -u
python3 tests/COMMON_BT/scripts/bt_setup.py -p system_variant_profiles -d "${DOMAIN}" -v "${VARIANT_ID}" 
"${SCRIPT_DIR}"/bt_install_scapy_image.sh
