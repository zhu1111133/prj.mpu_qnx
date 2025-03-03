#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

function print_help() {
    echo "Usage: $0 [OPTIONS]..."
    echo "Options:"
    echo "  -x, -unpack <ota_package>        Unpack the given OTA package file."
    echo "  -r, -repack                      Repack the files into a new OTA package."
    echo "  -c, -create <pack_type> -d <source_dir>"
    echo "       Generate OTA package by source dir or img_packages."
    echo "       <pack_type>: middleware, app, sys, full ... etc."
    echo "       <source_dir>: app and middleware require the fs dir or xxx.img, sys and full require img dir."
    echo "       (e.g.)run \"$0 -c app -d /root/app/app.img\"."
    echo "       (e.g.)run \"$0 -c sys -d /root/img_packages/\""
    echo "  -i, -inc <pack_type> -old <old_pkg> -new <new_pkg>"
    echo "       Create an incremental OTA package."
    echo "       <pack_type>: sys, full, middleware, app ... etc."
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
        --out_dir "${SCRIPT_DIR}/out/ota_unpack"
}

function repack()
{
    echo "repack from \"${SCRIPT_DIR}/out/ota_unpack\""
    ${SCRIPT_DIR}/mk_otapackage.py repack \
        --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
        --ota_process ${SCRIPT_DIR}/out/ota_unpack/ota_process \
        --image_dir "${SCRIPT_DIR}/out/ota_unpack" \
        --prepare_dir "${SCRIPT_DIR}/out/ota_deploy" \
        --sign_key ${SCRIPT_DIR}/private_key.pem \
        --out_dir "${SCRIPT_DIR}/out/ota_repack"
}

function mk_ota_pack()
{
    local pack_type="$1"
    local source_dir="$2"

    case "$pack_type" in
        "sys")
            echo "create all_in_one.zip"
            ${SCRIPT_DIR}/mk_otapackage.py sys_pkg \
                --ota_process "${SCRIPT_DIR}/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --image_dir ${source_dir} \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"
            ;;
        "full")
            echo "create all_in_one_full.zip and all_in_one_full_signed.zip"
            ${SCRIPT_DIR}/mk_otapackage.py full_pkg \
                --ota_process "${SCRIPT_DIR}/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --image_dir ${source_dir} \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"

            ${SCRIPT_DIR}/mk_otapackage.py full_pkg_signed \
                --ota_process "${SCRIPT_DIR}/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --image_dir ${source_dir} \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"
            ;;
        "app")
            echo "create app.zip "
            extension="${source_dir##*.}"
            if [ ! X"img" == X$extension ]; then
                echo "should use -d path_to_app.img"
                return 1;
            fi
            ${SCRIPT_DIR}/mk_otapackage.py app_pkg \
                --ota_process "${SCRIPT_DIR}/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --app_dir ${source_dir} \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"
            ;;
        "middleware")
            echo "create middleware.zip "
            extension="${source_dir##*.}"
            if [ ! X"img" == X$extension ]; then
                echo "should use -d path_to_middleware.img"
                return 1;
            fi
            ${SCRIPT_DIR}/mk_otapackage.py middleware_pkg \
                --ota_process "${SCRIPT_DIR}/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --middleware_dir ${source_dir} \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"
            ;;
        "clone")
			echo "create clone.zip "
			mk_otapackage.py pkg_signed_clone \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--image_dir "${PRODUCT_IMAGE_DIR}/" \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"
			;;
        "mcu")
            echo "create mcu_all_in_one.zip"
            ${SCRIPT_DIR}/mk_otapackage.py mcu_pkg \
                --ota_process "${SCRIPT_DIR}/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --image_dir ${source_dir} \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"
            ;;
        "mcu_signed")
            echo "create mcu_all_in_one.zip"
            ${SCRIPT_DIR}/mk_otapackage.py mcu_pkg_signed \
                --ota_process "${SCRIPT_DIR}/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --image_dir ${source_dir} \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"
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

    if [ $pack_type = "sys" ]; then
        local tgt_pkg_name="all_in_one_signed.zip"
    elif [ $pack_type = "full" ]; then
        local tgt_pkg_name="all_in_one_full_signed.zip"
    else
        local tgt_pkg_name="${pack_type}.zip"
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
            echo "create all_in_one_signed_inc.zip"
            ${SCRIPT_DIR}/mk_otapackage.py unpack \
                --ota_pkg "$new_pkg" \
                --out_dir "${SCRIPT_DIR}/out/deploy/all_in_one_signed_new"

            ${SCRIPT_DIR}/mk_otapackage.py sys_pkg_signed_inc \
                --ota_process "${SCRIPT_DIR}/out/deploy/all_in_one_signed_new/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --image_dir "${SCRIPT_DIR}/out/deploy/all_in_one_signed_new" \
                --old_pkg "$old_pkg" \
                --diffpatch_dir "${SCRIPT_DIR}" \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"
            ;;
        "full")
            echo "create all_in_one_full_signed_inc.zip"
            ${SCRIPT_DIR}/mk_otapackage.py unpack \
                --ota_pkg "$new_pkg" \
                --out_dir "${SCRIPT_DIR}/out/deploy/all_in_one_full_signed_new"

            ${SCRIPT_DIR}/mk_otapackage.py full_pkg_signed_inc \
                --ota_process "${SCRIPT_DIR}/out/deploy/all_in_one_full_signed_new/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --image_dir "${SCRIPT_DIR}/out/deploy/all_in_one_full_signed_new" \
                --old_pkg "$old_pkg" \
                --diffpatch_dir "${SCRIPT_DIR}" \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"
            ;;
        "app")
            echo "create app_inc.zip"
            ${SCRIPT_DIR}/mk_otapackage.py unpack \
                --ota_pkg "$new_pkg" \
                --out_dir "${SCRIPT_DIR}/out/deploy/app_new"

            ${SCRIPT_DIR}/mk_otapackage.py app_pkg_inc \
                --ota_process "${SCRIPT_DIR}/out/deploy/app_new/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --app_dir "${SCRIPT_DIR}/out/deploy/app_new/app.img" \
                --old_pkg "$old_pkg" \
                --diffpatch_dir "${SCRIPT_DIR}" \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"
            ;;
        "middleware")
            echo "create middleware_inc.zip"
            ${SCRIPT_DIR}/mk_otapackage.py unpack \
                --ota_pkg "$new_pkg" \
                --out_dir "${SCRIPT_DIR}/out/deploy/middleware_new"

            ${SCRIPT_DIR}/mk_otapackage.py middleware_pkg_inc \
                --ota_process "${SCRIPT_DIR}/out/deploy/middleware_new/ota_process" \
                --partition_file "${SCRIPT_DIR}/${GPT_CONFIG##*/}" \
                --middleware_dir "${SCRIPT_DIR}/out/deploy/middleware_new/middleware.img" \
                --old_pkg "$old_pkg" \
                --diffpatch_dir "${SCRIPT_DIR}" \
                --prepare_dir "${SCRIPT_DIR}/out/deploy/" \
                --sign_key "${SCRIPT_DIR}/private_key.pem" \
                --out_dir "${SCRIPT_DIR}/out/ota_packages"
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
