#!/usr/bin/env bash
set -euo pipefail

usage="$(basename "$0") [-b BUILD:linux|qnx] [-c COVERAGE:ON|OFF] [-d ONLY_DSOMEIP_TESTS:ON|OFF] [-m TESTING_MODE:vvc|standalone][-v ARA_VERSION:ar-20-11|ar-21-11][-h]
Options:
    -h  show help
    -b  build: linux/qnx
    -d  only dSOME/IP tests ON/OFF - default OFF
    -c  coverage: ON/OFF - default OFF
    -m  testing mode: vvc/standalone - default standalone
    -v  ara version: ar-20-11/ar-21-11 - default ar-20-11"

# constants
COVERAGE="OFF"
ONLY_DSOMEIP_TESTS="OFF"
TESTING_MODE="standalone"
ARA_VERSION_="ar-20-11"

options=':hb:c:d:m:v:'
while getopts $options option; do
  case "$option" in
    h) echo "$usage"; exit;;
    b) BUILD=$OPTARG;;
    c) COVERAGE=$OPTARG;;
    d) ONLY_DSOMEIP_TESTS=$OPTARG;;
    m) TESTING_MODE=$OPTARG;;
    v) ARA_VERSION_=$OPTARG;;
    :) printf "missing argument for -%s\n" "$OPTARG" >&2; echo "$usage" >&2; exit 1;;
   \?) printf "illegal option: -%s\n" "$OPTARG" >&2; echo "$usage" >&2; exit 1;;
  esac
done

# mandatory arguments
if [ ! -v BUILD ]; then
	echo "Argument -b must be provided !"
	echo "$usage" >&2; exit 1
else
	if [ $BUILD != "linux" ] && [ $BUILD != "qnx" ]; then
		echo "$BUILD - invalid build option !"
		exit 1
	fi
fi


shift $((OPTIND -1))

echo "-------------------------------------------"
echo "Checking environment variables..."
echo "-------------------------------------------"
if [ ! -v CONAN_LOGIN_USERNAME ] || [ -z "$CONAN_LOGIN_USERNAME" ]; then
	echo "+++ CONAN_LOGIN_USERNAME - NOT SET. Please set it to your ~/.bashrc ."
	echo "+++ Failed!"
	exit 1
else
	echo "+++ CONAN_LOGIN_USERNAME  - OK"
fi
if [ ! -v CONAN_PASSWORD ] || [ -z "$CONAN_PASSWORD" ]; then
	echo "+++ CONAN_PASSWORD       - NOT SET. Please set it to your ~/.bashrc ."
	echo "+++ Failed!"
	exit 1
else
	echo "+++ CONAN_PASSWORD        - OK"
fi


echo "-------------------------------------------"
echo "Preparing environment..."
echo "-------------------------------------------"
VENV_DIR=venv
if [ ! -d "$VENV_DIR" ]; then
	echo "+++ Virtual environment not found. Installing..."
	python3 -m pip install virtualenv
	python3 -m virtualenv $VENV_DIR
	source "$VENV_DIR/bin/activate"
	python3 -m pip install conan --upgrade pip
else
	echo "+++ Virtual environment found."    
fi


echo "-------------------------------------------"
echo "Setting virtual environment..."
echo "-------------------------------------------"
source "$VENV_DIR/bin/activate"


echo "-------------------------------------------"
echo "Running conan config install..."
echo "-------------------------------------------"
conan config install https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/conan-config --type git --args "-b develop-vrte"
conan user -p -r vrte-rbdn-conan-releases-local
conan user -p -r vrte-rbdn-conan-snapshots-local
conan user -p -r vrte-rbdn-conan-local-dev-local


echo "-------------------------------------------"
echo "Checking variant_config_sets_deploy..."
echo "-------------------------------------------"

if [ -d "./variant_config_sets_deploy" ]; then
	echo "+++ variant_config_sets_deploy found. Removing..."
	rm -rf ./variant_config_sets_deploy
fi
echo "+++ Cloning variant_config_sets_deploy..."
git clone https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/variant_config_sets_deploy

# Use the version of the tool specified in conanfile.py
sed -i s/vrte_fs_processor_cli/"#vrte_fs_processor_cli"/g ./variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_Linux/VRTEonLinux/conan/domain_variant_profile
sed -i s/vrte_fs_processor_cli/"#vrte_fs_processor_cli"/g ./variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_Linux/VRTEonLinux/conan/build_tools_profile
sed -i s/vrte_fs_processor_cli/"#vrte_fs_processor_cli"/g ./variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_QNX/VRTEonQNX/conan/domain_variant_profile
sed -i s/vrte_fs_processor_cli/"#vrte_fs_processor_cli"/g ./variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_QNX/VRTEonQNX/conan/build_tools_profile

echo "-------------------------------------------"
echo "Running conan install..."
echo -e "BUILD:$BUILD\nCOVERAGE:$COVERAGE\nONLY_DSOMEIP_TESTS:$ONLY_DSOMEIP_TESTS\nTESTING_MODE:$TESTING_MODE\nARA_VERSION:$ARA_VERSION_"
echo "-------------------------------------------"
# Note: The dot "." means that the conanfile name for the package is named `conanfile.py`. If you are using some other file name, then you should specify that filename instead of a dot ".".
if [ $BUILD == "linux" ]; then
	conan install . -pr:b=default -pr:h="./variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_Linux/VRTEonLinux/conan/build_tools_profile" -pr:h="./variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_Linux/VRTEonLinux/conan/domain_variant_profile" -u -o:b coverage=$COVERAGE -o:h coverage=$COVERAGE -o:b only_dsomeip_tests=$ONLY_DSOMEIP_TESTS -o:h only_dsomeip_tests=$ONLY_DSOMEIP_TESTS -o:b testing_mode=$TESTING_MODE -o:h testing_mode=$TESTING_MODE -o:b ARA_VERSION=$ARA_VERSION_ -o:h ARA_VERSION=$ARA_VERSION_
elif [ $BUILD == "qnx" ]
then
	conan install . -pr:b=default -pr:h="./variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_QNX/VRTEonQNX/conan/build_tools_profile" -pr:h="./variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_QNX/VRTEonQNX/conan/domain_variant_profile" -u -o:b coverage=$COVERAGE -o:h coverage=$COVERAGE -o:b only_dsomeip_tests=$ONLY_DSOMEIP_TESTS -o:h only_dsomeip_tests=$ONLY_DSOMEIP_TESTS -o:b testing_mode=$TESTING_MODE -o:h testing_mode=$TESTING_MODE -o:b ARA_VERSION=$ARA_VERSION_ -o:h ARA_VERSION=$ARA_VERSION_
else
	echo "Invalid build option !"
	exit 1;
fi

echo "-------------------------------------------"
echo "Running conan build..."
echo "-------------------------------------------"
conan build .

