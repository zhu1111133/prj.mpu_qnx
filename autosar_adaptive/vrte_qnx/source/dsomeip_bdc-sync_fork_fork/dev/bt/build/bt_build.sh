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

rm -f .build_info && echo > .build_info
export VARIANT_ID
echo "export VARIANT_ID=\"${VARIANT_ID}\"" >> .build_info
export DOMAIN
echo "export DOMAIN=\"${DOMAIN}\"" >> .build_info
export VARIANTDATAPACKAGENAME="system_variant_profiles"
echo "export VARIANTDATAPACKAGENAME=\"${VARIANTDATAPACKAGENAME}\"" >> .build_info

# If one arg given, do conan install, if second given skip conan install and lib build.
if [ $# -eq 1 ]; then
  # this lock implementation is for local usage only
  # system variants is not included in the lock at this point
  conan install -u system_variant_profiles/"${SYSTEM_VARIANT_PROFILES_VERSION}" --generator deploy
  # create and export com-someip package to local cache
  ./dev/lib/lib_build.sh

  LOCK_FILE=locks/bt/${VAR}/conan.lock #ex: locks/bt/linux/conan.lock
  echo "Trying to use lockfile: ${LOCK_FILE}"
  if test -f "$LOCK_FILE"; then
    echo "Using lockfile ${LOCK_FILE} for download"
    conan install tests/COMMON_BT/ --lockfile="$LOCK_FILE"
  else
    echo "Failed to use lockfile.. Downloading latest packages instead"
    conan install tests/COMMON_BT/ -u -pr:b=default -pr:h system_variant_profiles/"${VARIANT_ID}"_"${DOMAIN}".quality
  fi
fi # one arg given

printf "\nsource .build_info\n" >> activate.sh
echo "source \"${SCRIPT_DIR}\"/container_settings.sh" >> activate.sh
echo "set +eux" >> activate.sh
set +e
conan build tests/COMMON_BT/
set -e
"${SCRIPT_DIR}"/bt_install_scapy_image.sh
