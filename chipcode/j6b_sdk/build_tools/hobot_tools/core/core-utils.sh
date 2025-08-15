#!/bin/bash

set -xe

function dependon()
{
    if [ "$ENABLE_BUILD_DEPENDENCY" = "false" ];then
        return
    fi
    for m in $@
    do
        local path=$(grep -r "/$m/build.sh$" $ALL_MODULES_LIST)

        echo "+++++++++++++++++"
        echo "begin to build $m"
        $path || exit 1
        echo "end build $m"
        echo "+++++++++++++++++"
    done
    unset m
}

function cpfiles()
{
    if [ $# -ne 2 ];then
        echo "Usage: cpfiles \"sourcefiles\" \"destdir\""
        exit 1
    fi

    mkdir -p $2 || {
        echo "mkdir -p $2 failed"
        exit 1
    }

    for f in $1
    do
        if [ -a $f ];then
            cp -af $f $2 || {
                echo "cp -af $f $2 failed"
                exit 1
            }
        fi
    done
    echo "cpfiles $1 $2"
}

function move_file()
{
    target_root=$1
    manifest=$2
    cat ${manifest} | while read file;
    do
        src_file=${file%=>*}
        dst_file=${file#*=>}
        echo "mv ${src_file} => ${dst_file}"
        mv ${target_root}/${src_file} ${target_root}/${dst_file}
    done
}

function runcmd()
{
    if [ $# -ne 1 ];then
        echo "Usage: runcmd command_string"
        exit 1
    fi

    (set -ex; $1)
}

function set_out_path()
{
    current_path=`pwd`
    export OUT_DIR=${OUTPUT_BUILD_DIR}/${current_path#*${HR_TOP_DIR}}
    echo "${OUT_DIR} out of source build"
    mkdir -p ${OUT_DIR}
}

# build option select(all clean)
function buildopt()
{
    prepare_sources
    if [ -z "$1" ];then
        action="all"
    else
        action="$1"
    fi

    if [ "${HR_BUILD_ALL_FROM_TOP}" != "true" -a "${PARAL_BUILD_ON}" != "true" ] && [ "$action" = "all_dep" -o "$action" = "clean_dep" ] ;then
        if [ ! -f ${FULL_MODULES_DEPENDS} ]; then
            get_depends.sh full
        fi
        get_depends.sh $(pwd) module
        paral_build.py "${action%%_dep}"
    else
        case ${action} in
        all)
            echo "build all"
            all
            ;;
        clean)
            echo "build clean"
            clean
            ;;
        *)
            echo "Usage: $0 [all|clean]"
            exit 1
            ;;
        esac
    fi
}

function cal_mtdparts
{
    gpt_config=`GPTParse.py -s all:all`
    local part_name=""
    local part_offset=0
    local part_size=0
    local unit="s"
    local arr=""
    local mtdparts_str=${mtdids_str##*=}:
    for line in ${gpt_config}
    do
        arr=(${line//:/ })
        part_name=${arr[0]}
        part_offset=$(trans_unit 1 ${arr[1]}${unit})
        echo $part_offset
        part_offset_str=$(echo "obase=16; ${part_offset}" | bc)
        part_size=$(trans_unit 1 ${arr[2]}${unit})
        mtdparts_str="${mtdparts_str}${part_size}@0x${part_offset_str}(${part_name}),"
    done
    mtdparts_str=${mtdparts_str%,*}
    mtdparts_str=${mtdparts_str%,*}
    mtdparts_str="${mtdparts_str},-@0x${part_offset_str}(${part_name})"
    echo "Using: $mtdparts_str"
}

# trans_unit takes the base unit(in bytes) as first input and the string to be
# converted as second input to translate the target number in base.
# For example trans_unit 512 1M will translate 1M into sectors which will echo 2048
function trans_unit() {
    local blk_sz=$1
    local num=$2
    local c=${num:0-1}

    num=$(echo $num | tr "[A-Z]" "[a-z]")
    if [ -z "$(echo $c | sed 's#[0-9]##g')" ]; then
        echo $(( num / blk_sz ))
    elif [ "$c" = "k" ]; then
        echo $((${num:0:0-1}*1024 / blk_sz))
    elif [ "$c" = "m" ]; then
        echo $((${num:0:0-1}*1024*1024 / blk_sz))
    elif [ "$c" = "g" ]; then
        echo $((${num:0:0-1}*1024*1024*1024 / blk_sz))
    elif [ "$c" = "s" ]; then
        echo $((${num:0:0-1}*512 / blk_sz))
    else
        echo "Error: Unknown size [$num]"
        exit 1
    fi
}

# get_partition_size now will ONLY get the size of first item in partition
# TODO: Fix to get actual partiton size, item offet in partition and item size accordingly
function get_partition_size()
{
    local blk_sz=$1
    local partition_name=$2
    dir_partition_size=$(($(GPTParse.py -s ${partition_name}:size) * $blk_sz))
    echo $dir_partition_size
}

function avb_get_part_size()
{
    get_partition_size $@
}

function split_string()
{
    result_value=$1
    result_value=${result_value#*\'}
    result_value=${result_value%\'*}
    echo ${result_value}
}

function inList()
{
    if [ $# -ne 2 ];then
        echo "Usage: inList element list"
        exit 1
    fi

    local arr=$2
    local result=1
    local elem

    # echo "arr: ${arr[*]}"
    for elem in ${arr[*]}
    do
        #echo "elem:$elem, \$1=$1"
        if [ "$elem" = "$1" ];then
            #echo "result is 0"
            result=0
            break
       fi
    done

    return $result
}


function make_warning_file()
{
    if [ -z $1 -o -z $2 ];then
        echo "make warning file faild"
        exit 1
    fi
    local warning_txt_name=$1
    local uptime=$2
    touch $warning_txt_name
    echo "wait_before_query: $uptime" > $warning_txt_name
    echo "estimate: $uptime" >> $warning_txt_name
    echo "msg: the update will take about $uptime seconds" >> $warning_txt_name
}

# for kernel initramfs select
function add_initramfs_src()
{
    config=$1
    local rootfspre="CONFIG_INITRAMFS_SOURCE=\"${DEPLOY_RECOVERY_DIR}\""
    local rootfsnone="CONFIG_INITRAMFS_SOURCE=\"\""
    sed -i "/${rootfsnone}/a CONFIG_INITRAMFS_COMPRESSION=\".gz\"" ${config}
    sed -i "/${rootfsnone}/a CONFIG_INITRAMFS_ROOT_GID=`id -u $(whoami)`" ${config}
    sed -i "/${rootfsnone}/a CONFIG_INITRAMFS_ROOT_UID=`id -u $(whoami)`" ${config}
    sed -i "s#${rootfsnone}#${rootfspre}#g" ${config}
}
