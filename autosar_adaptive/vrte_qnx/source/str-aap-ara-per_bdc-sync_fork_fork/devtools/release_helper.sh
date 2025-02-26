#!/bin/bash

########################################################################################################################
########################################################################################################################
########################################################################################################################
#
# Usage: ./devtools/release_helper.sh
#
# This script is used to help with the release process of VRTE packages. It will create a release branch based on user
# input for the release number, pin pipeline and conan versions, and update the CMakeLists.txt file with the correct
# CMake version. For more detail, see the comments in the script detailing what each step does.
########################################################################################################################
########################################################################################################################
########################################################################################################################


########################################################################################################################
#################################################### Config params #####################################################
########################################################################################################################

RED_COLOUR='\033[0;31m' # Red colour for echo
GREEN_COLOUR='\033[0;32m' # Green colour for echo
LIGHT_GREEN_COLOUR='\033[1;32m' # Light green colour for echo
YELLOW_COLOUR='\033[0;33m' # Yellow colour for echo
NO_COLOUR='\033[0m'

# VRTE version configuration. Please keep up to date with
# https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/9000/VRTE-version-overview
AZURE_PIPELINES_FILE="azure-pipelines.yml"
DSL_PIPELINES_FILE="azure-pipelines-dsls-tests.yml"
SWE_PIPELINE_VERSION="10.1.1" # refs/tags/software/swe-aap for the azure pipelines file
TRIGGER_PIPELINE_FILE="azure-pipelines-trigger.yml"
SWE_PIPELINE_VERSION_TRIGGER="10" # refs/tags/software/swe-aap for the trigger pipeline file
VARIANT_DATA_PACKAGE_VERSION="[~2.18.0]" # VariantDataPackageVersion
DELIVERY_NOTES_PATH="docs/delivery_notes/delivery_notes.rst"


########################################################################################################################
################################################### Branch creation ####################################################
########################################################################################################################
##
## Tasks in this step
## - Check out develop-vrte
## - Check that local develop-vrte branch is up to date with the remote
##   - If it's ahead of remote, notify the user of changes that need to be cleared up
##   - If it's behind remote, pull the latest changes from remote
## - Prompt the user to give a release version
## - Verify that the release version is higher than the previous version number
## - Create release branch
##
########################################################################################################################

echo -e "${LIGHT_GREEN_COLOUR}Starting branch creation...${NO_COLOUR}"

# First check that the staging area is empty
if [[ $(git status --porcelain) ]]; then
    echo -e "${RED_COLOUR}ERROR: Git staging area is not empty. Please commit or stash your changes before continuing.${NO_COLOUR}"
    exit 1
fi

# Fetch the latest changes from origin
echo -e "${GREEN_COLOUR}Fetching the latest changes from origin${NO_COLOUR}"
git fetch origin --quiet

# Checkout to develop-vrte and pull the latest changes if we're not already checked out to it
if [[ $(git branch --show-current) != "develop-vrte" ]]; then
    echo -e "${GREEN_COLOUR}Checking out develop-vrte${NO_COLOUR}"
    git checkout develop-vrte
fi

# Check that the local develop-vrte branch is up to date with the remote, and not ahead of it either
echo -e "${GREEN_COLOUR}Checking that local develop-vrte branch is up to date with the remote${NO_COLOUR}"
LOCAL_VRTE_HASH=$(git rev-parse develop-vrte)
REMOTE_VRTE_HASH=$(git rev-parse origin/develop-vrte)
if [[ ${LOCAL_VRTE_HASH} != ${REMOTE_VRTE_HASH} ]]; then
    echo -e "${YELLOW_COLOUR}Local develop-vrte branch is not up to date with remote.${NO_COLOUR}"

    # Check if develop-vrte is ahead of the remote branch (i.e. if there are local commits that need to be cleared)
    LOCAL_VRTE_AHEAD=$(git rev-list --count origin/develop-vrte..develop-vrte)
    if [[ ${LOCAL_VRTE_AHEAD} -gt 0 ]]; then
        # There are 1 or more local commits that need to be cleared - needs user interaction
        echo -e "${RED_COLOUR}ERROR: Local develop-vrte branch is ahead of remote by ${LOCAL_VRTE_AHEAD} commits.${NO_COLOUR}"
        echo -e "${RED_COLOUR}Please clear the local commits before continuing by e.g. 'git reset --hard origin/develop-vrte', or by moving the commits elsewhere.${NO_COLOUR}"
        exit 1
    fi

    echo -e "${GREEN_COLOUR}Pulling the latest changes from origin/develop-vrte.${NO_COLOUR}"
    git pull
else
    echo -e "${GREEN_COLOUR}Local develop-vrte branch is already up to date with origin/develop-vrte.${NO_COLOUR}"
fi

# Ask for user input for release version
echo -e "${GREEN_COLOUR}Please enter the release version (e.g. 1.2.3):${NO_COLOUR}"
read release_version
echo -e "${GREEN_COLOUR}\nRelease version set to ${release_version}${NO_COLOUR}"

