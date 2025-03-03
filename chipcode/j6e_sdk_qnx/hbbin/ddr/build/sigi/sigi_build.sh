#! /bin/bash
# Copyright: Horizon Robotic
# Function: This scripts is used to build sigi-j6p ddr image
set -e

# fill tool path
FILL_TOOL=scripts/pkgtool/fill_img

# link script source and target files
LD_FILE_PARA=sigi_ddr_para_base.ld

# file name about output image
OUT_FILE_NAME_PARA=ddr_para

# main entry file about output image
MAIN_FILE_PARA=boot/hobot_ddr_para.o

# static library platform for requirements
STATIC_LIB_TARGET=()
# sigi support a78 and r52 platform
SUPPORT_TARGET=(a78 r52)

OUTPUT=$1
VERB=$2
DDRC_PATH=$3
COMBINE=$4
DEBUG=0
DDRC_START_ADDR=0xcc30000
COMBINE_FILE="ddrc_init_${CONFIG_PARA_ARCH}.bin"
MAX_SIZE=$(( 512 * 1024 ))

function fill_image()
{
	local FILL_VERBOSE=
	if [ "$VERB" -eq 1 ]; then
		FILL_VERBOSE="-v"
	fi

	local FILL_DEBUG=
	if [ "$DEBUG" -eq 1 ]; then
		FILL_DEBUG="-d"
	fi

	# fill & pack
	if ! "${FILL_TOOL}" "${FILL_DEBUG}" -f "${OUTPUT}/${CONFIG_PARA_ARCH}/${TARGET_FILE_PARA}.bin" \
		-s "${CONFIG_PARA_LD_LENGEH}" -c '0' "${FILL_VERBOSE}"; then
		return 1
	else
		mv "${OUTPUT}/${CONFIG_PARA_ARCH}/${TARGET_FILE_PARA}.bin" "${OUTPUT}/${TARGET_FILE_PARA}.bin"
	fi

	return 0
}

function mk_info()
{
	# update target file
	TARGET_FILE_PARA=${OUT_FILE_NAME_PARA}_${CONFIG_PARA_ARCH}
}

function mk_dir()
{
	# if output directory does not exsit, create it
	if [ ! -d "${OUTPUT}/${CONFIG_PARA_ARCH}" ]; then
		mkdir -p "${OUTPUT}/${CONFIG_PARA_ARCH}"
	fi
}

MAKEFLAGS="--no-print-directory"

function mk_ld()
{
	# build link script
	make -C ld CONFIG_TEXT_BASE="${CONFIG_PARA_TEXT_BASE}" CONFIG_LD_LENGTH="${CONFIG_PARA_LD_LENGEH}K" OUTPUT="${OUTPUT}/${tar}" \
				CPU="${CONFIG_PARA_ARCH}" CONFIG_EXT_INCLUDE="${OUTPUT}/${CONFIG_PARA_ARCH}/include" \
				"${OUTPUT}/${CONFIG_PARA_ARCH}/${LD_FILE_PARA}" V="${VERB}" "${MAKEFLAGS}"
}

function update_text_base() {
    # 检查是否设置了DDRC_PATH
    if [ -z "$DDRC_PATH" ]; then
        echo "DDRC_PATH is not set."
        return 1
    fi

    # 检查DDRC_PATH是否存在
    if [ ! -e "$DDRC_PATH" ]; then
        echo "DDRC_PATH $DDRC_PATH does not exist."
        return 1
    fi

    # 获取DDRC_PATH的实际大小
    size=$(stat -c%s "$DDRC_PATH")

    # 计算向上与4K对齐的大小
    aligned_size=$(( (size + 4095) / 4096 * 4096 ))

    # 计算新的CONFIG_PARA_TEXT_BASE值
    new_value=$((DDRC_START_ADDR + aligned_size))

    # 更新.config文件中的CONFIG_PARA_TEXT_BASE
    if grep -q "^CONFIG_PARA_TEXT_BASE=" $OUTPUT/.config; then
        # 使用sed进行替换
        sed -i "s/^CONFIG_PARA_TEXT_BASE=.*/CONFIG_PARA_TEXT_BASE=0x$(printf '%x' $new_value)/" $OUTPUT/.config
    else
        # 如果没有找到相关配置，则添加新行
        echo "CONFIG_PARA_TEXT_BASE=0x$(printf '%x' $new_value)" >> $OUTPUT/.config
    fi

    #echo "Updated CONFIG_PARA_TEXT_BASE to 0x$(printf '%x' $new_value) in $OUTPUT/.config"
}

function lib_target()
{
	local new_tar=$1
	local tar
	for tar in "${STATIC_LIB_TARGET[@]}"; do
		if [ "$new_tar" = "$tar" ]; then
			return
		fi
	done
	STATIC_LIB_TARGET+=("$new_tar")
}

