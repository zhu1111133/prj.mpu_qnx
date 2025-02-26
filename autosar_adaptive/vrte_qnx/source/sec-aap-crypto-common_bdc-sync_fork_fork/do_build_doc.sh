#!/bin/bash -e
# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

echo -e "Script:\t"    $0
echo -e "Date:\t"      $(date)
echo -e "Node:\t"      $(hostname)
echo -e "User:\t"      $USER
echo
set -e
cwd=$(pwd)

apply_doxygen=0
apply_sphinx=0
show_help()
{
    echo "Build of the $component_name component.

Usage: ${0##*/} {options} {build_operation}

Options are:
    -h                   Display this help and exit.
    -p  doxygen          Apply doxygen generation (regular option)
    -p  doxygen_fast     Apply doxygen generation (fast option)
    -p  sphinx           Apply sphinx build
    -p  ALL              Apply both

    "
}



while getopts "p:h" opt; do

case $opt in
p)
    if [ "$OPTARG" == "ALL" ]; then
        apply_doxygen=1
        apply_sphinx=1
    elif [ "$OPTARG" == "doxygen" ]; then
        apply_doxygen=1
    elif [ "$OPTARG" == "doxygen_fast" ]; then
        apply_doxygen=2
    elif [ "$OPTARG" == "sphinx" ]; then
        apply_sphinx=1
    else
        echo "Specified build scope: $OPTARG is not supported"
        echo""
        show_help
        exit 1
    fi
    ;;
h)
    show_help
    exit 0
    ;;
\?)
    echo "Invalid parameter passed: -$OPTARG" >&2
    echo""
    show_help
    exit 1
    ;;
esac
done


if [ "$apply_doxygen" == "1" ]
then
    # build doxygen xml
    rm -rf "$cwd/_build_docs"
    mkdir -p "$cwd/_docs/doxygen"
    cd "$cwd"
    HHC_PATH="$cwd/_tools/htmlhelpws/4.74.8702.0"
    HHC_LOCATION="$HHC_PATH/hhc.exe"
    echo HHC_LOCATION=${HHC_LOCATION}
    #cp Doxyfile_detailed Doxyfile_detailed.tmp
    #perl -pi -e s%[\\$][\(]HHC_LOCATION[\)]%$HHC_LOCATION%g Doxyfile_detailed.tmp
    if [ ! -f "$HHC_LOCATION" ]; then
        echo "# HHC_LOCATION not exists"
        HHC_LOCATION=""
    fi
    cd "$cwd"
    echo HHC_LOCATION="${HHC_LOCATION}" doxygen Doxyfile_detailed
    cd "$cwd"
elif [ "$apply_doxygen" == "2" ]
then
    # build doxygen xml
    rm -rf "$cwd/_build_docs"
    mkdir -p "$cwd/_docs/doxygen"
    cd "$cwd"
    doxygen Doxyfile_fast
    cd "$cwd"
else
    echo "nothing to do for doxygen"
fi

if [ "$apply_sphinx" == "1" ]
then
    # build doxygen xml
    rm -rf "$cwd/build"
    sphinx-build -b html "$cwd" build -j auto
else
    echo "nothing to do for sphinx"
fi
