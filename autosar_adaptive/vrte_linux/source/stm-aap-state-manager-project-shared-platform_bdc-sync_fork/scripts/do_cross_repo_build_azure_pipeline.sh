#!/bin/bash
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"
set -x
set +e
echo "Start do_cross_repo_build_azure_pipeline.sh"
STM_GENERIC_REPO="stm-aap-state-manager"
STM_GENERIC_PKG="stm-generic-lib"
AZURE_DEVOPS_EXT_PAT=$1
DOMAIN_PROFILE_SWE=$2
BUILD_PROFILE_SWE=$3
CONANFILE_LIB="conanfile-lib.py"
CURRENT_BRANCH_NAME=$(git name-rev HEAD | awk '{print $2}')
echo "AZURE_DEVOPS_EXT_PAT = ${AZURE_DEVOPS_EXT_PAT}"
echo "Current branch name: ${CURRENT_BRANCH_NAME}"

echo "Clone stm-aap-state-manager repository into the current directory"
git clone https://${AZURE_DEVOPS_EXT_PAT}@dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager
cd ${STM_GENERIC_REPO}
echo "List all current branches in the ${STM_GENERIC_REPO}"
git branch -a
if [[ "${CURRENT_BRANCH_NAME}" != *"/develop-vrte" ]] && [[ "${CURRENT_BRANCH_NAME}" != *"/release/"* ]]; then
    git branch -a | grep ${CURRENT_BRANCH_NAME}
    if [ $? -eq 0 ]; then
        set -e
        echo "Exist branch remotes/origin/${CURRENT_BRANCH_NAME} in the stm-aap-state-manager repository"
        git checkout ${CURRENT_BRANCH_NAME}
        git log --oneline | head -n 5
        echo "Run conan install"
        conan install ${CONANFILE_LIB} -pr:b default -pr:h "../system_variant_profiles/${DOMAIN_PROFILE_SWE}" -pr:h "../system_variant_profiles/${BUILD_PROFILE_SWE}" --update -g txt -g virtualenv
        echo "Run conan build"
        conan build ${CONANFILE_LIB}
        echo "Get ${STM_GENERIC_PKG} semantic version"
        STM_GENERIC_SEMVER=$(conan search ${STM_GENERIC_PKG} -r all | grep stable | tail -1)
        echo "Remove ${STM_GENERIC_PKG} from conan cache"
        conan remove ${STM_GENERIC_SEMVER} -f
        echo "Run conan export-pkg"
        conan export-pkg ${CONANFILE_LIB} ${STM_GENERIC_SEMVER} -pr:b default -pr:h "../system_variant_profiles/${DOMAIN_PROFILE_SWE}" -pr:h "../system_variant_profiles/${BUILD_PROFILE_SWE}" --force
    else
        echo "No existing branch ${CURRENT_BRANCH_NAME} in ${STM_GENERIC_REPO}"
    fi
fi
cd -
