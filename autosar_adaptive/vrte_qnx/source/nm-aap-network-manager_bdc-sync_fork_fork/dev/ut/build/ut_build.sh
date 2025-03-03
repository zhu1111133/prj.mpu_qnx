#!/usr/bin/env bash
set -euo pipefail
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

source "${SCRIPT_DIR}/../../system_variant_profiles_settings.sh"
ENABLE_COV="docov"

usage() {
  echo "Usage: $0 (qnx|linux|clean|none) [${ENABLE_COV}]"
  exit 1
}
if [ $# -ge 1 ];then
  VAR=$1
  if [ "${VAR}" = "qnx" ];then
    DOMAIN=VRTEonQNX
    VARIANT_ID=prp_class1_qnx_qemu_x86
  elif [ "${VAR}" = "linux" ];then
    DOMAIN=VRTEonLinux
    VARIANT_ID=prp_class1_linux_qemu_x86
  elif [ "${VAR}" = "clean" ];then
    echo "remove _bin _build _ut*"
    rm -fr _bin _build _ut*
    exit 1
  else
    echo "Unsupported build variant: $VAR"
    usage
    exit 1
  fi # VAR

  COV="OFF"
  if [ $# -eq 2 ]
  then
    if [ "$2" == "${ENABLE_COV}" ]
    then
      COV="ON"
    else
      usage
    fi
  fi

  rm -f .build_info && echo > .build_info
  export VARIANT_ID
  echo "export VARIANT_ID=\"${VARIANT_ID}\"" >> .build_info
  export DOMAIN
  echo "export DOMAIN=\"${DOMAIN}\"" >> .build_info
  export VARIANTDATAPACKAGENAME="_sys_variants"
  echo "export VARIANTDATAPACKAGENAME=\"${VARIANTDATAPACKAGENAME}\"" >> .build_info
  export NM_BUILD_TARGET="VRTE_UT"
  echo "export NM_BUILD_TARGET=\"${NM_BUILD_TARGET}\"" >> .build_info

  conan install -u system_variant_profiles/"${SYSTEM_VARIANT_PROFILES_VERSION}"@vrte-ci/stable
  conan install conanfile-ut.py -u -pr:b=default -pr:h "${VARIANTDATAPACKAGENAME}"/"${VARIANT_ID}"_"${DOMAIN}".quality -o:h coverage="${COV}"
  set +e
else
  if [ -f ".build_info" ];then
    source .build_info
  else
    echo "The following command must be done once."
    usage
    exit 1
  fi # VAR
fi

conan build conanfile-ut.py
python3 -u tests/VRTE_UT/scripts/ut_setup.py -p "${VARIANTDATAPACKAGENAME}" -d "${DOMAIN}" -v "${VARIANT_ID}"
