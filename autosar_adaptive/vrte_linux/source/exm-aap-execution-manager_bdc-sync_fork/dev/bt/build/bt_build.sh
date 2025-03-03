#!/usr/bin/env bash
set -euxo pipefail

SYSTEM_VARIANT_PROFILES=$(conan search "system_variant_profiles" -r=all | grep "stable" | tail -1)

echo $SYSTEM_VARIANT_PROFILES has been installed!

if [ $# -ne 1 ]
then
  echo "Usage: $0 (qnx|linux)"
  exit 1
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

export SYSTEM_VARIANT_PROFILES
export VARIANT_ID
export DOMAIN
export CMAKE_EXPORT_COMPILE_COMMANDS=1

conan install ${SYSTEM_VARIANT_PROFILES} --generator deploy
# conan install conanfile-daemon.py -u -pr:b=default -pr:h system_variant_profiles/"${VARIANT_ID}"_"${DOMAIN}".quality
# conan build conanfile-daemon.py

conan install conanfile-binarytest.py -u -pr:b=default -pr:h system_variant_profiles/"${VARIANT_ID}"_"${DOMAIN}".quality
conan build conanfile-binarytest.py
python3 tests/VRTE_QT/scripts/bt_setup.py -p system_variant_profiles -d "${DOMAIN}" -v "${VARIANT_ID}"