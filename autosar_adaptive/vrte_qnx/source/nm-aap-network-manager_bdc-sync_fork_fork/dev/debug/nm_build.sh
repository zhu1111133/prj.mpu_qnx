#!/usr/bin/env bash
set -euo pipefail
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

source "${SCRIPT_DIR}/../system_variant_profiles_settings.sh"

usage() {
  echo "Usage: $0 (qnx|linux|none)"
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
  else
    echo "Unsupported build variant: $VAR"
    usage
    exit 1
  fi # VAR

  echo "remove _bin _build"
  rm -fr _bin _build

  rm -f .build_info && echo > .build_info
  export VARIANT_ID
  echo "export VARIANT_ID=\"${VARIANT_ID}\"" >> .build_info
  export DOMAIN
  echo "export DOMAIN=\"${DOMAIN}\"" >> .build_info
  export VARIANTDATAPACKAGENAME="_sys_variants"
  echo "export VARIANTDATAPACKAGENAME=\"${VARIANTDATAPACKAGENAME}\"" >> .build_info
  export NM_BUILD_TARGET="RB_NM"
  echo "export NM_BUILD_TARGET=\"${NM_BUILD_TARGET}\"" >> .build_info

  conan install -u system_variant_profiles/"${SYSTEM_VARIANT_PROFILES_VERSION}"@vrte-ci/stable
  conan install ./ -u -pr:b=default -pr:h _sys_variants/"${VARIANT_ID}"_"${DOMAIN}".quality
  set +e
else
  if [ -f ".build_info" ];then
    source .build_info
    echo "remove _bin _build"
    rm -fr _bin _build
  else
    echo "The following command must be done once."
    usage
    exit 1
  fi # VAR
fi

conan build conanfile-nm-network-manager.py
cp -r _bin _bin_sw
