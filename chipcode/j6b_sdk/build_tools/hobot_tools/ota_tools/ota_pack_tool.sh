#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
export OTA_OUT_BUILD='y'
export PATH=${SCRIPT_DIR}:$PATH
export OTA_TOOLS_DIR=${SCRIPT_DIR}
export HR_TOP_DIR=${SCRIPT_DIR}
export DEPLOY_OTAPACK_DIR=${SCRIPT_DIR}/out/ota_deploy
export PRODUCT_OTA_DIR=${SCRIPT_DIR}/out/ota_packages
export OTA_CONFIG_FILE=${SCRIPT_DIR}/part_ota_cmd.json
export OUTPUT_LOG_DIR=${SCRIPT_DIR}/out/log
export ENV_CONFIG_FILE=${SCRIPT_DIR}/part_env.json
export PRODUCT_IMAGE_DIR=
if [ x"$OTA_COMPRESS_TYPE" == x"" ];then
    export OTA_COMPRESS_TYPE="tar"
fi

mkdir -p ${OUTPUT_LOG_DIR}

function print_help() {
    echo "Usage: $0 [OPTIONS]..."
    echo "Options:"
    echo "  -x, -unpack <ota_package>        Unpack the given OTA package file."
    echo "  -r, -repack                      Repack the files into a new OTA package."
    echo "  -c, -create <pack_type> -d <source_dir>"
    echo "       Generate OTA package by source dir or img_packages."
    echo "       <pack_type>: middleware(if applicable), app, sys, full ... etc."
    echo "       <source_dir>: app and middleware(if applicable) require the fs dir or xxx.img, sys and full require img dir."
    echo "       (e.g.)run \"$0 -c app -d /root/app/\"."
    echo "       (e.g.)run \"$0 -c sys -d /root/img_packages/\""
    echo "       (e.g.)run \"$0 -c non_pcv -d /root/img_packages/ (only_qnx)\""
    echo "  -i, -inc <pack_type> -old <old_pkg> -new <new_pkg>"
    echo "       Create an incremental OTA package."
    echo "      <pack_type>: sys, full, middleware(if applicable), app ... etc."
    echo "       <old_pkg>, <new_pkg>: ota pack, xxx.zip."
    echo "       (e.g.)run \"$0 -inc app -old /old/app.zip -new /new/app.zip\"."
    echo "  -h, -help                        Display this help message."
}

function unpack()
{
    local ota_file="$1"

    if [ ! -f "$ota_file" ]; then
        echo "Error: OTA package file '$ota_file' does not exist."
        exit 1
    fi
    echo "unpack \"$ota_file\" to \"${SCRIPT_DIR}/out/ota_unpack\""
    ${SCRIPT_DIR}/mk_otapackage.py unpack \
        --ota_pkg $ota_file \
        --out "${SCRIPT_DIR}/out/ota_unpack"
}

function repack()
{
    echo "repack from \"${SCRIPT_DIR}/out/ota_unpack\""
    ${SCRIPT_DIR}/mk_otapackage.py repack \
        --image_dir "${SCRIPT_DIR}/out/ota_unpack"
}

