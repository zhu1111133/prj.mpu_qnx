#!/bin/bash -e
# @copyright 2021 Robert Bosch GmbH. All rights reserved.

base_dir=$(dirname "$0")
build_dir=${base_dir}/_doc

# Initialize argument-variables

# Flag to skip doxygen generation.
# Warning: 
# - If doxygen generation did not run before this will lead to an error
# - If the source code changes this will not be reflected in the docu
skip_doxygen=0

# Flag to handle warnings as errors
warn_as_error=""

# Parse the arguments
while [[ $# -gt 0 ]]; do
    case $1 in
        -s|--skip-doxygen|--skip_doxygen)
            skip_doxygen=1
            shift # remove current argument
            ;;
        -W|--Werror|--warn-as-error)
            warn_as_error="-W"
            shift # remove current argument
            ;;
        -h|--help)
            echo "Generate the documentation"
            echo ""
            echo "Parameters:"
            echo "  -h|--help"
            echo "    This help"
            echo "  -s|--skip-doxygen"
            echo "    Do not run doxygen (only runs sphinx)"
            echo "    ! This should only be done when doxygen was run before"
            echo "  -W|--Werror|--warn-as-error"
            echo "    Treat all warnings as errors and abort generation if one is encountered"
            echo ""
            exit 0
            ;;
        -*|--*|*)
            echo "Unknown argument $1"
            exit 1
            ;;
    esac
done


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
sphinx-build -b html ${warn_as_error} -w ${build_dir}/sphinx_output.log "${base_dir}" ${build_dir}/html
