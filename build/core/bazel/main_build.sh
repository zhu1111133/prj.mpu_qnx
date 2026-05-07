set -e

platform=$1
bazel_target=$2
customer=$3
project_variant=$4  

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

    source ${ROOT_PATH}/build/core/bazel/platform_build.sh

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

    # project_variant: can support many format variant customer have
    #   projectVariant          : if projectVariant only supports a hwType
    #   projectVariant + hwType : if projectVariant supports many hwType
    # Example:
    #   l21c
    #   l21c_1b
    #   l21c_1bb_b2
    #   l42p_2b
    #   l42p_2bb_b2
    #   l42p_2bb_b1_svc
    #   l42p_2bb_b2_svc
    platform_build $action $platform $bazel_target $modulename $project_variant
    if [ $? -ne 0 ]; then
        return 1
    fi

    return 0
}