function mk_ota_pack()
{
    local pack_type="$1"
    local source_dir="$2"

    if [ x"$OTA_COMPRESS_TYPE" == x"tar" ];then
        if [ -f ${source_dir} ];then
            img_dir=`dirname ${source_dir}`
        else
            img_dir=${source_dir}
        fi
        zstd.py ${img_dir} ${SCRIPT_DIR}/out/imgs_compressed
        export IMG_COMPRESS_DIR=${SCRIPT_DIR}/out/imgs_compressed
    fi

    case "$pack_type" in
        "sys")
            echo "create all_in_one"
            ${SCRIPT_DIR}/mk_otapackage.py sys_pkg \
                --image_dir ${source_dir}
            ;;
        "sys_signed")
            echo "create all_in_one_signed"
            ${SCRIPT_DIR}/mk_otapackage.py sys_pkg_signed \
                --image_dir ${source_dir}
            ;;
        "full")
            echo "create all_in_one_full"
            ${SCRIPT_DIR}/mk_otapackage.py full_pkg \
                --image_dir ${source_dir}
            ;;
        "full_signed")
            echo "create all_in_one_full_signed"
            ${SCRIPT_DIR}/mk_otapackage.py full_pkg_signed \
                --image_dir ${source_dir}
            ;;
        "app")
            echo "create app "
            ${SCRIPT_DIR}/mk_otapackage.py app_pkg \
                --image_dir ${source_dir}
            ;;
        "asw")
            echo "create asw "
            ${SCRIPT_DIR}/mk_otapackage.py asw_pkg \
                --image_dir ${source_dir}
            ;;
        "bsw")
            echo "create bsw "
            ${SCRIPT_DIR}/mk_otapackage.py bsw_pkg \
                --image_dir ${source_dir}
            ;;
        "asw_bsw")
            echo "create asw_bsw "
            ${SCRIPT_DIR}/mk_otapackage.py asw_bsw_pkg \
                --image_dir ${source_dir}
            ;;
        "dataset")
            echo "create dataset "
            ${SCRIPT_DIR}/mk_otapackage.py dataset_pkg \
                --image_dir ${source_dir}
            ;;
        "middleware")
            echo "create middleware "
            ${SCRIPT_DIR}/mk_otapackage.py middleware_pkg \
                --image_dir ${source_dir}
            ;;
        "clone")
            echo "create clone.zip "
            ${SCRIPT_DIR}/mk_otapackage.py clone_pkg_signed \
                --image_dir ${source_dir}
            ;;
        "mcu")
            echo "create mcu_all_in_one"
            ${SCRIPT_DIR}/mk_otapackage.py mcu_pkg \
                --image_dir ${source_dir}
            ;;
        "mcu_signed")
            echo "create mcu_all_in_one"
            ${SCRIPT_DIR}/mk_otapackage.py mcu_pkg_signed \
                --image_dir ${source_dir}
            ;;
        "non_pcv")
            echo "create all_in_one_full_non_pcv.zip and mcu_non_pcv.zip"
            ${SCRIPT_DIR}/mk_otapackage.py non_pcv \
                --image_dir ${source_dir}
            ;;
        "non_pcv_signed")
            echo "create mcu_all_in_one.zip"
            echo "create all_in_one_full_non_pcv.zip and mcu_non_pcv.zip"
            ${SCRIPT_DIR}/mk_otapackage.py non_pcv_signed \
                --image_dir ${source_dir}
            ;;

        *)
            echo "Error: Invalid package type specified: $pack_type"
            return 1
            ;;
    esac
}