# Compare new version with the version found in CMake, if it's lower or the same, print an error and exit
cmake_project_line=$(grep -m 1 "set(package_version" CMakeLists.txt)

# Parse the version number from the CMake project line
current_cmake_version=$(echo "${cmake_project_line}" | sed -e "s/set(package_version //" | sed -e "s/)//")
echo -e "${GREEN_COLOUR}Checking that the given release version is newer than the previous version...${NO_COLOUR}"

# If the new version is the same as the current version, print an error and exit
if [[ ${current_cmake_version} == ${release_version} ]]; then
    echo -e "${RED_COLOUR}ERROR: New version ${release_version} is the same as the current version ${current_cmake_version}${NO_COLOUR}"
    exit 1
fi

# Sort the version numbers and get the highest one
version_highest=$(printf "${current_cmake_version}\n${release_version}\n" | sort -V | tail -1)

# If the new version was not the highest version, print an error and exit
if [[ ${version_highest} != ${release_version} ]]; then
    echo -e "${RED_COLOUR}ERROR: New version ${release_version} is older than the current version ${current_cmake_version}${NO_COLOUR}"
    exit 1
fi

echo -e "${GREEN_COLOUR}The new version (${release_version}) is newer than the old version (${current_cmake_version}).${NO_COLOUR}"

# Create release branch
echo -e "${GREEN_COLOUR}Creating release branch release/${release_version}${NO_COLOUR}"
git checkout -b release/${release_version}


########################################################################################################################
############################################ Update package version number #############################################
########################################################################################################################
##
## Tasks in this step
## - Pin CMake version in the CMakeLists.txt file
## - Replace the "Next" section header with the version number
##     - For this, we need to know the length of the version number, so we create a string of asterisks with the same
##       length as the version number
##
########################################################################################################################

echo -e "${LIGHT_GREEN_COLOUR}\nUpdating package version number...${NO_COLOUR}"

# Update the version numbers in the CMakeLists.txt files with sed (replaces the package_version value with the one given by the user earlier)
echo -e "${GREEN_COLOUR}Updating project version number in CMakeLists.txt file to ${release_version}${NO_COLOUR}"
find . -name "CMakeLists.txt" -exec sed -i "s/set(package_version .*)/set(package_version ${release_version})/g" {} \;

# Create a string of asterisks with the same length as the release number
asterisk_string=`printf '%*s' "${#release_version}" | tr ' ' "*"`

# Replace the asterisk lines above and below "Next" to match the version number length
# Frustratingly, the approach for both of them had to be very different...
awk '/Next/{print NR-1}' $DELIVERY_NOTES_PATH | xargs -I {} sed -i "{}s/.*/${asterisk_string}/g" $DELIVERY_NOTES_PATH
sed -i "/Next/{n;s/.*/${asterisk_string}/}" $DELIVERY_NOTES_PATH

# Replace the "Next" section header with the version number
echo -e "${GREEN_COLOUR}Updating the delivery notes "Next" section with the version ${release_version}${NO_COLOUR}"
sed -i "s/Next/${release_version}/g" $DELIVERY_NOTES_PATH


########################################################################################################################
############################################### Pipeline version pinning ###############################################
########################################################################################################################
##
## Tasks in this step
## - Pin SWE pipeline template for pipeline yml
## - Pin SWE pipeline template for trigger pipeline yml
## - Pin SWE pipeline template for dsl pipeline yml
## - Pin VariantDataPackageVersion in pipeline yml
##
########################################################################################################################

echo -e "${LIGHT_GREEN_COLOUR}\nStarting pipeline version pinning...${NO_COLOUR}"

echo -e "${GREEN_COLOUR}Pinning VRTE versions - make sure to double check that these are correct${NO_COLOUR}"

# Pin SWE pipeline template reference version with sed (replaces the current version number with the one specified in SWE_PIPELINE_VERSION)
echo -e "${GREEN_COLOUR}Pinning SWE pipeline template reference version to ${SWE_PIPELINE_VERSION} in ${AZURE_PIPELINES_FILE}${NO_COLOUR}"
find . -name "${AZURE_PIPELINES_FILE}" -exec sed -i "s/refs\/tags\/software\/swe-aap\/[^\"]*/refs\/tags\/software\/swe-aap\/${SWE_PIPELINE_VERSION}/g" {} \;

# Pin SWE pipeline template reference version for trigger with sed (replaces the current version number with the one specified in SWE_PIPELINE_VERSION_TRIGGER)
echo -e "${GREEN_COLOUR}Pinning SWE pipeline template reference version to ${SWE_PIPELINE_VERSION_TRIGGER} in ${TRIGGER_PIPELINE_FILE}${NO_COLOUR}"
find . -name "${TRIGGER_PIPELINE_FILE}" -exec sed -i "s/refs\/tags\/software\/swe-aap\/[^\"]*/refs\/tags\/software\/swe-aap\/${SWE_PIPELINE_VERSION_TRIGGER}/g" {} \;

