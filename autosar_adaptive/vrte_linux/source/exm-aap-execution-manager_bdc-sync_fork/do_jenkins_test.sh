#!/bin/bash

set +x
set -e

# build locally
./do_exm_tests.sh clean
./do_exm_tests.sh -e -w vm_x86_64 -o QNX -B RELEASE -L PRINTF -A R2011 -C ECUCFG build
# ./do_exm_tests.sh -e -w vm_x86_64 -o QNX -B RELEASE -L ARALOG  -A R1911 -C ECUCFG build
# ./do_exm_tests.sh -e -w vm_x86_64 -o QNX -B RELEASE -L SLOGGER -A R1810 -C MANUAL build

./do_strip_dependencies.sh exm-aap-execution-manager-common-daemon-prog

./do_strip_test_binaries.sh

includeString="\test\**  \test_framework\** \*.sh \*Jenkinsfile* \_test_bin_qnx_x86_64\**\*exm*\** \_test_bin_qnx_x86_64\**\*include*\** \_test_bin_qnx_x86_64\**\*lib*\** \_test_bin_qnx_x86_64\**\*tests*\** \_dep_QNX_x86_64*\**"
outputDirectory=_cloudia_output/

PROXY="-nostore -proxy http://rb-proxy-de.bosch.com:8080 -proxyuser $USER_CREDENTIALS_USR -proxypassword $USER_CREDENTIALS_PSW"
USE_CLOUDIA_CLI_REFRESHTOKEN="-refreshtoken $CLOUDIA_CLI_REFRESHTOKEN"
USE_CLOUDIA_CLI_API_TOKEN="-apikey $CLOUDIA_CLI_API_TOKEN"

# This tool is set into PATH by the init_tools.sh script sourced in the Jenkinsfile before
# Added chmod command to avoid build break if cloduia-cli tool is provided on nexus without executable rights
chmod +x "$(type cloudia-cli | egrep -o '[/].*')"
cloudia-cli $USE_CLOUDIA_CLI_API_TOKEN $PROXY $USE_CLOUDIA_CLI_REFRESHTOKEN run -w $PWD -include "${includeString}" -p Jenkinsfile_cloudia -o ${outputDirectory}

# Create log files for core dumps, if there are any
./init_tools.sh
for coreFilePath in $(find $outputDirectory -name "*.core")
do
    # Output goes to the cloudia_output folder
    coreDumpFilePath=${coreFilePath%.*}$"_coredump.log"
    # The executable is in the workspace, not in cloudia_output
    coreFileName=$(basename $coreFilePath)
    absPath=$(dirname $coreFilePath)
    relPath=$(realpath $absPath --relative-to=$outputDirectory/archive)
    execFilePath=$relPath/${coreFileName%.*}
    
    $QNX_HOST/usr/bin/ntox86_64-gdb $execFilePath $coreFilePath -q -iex 'set auto-load off' -ex 'bt full' -ex 'q' > $coreDumpFilePath 2>&1
done

# Copy all test result to the quality folder of each qnx target
mkdir -p _quality_qnx_x86_64/tests
mkdir -p _quality_qnx_aarch64/tests
cp -r _cloudia_output/archive/_test_bin_qnx_x86_64/* _quality_qnx_x86_64/tests

./check_tests.sh $outputDirectory
