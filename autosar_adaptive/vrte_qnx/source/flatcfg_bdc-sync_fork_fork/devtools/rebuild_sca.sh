#!/bin/bash
set -e

export AI_LICENSE="rb-lic-astree.de.bosch.com@42424"
export AI_LICENSE_TLS="rb-lic-astree.de.bosch.com@42426"

RED_COLOUR='\033[0;31m' # Red colour for echo
YELLOW_COLOUR='\033[1;33m' # Yellow colour for echo
NO_COLOUR='\033[0m' # Colour reset for echo

Help()
{
   # Display Help
   echo "Create the SC reports."
   echo
   echo "Syntax: rebuildSca [-h|b] target"
   echo "options:"
   echo "-h     Print this Help."
   echo "-b     Rebuild binary (required to generate compile_commands.json)."
   echo
   echo "target     Target to build for, qnx or linux."
   echo
}

build=false
# Get the options
while getopts ":h:b" option; do
   case $option in
      h) # display Help
         Help
         exit;;
      b) # build
         build=true
         shift;;
     \?) # Invalid option
         echo "Error: Invalid option"
         Help
         exit;;
   esac
done

# Check that we've got some arguments
TARGET=${1:?"[ERROR] missing target, expected qnx|linux"}

if  [[ "${TARGET}" =~ ^([qQ][nN][xX])$ ]]; then
    echo QNX Selected
    DOMAIN="VRTEonQNX"
    VARIANT="prp_class1_qnx_qemu_x86"
elif [[ "${TARGET}" =~ ^([lL][iI][nN][uU][xX])$ ]]; then
    echo Linux Selected
    DOMAIN="VRTEonLinux"
    VARIANT="prp_class1_linux_qemu_x86"
else
    echo -e "[ERROR] Invalid target '${TARGET}', expected qnx|linux"
fi

if $build; then
    ara-dev variants install -e [^2.0.0]@vrte-ci/stable
    ara-dev setup -b ara-dev-config.yaml -v ${VARIANT} -d ${DOMAIN}
    ara-dev build-software-binaries --install
fi

ara-dev sca run --astree-profile=phase3 --coverity-profile=phase3
ara-dev sca sarif --astree-profile=phase3 --coverity-profile=phase3
ara-dev sca ci-report --astree-profile=phase3 --coverity-profile=phase3