function mk_lib()
{
	local tar
	for tar in "${STATIC_LIB_TARGET[@]}"; do
		cp -r "${OUTPUT}/.config" "${OUTPUT}/$tar/"
		make "libddr_$tar.a" CPU="$tar" PRJ="${TARGET_PROJECT}" V="${VERB}" O="${OUTPUT}/$tar" -j12
		if [ $? -ne 0 ]; then
			exit 1
		fi
	done
	return 0
}


function mk_prj_clean()
{
	local tar
	for tar in "${SUPPORT_TARGET[@]}"; do
		if [ -d "${OUTPUT}/${tar}" ]; then
			make clean V="${VERB}" O="${OUTPUT}/$tar"
		fi
	done
}


function mk_prj_distclean()
{
	local tar
	for tar in "${SUPPORT_TARGET[@]}"; do
		if [ -d "${OUTPUT}/${tar}" ]; then
			make distclean V="${VERB}" O="${OUTPUT}/$tar"
		fi
	done
}

function combine_ddrc_ddrp() {
    if [ "$COMBINE" != 1 ]; then
        return 0
    fi

    DDRP_PATH="${OUTPUT}/${CONFIG_PARA_ARCH}/${TARGET_FILE_PARA}.bin"
    # 检查文件是否存在
    if [ ! -f "$DDRC_PATH" ]; then
        echo "File $DDRC_PATH does not exist."
        return 1
    fi

    if [ ! -f "$DDRP_PATH" ]; then
        echo "File $DDRP_PATH does not exist."
        return 1
    fi

    OUT_DDRC_PATH="${OUTPUT}/ddrc.bin"
    cp $DDRC_PATH ${OUT_DDRC_PATH}

    # 获取DDRC_PATH文件大小
    size_ddrc=$(stat -c%s $OUT_DDRC_PATH)

    # 计算向上对齐到4K的大小
    aligned_size_ddrc=$(( (size_ddrc + 4095) / 4096 * 4096 ))

    fill_zeros=$(($aligned_size_ddrc - $size_ddrc))
    # 使用 dd 命令生成需要的零并追加到第一个文件
    dd if=/dev/zero bs=1 count=$fill_zeros status=none >> "$OUT_DDRC_PATH"

    # 创建最终的ddrc_init_arch.bin文件
    cat "$OUT_DDRC_PATH" "$DDRP_PATH" > "${OUTPUT}/$COMBINE_FILE"

    # 检查最终文件大小是否超过512K
    final_size=$(stat -c%s "${OUTPUT}/$COMBINE_FILE")

    if [ "$final_size" -gt "$MAX_SIZE" ]; then
        echo "Error: The generated file exceeds $MAX_SIZE."
        return 1
    else
        echo "The file ${OUTPUT}/$COMBINE_FILE has been created successfully."
    fi
}

function fill_bss()
{
	bin_path="${OUTPUT}/${CONFIG_PARA_ARCH}/${TARGET_FILE_PARA}.bin"
	elf_path="${OUTPUT}/${CONFIG_PARA_ARCH}/${TARGET_FILE_PARA}"

	ddr_end_addr=$(nm $elf_path | grep __DDR_END__ | awk '{print $1}')
	ddr_start_addr=$(nm $elf_path | grep __DDR_START__ | awk '{print $1}')
	need_ddr_size=$(( 0x$ddr_end_addr - 0x$ddr_start_addr ))

	# 获取DDRC_PATH文件大小
	real_ddr_size=$(stat -c%s $bin_path)

	# 计算所需大小
	fill_zeros=$(expr $need_ddr_size - $real_ddr_size)
	# 使用 dd 命令生成需要的零并追加文件末尾
	dd if=/dev/zero bs=1 count=$fill_zeros status=none >> "$bin_path"
}

function mk_build()
{
	update_text_base

	source "$OUTPUT/.config"
	# print project build information
	mk_info

	lib_target "${CONFIG_PARA_ARCH}"

	# create target directory
	mk_dir

	# build unified static library
	mk_lib
	if [ $? -ne 0 ]; then
		exit 1
	fi

	# build link script
	mk_ld

	# build ddr para img
	make -j12 "${TARGET_FILE_PARA}" CPU="${CONFIG_PARA_ARCH}" PRJ="${TARGET_PROJECT}" FVP="${FVP}" \
	 		 MAIN_FILE="${MAIN_FILE_PARA}" LINK_SCRIPT="${LD_FILE_PARA}" V="${VERB}" O="${OUTPUT}/${CONFIG_PARA_ARCH}"

	fill_bss
	# build successfully
	echo "Generated ${OUTPUT}/${CONFIG_PARA_ARCH}/${TARGET_FILE_PARA}.bin Successfully"

	COMBINE_FILE="ddrc_init_${CONFIG_PARA_ARCH}.bin"
	combine_ddrc_ddrp
}

mk_build
