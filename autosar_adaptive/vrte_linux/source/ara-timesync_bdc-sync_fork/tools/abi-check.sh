#!/bin/bash

ABI_REPO_ROOT_PATH=$(git rev-parse --show-toplevel)
ABI_CHECK_PATH=$ABI_REPO_ROOT_PATH/abi-check
ABI_UPDATE_XML="FALSE"
ABI_SO_PATH=""
ABI_SO_XML_REP_PATH=""
ABI_HEADER_PATH=""
ABI_ARCH_POSTFIX=""
ABI_DEB_PACKAGE_NAME="abigail-tools"
ABI_DEB_PACKAGE_INSTALLED=$(dpkg-query -W --showformat='${Status}\n' $ABI_DEB_PACKAGE_NAME|grep "install ok installed")

show_help()
{
echo
echo "Check the passed-in SO for ABI changes by comparing its ABI to a previously created
ABI representation.

Usage: ${0##*/} {options} [<path-to-SO-file>] [<path-to-SO-headers>] [arch-postfix]

Options are:
    -h              Display this help and exit.
    -u              Update the ABI representation of the SO stored in this repository. If no ABI representation
                    exists yet for the SO, one will automatically be created even if this parameter is not given."
}

check_prerequisites()
{
    echo "Checking prerequisites ..."
    if [ "" == "$ABI_DEB_PACKAGE_INSTALLED" ]; then
        echo "You must install $ABI_DEB_PACKAGE_NAME package before running this script."
        exit 1
    else
        echo "$ABI_DEB_PACKAGE_NAME installed."
    fi
    echo "Prerequisites fulfilled."
    echo
}

echo "Executing abi-check ..."

# parse arguments
case "$#" in
4)
    case "$1" in
    -h)
            show_help
            exit 0
            ;;
    -u)
            ABI_UPDATE_XML="TRUE"
            ;;
    \?)
            echo "Invalid parameter passed: -$1" >&2
            echo ""
            show_help
            exit 1
            ;;
    esac

    ABI_SO_PATH="$2"
    ABI_HEADER_PATH="$3"
    ABI_ARCH_POSTFIX="$4"
    ;;
3)
    ABI_SO_PATH="$1"
    ABI_HEADER_PATH="$2"
    ABI_ARCH_POSTFIX="$3"
    ;;
1)
    show_help
    exit 1
    ;;
\?)
    echo "Illegal number of parameters"
    show_help
    exit 1

    ;;
esac

if [[ ! ("$ABI_SO_PATH" = /*) ]]; then
    ABI_SO_PATH="$ABI_REPO_ROOT_PATH/$ABI_SO_PATH"
fi

if [[ ! ("$ABI_HEADER_PATH" = /*) ]]; then
    ABI_HEADER_PATH="$ABI_REPO_ROOT_PATH/$ABI_HEADER_PATH"
fi

echo "ABI_UPDATE_XML:   $ABI_UPDATE_XML"
echo "ABI_SO_PATH:      $ABI_SO_PATH"
echo "ABI_HEADER_PATH:  $ABI_HEADER_PATH"
echo "ABI_ARCH_POSTFIX: $ABI_ARCH_POSTFIX"

check_prerequisites


if [ ! -f "$ABI_SO_PATH" ]; then
    echo "File $ABI_SO_PATH does not exist."
    show_help
    exit 1
fi

if [ ! -d "$ABI_HEADER_PATH" ]; then
    echo "Directory $ABI_HEADER_PATH does not exist."
    show_help
    exit 1
fi

ABI_SO_XML_REP_PATH="$ABI_CHECK_PATH/$(basename -- $ABI_SO_PATH)-${ABI_ARCH_POSTFIX}.xml"
ABI_UPDATE_XML_CMD="abidw --out-file $ABI_SO_XML_REP_PATH --headers-dir $ABI_HEADER_PATH $ABI_SO_PATH"

if [ ! -f "$ABI_SO_XML_REP_PATH" ]; then
    echo "No XML representation for SO $(basename -- $ABI_SO_PATH) found. Running abidw to create one in $ABI_SO_XML_REP_PATH"
    mkdir -p $ABI_CHECK_PATH
    eval "$ABI_UPDATE_XML_CMD"
    echo "done."
    exit 0
fi

echo "Executing abidiff ..."
abidiff --no-default-suppression --no-added-syms --headers-dir1 $ABI_HEADER_PATH $ABI_SO_PATH $ABI_SO_XML_REP_PATH

ABI_DIFF_EXIT_CODE=$?

if [ $ABI_DIFF_EXIT_CODE  != 0 ]; then
    echo "Differences where found between current shared object ABI and most recent SO ABI representation."
    echo -e "Run\ntools/abi-check.sh -u $ABI_SO_PATH  $ABI_HEADER_PATH $ABI_ARCH_POSTFIX\nto update the reference SO ABI representation and get rid of this error."
fi

if [ "$ABI_UPDATE_XML" == "TRUE" ]; then
    echo "Update of XML representation selected via option. Running abidw to update $ABI_SO_XML_REP_PATH"
    eval "$ABI_UPDATE_XML_CMD"
fi

echo "done."
exit $ABI_DIFF_EXIT_CODE