# Pin VariantDataPackageVersion with sed (replaces the current version number with the one specified in VARIANT_DATA_PACKAGE_VERSION
echo -e "${GREEN_COLOUR}Pinning VariantDataPackageVersion to ${VARIANT_DATA_PACKAGE_VERSION} in ${AZURE_PIPELINES_FILE}${NO_COLOUR}"
find . -name "${AZURE_PIPELINES_FILE}" -exec sed -i "s/VariantDataPackageVersion: \"[^\"]*\"/VariantDataPackageVersion: \"${VARIANT_DATA_PACKAGE_VERSION}\"/g" {} \;

# Pin SWE pipeline template reference version for the dsl pipeline file with sed (replaces the current version number with the one specified in SWE_PIPELINE_VERSION)
echo -e "${GREEN_COLOUR}Pinning SWE pipeline template reference version to ${SWE_PIPELINE_VERSION} in ${DSL_PIPELINES_FILE}${NO_COLOUR}"
find . -name "${DSL_PIPELINES_FILE}" -exec sed -i "s/refs\/tags\/software\/swe-aap\/[^\"]*/refs\/tags\/software\/swe-aap\/${SWE_PIPELINE_VERSION}/g" {} \;


########################################################################################################################
################################################ Conan version pinning #################################################
########################################################################################################################
##
## Tasks in this step
## - Find the packages_map dict in conanfile_base.py
## - Parse the packages_map dict to get the package names
## - Pin the package versions by grepping for the pinned version with the "conan search" command
##
########################################################################################################################

# Pin conan versions by grepping for the pinned version with the "conan search" command

# This parsing is a bit tricky, because we're taking a python dict and parsing it with bash. The following is the format of the dict:
# packages_map = {
#     "core-types": "core-types/[^2.0.6]@vrte-ci/stable",
#     "flatcfg-lib": "flatcfg-lib/[^5.0.0]@vrte-ci/stable",
#     ...
# }

echo -e "${LIGHT_GREEN_COLOUR}\nStarting conan version pinning...${NO_COLOUR}"

# Read the conanfile_base.py file line by line to find the packages_map and parse its contents
packages_map_found=false
while read -r line; do
    # Check if the line contains the packages_map
    if [[ "${line}" == *"packages_map = {"* ]]; then
        # Line found, set the packages_map_found variable and skip to the next line
        packages_map_found=true
        continue
    fi

    # If the packages_map has been found, parse the contents
    if [ $packages_map_found == true ]; then
        # If we're at the end of the Python dictionary, exit the while-loop
        if [[ "${line}" == *"}"* ]]; then
            break
        fi

        # Get the package name by removing everything after the colon, then removing the quotes
        package_name=$(echo "${line}" | sed 's/:.*//' | sed 's/"//g')

        # FIXME: Remove when the latest version of googletest-vrte is fixed
        # Skip if the package is googletest-vrte
        if [[ "${package_name}" == *"googletest-vrte"* ]]; then
            echo -e "${YELLOW_COLOUR}WARNING: Skipping googletest-vrte because the latest version is broken.${NO_COLOUR}"
            continue
        fi

        # Use conan search to find the all stable packages with the given name
        echo -e "${GREEN_COLOUR}Finding latest version of ${package_name} using conan search...${NO_COLOUR}"
        conan_result=$(conan search ${package_name} -r all | grep vrte-ci/stable)

        # Find the last line of the output to get the latest version
        conan_version=$(echo "${conan_result}" | tail -n 1)

        # Parse the version number from the string by removing everything before the first occurrence of a forward slash, and after the @ symbol
        conan_version=$(echo "${conan_version}" | sed 's/^[^\/]*\///' | sed 's/@.*//')

        # Then modify the relevant line in conanfile_base.py with the new pinned version
        echo -e "${GREEN_COLOUR}\t Pinning ${package_name} to version ${conan_version}${NO_COLOUR}"
        sed -i "s/${package_name}\/[^@]*@vrte-ci\/stable/${package_name}\/[^${conan_version}]@vrte-ci\/stable/g" conanfile_base.py

    fi
done < "conanfile_base.py"


########################################################################################################################
################################################# Final notes to user ##################################################
########################################################################################################################
##
## Tasks in this step
## - Notify the user of manual steps to be taken before creating a PR
##
########################################################################################################################

echo -e "${LIGHT_GREEN_COLOUR}\nAutomated portion of the release creation has finished successfully. Please finish the remaining tasks manually:${NO_COLOUR}"
echo -e "${GREEN_COLOUR}\t- Check the release notes, making changes as necessary${NO_COLOUR}"
echo -e "${GREEN_COLOUR}\t- Check the changes to verify that all the changes made by this script were correct (pay special attention to version number changes)${NO_COLOUR}"
echo -e "${GREEN_COLOUR}\t- If everything looks good, commit and push the changes to remote and create a PR${NO_COLOUR}"