function mk_inc_pack()
{
    local pack_type="$1"
    local old_pkg="$2"
    local new_pkg="$3"
    local old_pkg_name=$(basename $old_pkg)
    local new_pkg_name=$(basename $new_pkg)
    local suffix="${old_pkg_name#*.}"

    if [ x"$suffix" == x"zst.tar" ];then
        export OTA_COMPRESS_TYPE="tar"
    else
        export OTA_COMPRESS_TYPE="zip"
    fi
    if [ $pack_type = "sys" ]; then
        local tgt_pkg_name="all_in_one_signed.${suffix}"
    elif [ $pack_type = "full" ]; then
        local tgt_pkg_name="all_in_one_full_signed.${suffix}"
    elif [ $pack_type = "non_pcv" ]; then
        local tgt_pkg_name="all_in_one_full_signed_non_pcv.${suffix}"
    else
        local tgt_pkg_name="${pack_type}.${suffix}"
    fi

    # echo "$old_pkg_name $new_pkg_name $tgt_pkg_name"
    if [ "$old_pkg_name" != $tgt_pkg_name ] || [ "$new_pkg_name" != $tgt_pkg_name  ]; then
        echo "Error: Input param <old_pkg> or <new_pkg> error"
        print_help
        exit 1
    fi

    if [ -d "${SCRIPT_DIR}/out/deploy/{$pack_type}_new" ]; then
        rm -rf "${SCRIPT_DIR}/out/deploy/{$pack_type}_new"
    fi

    case "$pack_type" in
        "sys")
            echo "create all_in_one_signed_inc"
            ${SCRIPT_DIR}/mk_otapackage.py sys_pkg_signed_inc \
                --old_pkg "$old_pkg" \
                --ota_pkg "$new_pkg"
            ;;
        "full")
            echo "create all_in_one_full_signed_inc"
            ${SCRIPT_DIR}/mk_otapackage.py full_pkg_signed_inc \
                --old_pkg "$old_pkg" \
                --ota_pkg "$new_pkg"
            ;;
        "app")
            echo "create app_inc"
            ${SCRIPT_DIR}/mk_otapackage.py app_pkg_inc \
                --old_pkg "$old_pkg" \
                --ota_pkg "$new_pkg"
            ;;
        "asw")
            echo "create asw_inc"
            ${SCRIPT_DIR}/mk_otapackage.py asw_pkg_inc \
                --old_pkg "$old_pkg" \
                --ota_pkg "$new_pkg"
            ;;
        "bsw")
            echo "create bsw_inc"
            ${SCRIPT_DIR}/mk_otapackage.py bsw_pkg_inc \
                --old_pkg "$old_pkg" \
                --ota_pkg "$new_pkg"
            ;;
        "asw_bsw")
            echo "create asw_bsw_inc"
            ${SCRIPT_DIR}/mk_otapackage.py asw_bsw_pkg_inc \
                --old_pkg "$old_pkg" \
                --ota_pkg "$new_pkg"
            ;;
        "dataset")
            echo "create dataset_inc"
            ${SCRIPT_DIR}/mk_otapackage.py dataset_pkg_inc \
                --old_pkg "$old_pkg" \
                --ota_pkg "$new_pkg"
            ;;
        "middleware")
            echo "create middleware_inc"
            ${SCRIPT_DIR}/mk_otapackage.py middleware_pkg_inc \
                --old_pkg "$old_pkg" \
                --ota_pkg "$new_pkg"
            ;;
        "non_pcv")
            echo "create all_in_one_full_signed_non_pcv_inc.zip"
            ${SCRIPT_DIR}/mk_otapackage.py full_pkg_signed_non_pcv_inc \
                --old_pkg "$old_pkg" \
                --ota_pkg "$new_pkg"
            ;;
        *)
            echo "Error: Invalid package type specified: $pack_type"
            return 1
            ;;
    esac
}


if [ "$#" -lt 1 ]; then
    print_help
    exit 1
fi

while [ "$#" -gt 0 ]; do
    case "$1" in
        -x|unpack|-unpack|--unpack)
            if [ "$#" -lt 2 ]; then
                echo "Error: Invalid Param"
                print_help
                exit 1
            fi

            ota_file="$2"
            shift 2
            unpack "$ota_file"
            ;;
        -r|repack|-repack|--repack)
            if [ "$#" -gt 1 ]; then
                echo "Error: Invalid Param"
                print_help
                exit 1
            fi
            repack
            shift
            ;;
        -i|-inc)
            if [ "$#" -ne 6 ] || [ "$3" != "-old" ] || [ "$5" != "-new" ]; then
                echo "Error: Invalid Param"
                print_help
                exit 1
            fi

            pack_type="$2"
            old_pkg="$4"
            new_pkg="$6"
            shift 6
            mk_inc_pack "$pack_type" "$old_pkg" "$new_pkg"
            ;;
        -c|creat|-creat)
            if [ "$#" -ne 4 ] || [ "$3" != "-d" ]; then
                echo "Error: Invalid Param"
                print_help
                exit 1
            fi

            pack_type="$2"
            source_dir="$4"
            shift 4
            mk_ota_pack "$pack_type" "$source_dir"
            ;;
        -h|-help|--help)
            print_help
            exit 0
            ;;
        *)
            echo "Error: Invalid option: $1"
            print_help
            exit 1
            ;;
    esac
done
