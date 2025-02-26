#!/bin/bash -e
# @copyright 2021 Robert Bosch GmbH. All rights reserved.

base_dir=$(dirname "$0")
build_dir=${base_dir}/_doc

# Set flag to skip doxygen generation.
# Warning: 
# - If doxygen generation did not run before this will lead to an error
# - If the source code changes this will not be reflected in the docu
if [ "$1" = "--skip_doxygen" ]; then
    echo "Skipping doxygen generation"
    skip_doxygen=1
else
    skip_doxygen=0
fi


# delete sphinx-build output directory
if [ -d "${build_dir}" ]; then
    echo deleting ${build_dir}
    if [ ${skip_doxygen} -eq 1 ]; then
        rm -rf ${build_dir}/html
    else
        rm -rf ${build_dir}
    fi
fi

# create output directory
mkdir -p ${build_dir}

# invoke doxygen.
if [ ${skip_doxygen} -ne 1 ]; then
    if [ -f Doxyfile ]; then
        doxygen Doxyfile
    else
        echo Generating doxygen docu is not possible as the config was not found!
        echo Please run the software build before generating the documentation!
        exit 1
    fi
fi
# Build sphinx needs.
#sphinx-build -j auto -b needs "${base_dir}" _doc/needs

# Build sphinx html.
# Note: Whenever to return an error on warning and to stop the build, enable '-W' option.
# Add '-j auto' for parallel build. But check whether generation is still correct (WI-IDs might be missing)
sphinx-build -b html "${base_dir}" ${build_dir}/html
