initialize_parameters()
{
    CLEAN=false
    LIST=false
    BUILD_TYPE="debug"
    ENABLE_VRTE_LOG=false
    CUSTOMER="ppj_fvg4"
    PROJECT_VARIANT=""
    MODULE_TYPE="all"
    TARGET_ARCHITECTURE="aarch64"
    BUILD_MODULES_ONLY=false
    DV_VARIANT=false
    SERIES=false
    SW_VERSION="develop"
    BUILD_HR_OTAPKG=false
    OTA_COMPRESS_TYPE="zip"
}

init_early_variables()
{
    echo "Init early variables..."
    ROOT_CUSTOMERS_PATH=$ROOT_PATH/customers
}

print_early_parameters()
{
    echo "========================== Parameters =========================="
    echo "BUILD_TYPE            = $BUILD_TYPE"
    echo "ENABLE_VRTE_LOG       = $ENABLE_VRTE_LOG"
    echo "CUSTOMER              = $CUSTOMER"
    echo "PROJECT_VARIANT       = $PROJECT_VARIANT"
    echo "MODULE_TYPE           = $MODULE_TYPE"
    echo "TARGET                = $TARGET_ARCHITECTURE"
    echo "BUILD_MODULES_ONLY    = $BUILD_MODULES_ONLY"
    echo "DV_VARIANT            = $DV_VARIANT"
    echo "SERIES                = $SERIES"
    echo "SW_VERSION            = $SW_VERSION"
    echo "BUILD_HR_OTAPKG       = $BUILD_HR_OTAPKG"
    echo "OTA_COMPRESS_TYPE     = $OTA_COMPRESS_TYPE"
    echo "================================================================"
}

check_customers_valid()
{
    pushd "$ROOT_CUSTOMERS_PATH" > /dev/null
    if [ $? -ne 0 ]; then
        echo "Error: ROOT_CUSTOMERS_PATH ($ROOT_CUSTOMERS_PATH) does not exist or is not accessible." >&2
        return 1
    fi

    for item in $(ls -d */ 2>/dev/null); do
        customer=${item%/*}
        if [ "$customer" = "$CUSTOMER" ]; then
            popd > /dev/null
            return 0
        fi
    done

    echo "Error: CUSTOMER ($CUSTOMER) not found in ROOT_CUSTOMERS_PATH ($ROOT_CUSTOMERS_PATH)." >&2
    popd > /dev/null
    return 1
}

check_parameter_valid()
{
    check_customers_valid
    if [ $? -ne 0 ]
    then
        echo "Argument customer=\"$CUSTOMER\" is not valid!"
        return 1
    fi

    if [ -n "${SMARTCARD_PINCODE}" ] && [[ ! "$SMARTCARD_PINCODE" =~ ^[0-9]{6}$ ]]; then
        echo "password must be 6 digitals"
        return 1
    fi

    print_early_parameters
    return 0
}


