initialize_parameters()
{
    CLEAN=false
    LIST=false
    BUILD_TYPE="debug"
    CUSTOMER="jetour"
    VEHICLE_TYPE="D01"
    HARDWARE_TYPE="A0"
    SCENARIO_TYPE="standard"
    MODULE_TYPE="all"
    TARGET_ARCHITECTURE="aarch64"
    BUILD_HR_OTAPKG=false
    BUILD_DISK_IMG=false
    BUILD_MODULES_ONLY=false
    PART_BUILD_WITH_KMS_KEYS_IN="n"
    BUILD_RECOVERY_IMG=true
    BUILD_UFS_IMG=false
    BUILD_WITH_DOCKER=false
    BUILD_APPSDK_TAR=false
    QTD_STATUS="diable"
}

init_early_variables()
{
    echo "Init early variables..."
    ROOT_CUSTOMERS_PATH=$ROOT_PATH/customers
}

print_early_parameters()
{
    echo "========================== Parameters =========================="
    echo "BUILD_TYPE    = $BUILD_TYPE"
    echo "CUSTOMER      = $CUSTOMER"
    echo "VEHICLE_TYPE  = $VEHICLE_TYPE"
    echo "HARDWARE_TYPE = $HARDWARE_TYPE"
    echo "SCENARIO_TYPE = $SCENARIO_TYPE"
    echo "MODULE_TYPE   = $MODULE_TYPE"
    echo "TARGET        = $TARGET_ARCHITECTURE"
    echo "BUILD_HR_OTAPKG    = $BUILD_HR_OTAPKG"
    echo "BUILD_DISK_IMG     = $BUILD_DISK_IMG"
    echo "BUILD_MODULES_ONLY = $BUILD_MODULES_ONLY"
    echo "PART_BUILD_WITH_KMS_KEYS = $PART_BUILD_WITH_KMS_KEYS_IN"
    echo "QTD_STATUS = $QTD_STATUS"
    echo "BUILD_APPSDK_TAR = $BUILD_APPSDK_TAR"
    echo "================================================================"
}

check_customers_valid()
{
    pushd $ROOT_CUSTOMERS_PATH > /dev/null
    if [ $? -ne 0 ]
    then
        return 1
    fi
    for item in `ls -d */`; do
        customer=${item%/*}
        if [ "$customer" = "$CUSTOMER" ]; then
            popd > /dev/null
            return 0
        fi
    done
    popd > /dev/null
    return 1
}

check_vehicle_type_valid()
{
    pushd $ROOT_CUSTOMERS_PATH/$CUSTOMER/vehicle_type > /dev/null
    if [ $? -ne 0 ]
    then
        return 1
    fi
    for item in `ls -d */`; do
        vehicle=${item%/*}
        if [ "$vehicle" = "$VEHICLE_TYPE" ]; then
            popd > /dev/null
            return 0
        fi
    done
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


