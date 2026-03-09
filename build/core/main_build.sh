set -e

customer=$1
project_variant=$2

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

    source ${ROOT_PATH}/build/core/platform_build.sh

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

    local t_variant=""
    if [ "$customer" = "cpj_nissan" ]; then
        if [ "$project_variant" = "l21c" ]; then
            t_variant="1b_l21c"
        elif [ "$project_variant" = "pk2c" ]; then
            t_variant="1b_pk2c"
        elif [ "$project_variant" = "l42p" ]; then
            t_variant="2b_l42p"
        else #keep old minset
            t_variant=""
        fi

    elif [ "$customer" = "cpj_chery" ]; then
        if [ "$project_variant" = "e0va" ]; then
            t_variant="2b_e0va"
        elif [ "$project_variant" = "t18d" ]; then
            t_variant="2b_t18d"
        else #keep old minset
            t_variant=""
        fi

    # elif [ "$customer" = "cpj_jetour" ]; then
    #     if [ "$project_variant" = "b1" ]; then
    #         t_variant="1b_b1"
    #     elif [ "$project_variant" = "b2" ]; then
    #         t_variant="1b_b2"
    #     else #keep old minset
    #         t_variant=""
    #     fi
    fi # empty for ppj

    platform_build $action $modulename $t_variant
    if [ $? -ne 0 ]; then
        return 1
    fi

    return 0
}


