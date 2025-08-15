set -x
main_build_variables_init()
{
    #export ROOT_OUT_PATH=$ROOT_BUILD_PATH/out
    #if [ ! -d $ROOT_OUT_PATH ]; then
        #mkdir -p $ROOT_OUT_PATH
    #fi
    #export ROOT_MODULES_PATH=$ROOT_OUT_PATH/.modules
    #export ROOT_XDEPEND_PATH=$ROOT_OUT_PATH/.xdepend
    #export ROOT_XDEPENDX_PATH=$ROOT_OUT_PATH/.xdependx
    #export ROOT_XBUILD_PATH=$ROOT_OUT_PATH/xbuild.sh
    export ROOT_CUSTOMER_PATH=$ROOT_CUSTOMERS_PATH/$CUSTOMER
    #export ROOT_XBUILD_SRC_PATH=$ROOT_BUILD_PATH/core/xgenbuild.sh
}

main_setup()
{
    main_build_variables_init
    if [ ! -e "$ROOT_CUSTOMER_PATH/scripts/platform_build.sh" ]
    then
        echo "Script platform_build.sh in customer=\'$CUSTOMER\' is not exist!"
    else
        source $ROOT_CUSTOMER_PATH/scripts/platform_build.sh
        if [ $? -ne 0 ]; then
            return 1
        fi
    fi

    platform_setup
    if [ $? -ne 0 ]; then
        return 1
    fi

    return 0
}

main_build()
{
    if [ $? -ne 0 ]; then
        return 1
    fi

    local modulename=$MODULE_TYPE
    local action="build"
    if  $CLEAN; then
        action="clean"
    elif $LIST; then
        action="print"
    fi

    platform_build $action $modulename
    if [ $? -ne 0 ]; then
        return 1
    fi

    return 0
}


