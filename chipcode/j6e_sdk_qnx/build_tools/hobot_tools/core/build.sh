#!/bin/bash
#Copyright: Horizon Robotic
#Function: This script is the build highlevel interface.

if [ -f ${HR_TOP_DIR}/boschadpter/scripts/extbuild.sh ]; then
    source ${HR_TOP_DIR}/boschadpter/scripts/extbuild.sh
fi

# Does the capture script fail to execute
err_handler() {
	ret=$?
	[ "$ret" -eq 0 ] && return

	if [[ "${FUNCNAME[1]}" == *"docker"* ]];then
		docker_cleanup
	fi
	echo "ERROR: Running ${FUNCNAME[1]} failed!"
	echo "ERROR: exit code $ret from line ${BASH_LINENO[0]}:"
	echo "    $BASH_COMMAND"
	exit $ret
}

# detailed explanation of parameters
function help_msg()
{
	echo "Usage: build.sh <parameters>"
	echo "Available parameters:"
	while read -r line;do
		read -r -a line_entries <<< "$line"
		func_name=${line_entries[2]}
		if [[ "$func_name" == "build_"* ]];then
			echo "- ${func_name#*_}:"
			while read -r cur_help_line;do
				echo -e "\t ${cur_help_line}"
			done <<< "$(${func_name} --help)"
		fi
	done <<< "$(declare -F)"
}

function build_print_log()
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh print_log <module_name>"
		echo "module_name=uboot, kernel, liblog, package ... etc."
		echo "(e.g.) print image log, run \"build.sh print_log package\""
		return
	fi

	if [ -z "$(ls -A ${OUTPUT_LOG_DIR})" ];then
		echo "####################### log is empty !!! ##############################"
		return
	fi

    if [[ x"$1" == x"package" ]]; then
        cat "$OUTPUT_LOG_DIR"/package.log
    else
        compile_log_dir=$(find "${OUTPUT_LOG_DIR}"/*/ -maxdepth 0 -type d -exec ls -td {} + | head -n 1)
        log_file=$(find "$compile_log_dir" -name $1.log)
        if [ -n "$log_file" ] || [ -f "$log_file" ]; then
            cat "$log_file"
        else
            echo "module $1 log not found"
        fi
    fi
}

function build_print_mod()
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh print_mod <module_name>"
		echo "module_name=all, uboot, kernel, liblog, package ... etc."
		echo "(e.g.) print module configuration, run \"build.sh print_mod package\""
		return
	fi
	paral_build.py print "$@"

	finish_build
}

function print_warning()
{
	local compile_log_dir=$(find "${OUTPUT_LOG_DIR}"/*/ -maxdepth 0 -type d -exec ls -td {} + | head -n 1)

	for log_file in $(find ${compile_log_dir} -name *_err.log); do
		if [ -n "${log_file}" ] && [ -f "${log_file}" ] && [ -s "${log_file}" ]; then
			local log_name=${log_file##*/}
			echo -e "\e[33m ${log_name%%_*}-warning \e[0m"
			cat "$log_file"
		fi
	done
}

function build_part_config_parse()
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh part_config_parse <parameters>"
		echo "build.sh part_config_parse <part_name:attribute>"
		echo "part_name=uboot, boot, system, all ... etc."
		echo "attribute=start, end, size, all etc."
		echo "(e.g.) print the size of uboot, run \"build.sh part_config_parse uboot:size\""
		return
	fi

	GPTParse.py -s $1
}

# all works finish build
function finish_build()
{
    cd "$HR_TOP_DIR"
	echo "Running ${FUNCNAME[1]} succeeded."
    echo "========================================="
}

function docker_cleanup()
{
	if docker ps -a --filter "name=^${container_name}$" | grep "${container_name}" > /dev/null 2>&1 ;then

		# Must remove created container, docker exec will result in error
		(set -x; docker rm -f "${container_name}")
	fi
}

function update_system_version()
{
	# TODO Optimize the format of the system version number, "base version + date"
	ID_NAME=$(id -u -n)
	version="$ID_NAME@$(hostname) ${HR_TARGET_MODE} $(date '+%Y%m%d-%H%M%S')"
	if [ -n "${TAG_NAME}" ]; then
		version="${TAG_NAME} ${HR_TARGET_MODE} $(date '+%Y%m%d-%H%M%S')"
	fi

	if [ ! -f "${HR_TOP_DIR}/prebuilt/etc/version" ]; then
		touch "${HR_TOP_DIR}/prebuilt/etc/version"
	fi
	echo "${version}" > "${HR_TOP_DIR}"/prebuilt/etc/version
}


function update_runtime_config()
{
	local config_dir="${HR_TOP_DIR}/prebuilt/etc"
	if [ -d "${config_dir}" ]; then
		cp ${HR_RUNTIME_CONFIG} "${config_dir}/runtime_config"
		# cp ${HR_FSTAB_CONFIG} "${config_dir}/etc/hb-fstab"
	fi
}

function build_docker()
{
	if [[ "$1" == "--help" ]];then
		echo "Usage: build.sh docker <command>"
		echo "Available commands:"
		echo -e "\t- <build command>, all build.sh parameters are processed in docker"
		echo -e "\t- sys <sys command>, <sys command> will be executed in docker directly as shell commands"
		echo -e "\t- clean_out, ${OUTPUT_DIR} will be removed in docker with sufficient permission"
		echo -e "\t- clean_ccache, ${CCACHE_DIR} will be removed in docker with sufficient permission"
		echo -e "\t- clean_container, remove dangling docker container"
		return
	fi
	docker --version || {
		echo "docker not found! Please contact admin to install docker.io!"
		exit 1
	}

	username="$(whoami)"
	export uid="${UID}"
	proj_dir="${HR_TOP_DIR##*/}"

	export container_name="${username}_${proj_dir}"

	docker_img="${DOCKER_IMG}"

	if ! docker pull ${docker_img} &> /dev/null; then
		if ! docker inspect ${docker_img} &> /dev/null; then
			echo -e "Docker image: ${docker_img} does not exist!"
			exit 1
		fi
		echo "Use local docker image \"${docker_img}!\""
	fi

	if [[ "$1" == "sys" ]];then
		container_cmd=". envsetup.sh full && ${*:2}"
	elif [[ "$1" == "clean_out" ]];then
		container_cmd=". envsetup.sh && (set -x; rm -rf ${OUTPUT_DIR})"
	elif [[ "$1" == "clean_ccache" ]];then
		container_cmd=". envsetup.sh && (set -x; rm -rf ${CCACHE_DIR})"
	elif [[ "$1" == "clean_container" ]];then
		if docker ps -a --filter "name=^${container_name}$" | grep "${container_name}" > /dev/null 2>&1 ;then
			(set -x; docker rm -f "${container_name}")
		fi
		return
	else
		container_cmd=". envsetup.sh full && build.sh $*"
	fi
	if docker ps -a --filter "name=^${container_name}$" | grep "${container_name}" > /dev/null 2>&1 ;then
		(set -x; docker rm -f "${container_name}")
	fi
	docker_flags=()
	docker_flags+=(--cap-add=SYS_ADMIN --cap-add=MKNOD --cap-add=SYS_PTRACE)
	docker_flags+=(--security-opt=apparmor:unconfined)
	for d in /dev/loop*; do
		docker_flags+=(--device=$d)
	done
	docker_flags+=(--device-cgroup-rule='b 7:* rmw')
	docker_flags+=(--device-cgroup-rule='b 259:* rmw')
	docker_flags+=(-v /dev:/tmp/dev:ro)
		OPT_VOLUME=()
		[[ -e "/run/pcscd/pcscd.comm" ]] && OPT_VOLUME+=(-v "/run/pcscd/pcscd.comm:/run/pcscd/pcscd.comm")
		[[ -e "/var/log/client_library_sdk/pbdpclient.log" ]] && OPT_VOLUME+=(-v "/var/log/client_library_sdk/pbdpclient.log:/var/log/client_library_sdk/pbdpclient.log")
		[[ -e "/var/log/client_library_sdk/signingclient.log" ]] && OPT_VOLUME+=(-v "/var/log/client_library_sdk/signingclient.log:/var/log/client_library_sdk/signingclient.log")
		[[ -e "/var/log/client_library_sdk/ecupkiclient.log" ]] && OPT_VOLUME+=(-v "/var/log/client_library_sdk/ecupkiclient.log:/var/log/client_library_sdk/ecupkiclient.log")
	(set -x; docker run "${docker_flags[@]}" --name "${container_name}" -dt -v "${HR_TOP_DIR}/../../":"${HR_TOP_DIR}/../../"  "${OPT_VOLUME[@]}"  -w "${HR_TOP_DIR}" -e CONTAINER_OWNER_UID=${uid} -v "${HOME}":"${HOME}" -e HOME="${HOME}" -e USER_NAME="$(whoami)" -e USER_ID="$(id -u)" -e GROUP_ID="$(id -g)" "${docker_img}" /bin/bash)
	(set -x; docker exec -t "${container_name}" /bin/bash -c "while [ true ]; do cat /etc/passwd | grep $(whoami) > /dev/null && break; done")
	(set -x; docker exec -u "$(whoami)" -t "${container_name}" /bin/bash -c "${container_cmd}")

	docker_cleanup

	finish_build
}

function build_rootfs()
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh [docker] rootfs update"
		echo "    Add package to ubuntu rootfs"
		echo "    Must use root"
		return
	fi
	if [ "$(id -u)" -ne 0 ];then
		echo "only root can build rootfs"
		return
	fi
	local mode=$1

	local ubuntu_src_receip_dir=${SRC_ROOTFS_DIR}/source/recipe/

	local ubuntu_dst_receip_dir=${HR_TOP_DIR}/device/horizon/j6/rootfs_config_files/

	echo "============Start to add package to ubuntu rootfs========="

	if [ "$mode" = "generate" ]; then
		echo "start generate rootfs"

		cp ${ubuntu_src_receip_dir}/debian-rootfs-default.json 	\
			${ubuntu_dst_receip_dir}/rootfs_recipe_extern.json

		cp ${ubuntu_src_receip_dir}/debian-rootfs-dev.json	\
			${ubuntu_dst_receip_dir}/rootfs_dev_recipe_extern.json

		gen_debian_rootfs.sh "generate" \
			"$SRC_ROOTFS_CONFIG_DIR"/rootfs_recipe_extern.json \
			"$DEPLOY_ROOTFS_DIR"

		gen_debian_rootfs.sh "dev_generate" \
			"$SRC_ROOTFS_CONFIG_DIR"/rootfs_dev_recipe_extern.json \
			"$DEPLOY_ROOTFS_DEV_DIR"
		finish_build
		return
	else
		echo "The mode is not generate."
	fi

	gen_debian_rootfs.sh "$mode" \
		"$SRC_ROOTFS_CONFIG_DIR"/rootfs_recipe_extern.json \
		"$DEPLOY_ROOTFS_DIR"

	gen_debian_rootfs.sh "$mode" \
		"$SRC_ROOTFS_CONFIG_DIR"/rootfs_dev_recipe_extern.json \
		"$DEPLOY_ROOTFS_DEV_DIR"

	finish_build
}


function build_k_modules
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh k_module <path> <module_name>"
		echo "path=kernel-dirver, hobot-driver ... etc."
		echo "module_name=spi, i2c ... etc."
		echo "(e.g.) compile spi ko in hobot-driver, run \"build.sh k_module hobot-driver spi\""
		return
	fi

	"$SRC_KERNEL_DIR"/build.sh "$@"
    finish_build
}

function make_appsdk
{
	rm -rf ${TARGET_PRODUCT_DIR}/appsdk
	mkdir -p ${TARGET_PRODUCT_DIR}/appsdk
	cp -raf ${HR_TOP_DIR}/hardware/osal/common ${HR_TOP_DIR}/install/usr/include
	cp -raf ${HR_TOP_DIR}/hardware/osal/linux_compat ${HR_TOP_DIR}/install/usr/include
	cp -raf ${HR_TOP_DIR}/hardware/osal/qnx ${HR_TOP_DIR}/install/usr/include
	find ${HR_TOP_DIR}/install/usr/include/common -type f -name "*.c" -exec rm -f {} \;
	find ${HR_TOP_DIR}/install/usr/include/linux_compat -type f -name "*.c" -exec rm -f {} \;
	find ${HR_TOP_DIR}/install/usr/include/qnx -type f -name "*.c" -exec rm -f {} \;
	cp -raf ${HR_TOP_DIR}/install/aarch64le/lib ${TARGET_PRODUCT_DIR}/appsdk
	cp -raf ${HR_TOP_DIR}/install/aarch64le/bin ${TARGET_PRODUCT_DIR}/appsdk
	cp -raf ${HR_TOP_DIR}/install/aarch64le/sbin ${TARGET_PRODUCT_DIR}/appsdk
	cp -raf ${HR_TOP_DIR}/install/usr/include ${TARGET_PRODUCT_DIR}/appsdk
	7z a ${TARGET_PRODUCT_DIR}/Appsdk.7z ${TARGET_PRODUCT_DIR}/appsdk
	mv ${TARGET_PRODUCT_DIR}/Appsdk.7z ${TARGET_PRODUCT_DIR}/appsdk
}


function build_sdk
{
	if [[ $# -eq 0 ]]; then
		echo "==========Start build appsdk and platformsdk==========="
		mk_sdk.py
	elif [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh sdk <sdkname> or build.sh sdk"
		echo -e "\tsdkname=appsdk or platformsdk."
		echo -e "\tIf there are no input parameters, all sdk will be compiled."
		echo -e "\t(e.g.) compile appsdk, run \"build.sh sdk appsdk\""
	elif [[ "$1" == "appsdk" ]]; then
		echo "==========Start build appsdk==========="
		make_appsdk
	elif [[ "$1" == "platformsdk" ]]; then
		echo "==========Start build platformsdk==========="
		mk_sdk.py platformsdk
	else
		echo "Usage error!"
		echo "Usage: build.sh sdk <sdkname> or build.sh sdk"
		exit 1
	fi
}

function build_symbols
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh [docker] symbols"
		echo "    Add symbols to packages"
		return
	fi
	mkdir -p ${TARGET_PRODUCT_DIR}/symbols/basesystem/
	cp -raf ${HR_TOP_DIR}/install/aarch64le/lib ${TARGET_PRODUCT_DIR}/symbols/basesystem/
	cp -raf ${HR_TOP_DIR}/install/aarch64le/bin ${TARGET_PRODUCT_DIR}/symbols/basesystem/
	cp -raf ${HR_TOP_DIR}/install/aarch64le/sbin ${TARGET_PRODUCT_DIR}/symbols/basesystem/

}

function build_misc
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh [docker] misc"
		echo "    Add tools to package"
		return
	fi
	${HB_PKG_MISC_TOOLS_PATH}/xmodem_tools/build.sh
}
function build_img
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh [docker] img <part_name>"
		echo "part_name=uboot_a, boot_a, all disk ... etc."
		echo "(e.g.) make disk.img, run \"build.sh img disk\""
		return
	fi

    	echo "==========Start build diskimg==========="

	PATH=$PATH:$QNX_HOST/usr/bin:$QNX_CONFIGURATION/bin:$QNX_BASE/jre/bin:$QNX_BASE/host/common/bin

	partitions.py -m "$1"

	finish_build
}

function build_otapackage
{

	print_help() {
		echo "Usage:"
		echo "    bd otapackage all"
		echo "        create all_in_one and all_in_one_full ota packages"
		echo "    bd otapackage app"
		echo "        create app ota packages"
		echo "    bd otapackage middleware"
		echo "        create middleware ota packages"
		echo "    bd otapackage --help"
		echo "        help information"
	}

	if [[ "$1" == "--help" ]]; then
		print_help
		return
	fi
    echo "==========Start begin otapackage==========="
	case "$1" in
		"all")
			echo "create all_in_one.zip "
			mk_otapackage.py sys_pkg \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--image_dir "${PRODUCT_IMAGE_DIR}/" \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"

			mk_otapackage.py sys_pkg_signed \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--image_dir "${PRODUCT_IMAGE_DIR}/" \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"

			echo "create all_in_one_full.zip "
			mk_otapackage.py full_pkg \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--image_dir "${PRODUCT_IMAGE_DIR}/" \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"

			echo "create all_in_one_full_signed.zip "
			mk_otapackage.py full_pkg_signed \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--image_dir "${PRODUCT_IMAGE_DIR}/" \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"
			;;
		"sys")
			echo "create all_in_one.zip "
			mk_otapackage.py sys_pkg \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--image_dir "${PRODUCT_IMAGE_DIR}/" \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"
			;;
		"full")
			echo "create all_in_one_full.zip "
			mk_otapackage.py full_pkg \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--image_dir "${PRODUCT_IMAGE_DIR}/" \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"

			echo "create all_in_one_full_signed.zip "
			mk_otapackage.py full_pkg_signed \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--image_dir "${PRODUCT_IMAGE_DIR}/" \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"
			;;
		"app")
			mk_otapackage.py app_pkg \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--app_dir "${DEPLOY_APP_DIR}/" \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"
			;;
		"middleware")
			mk_otapackage.py middleware_pkg \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--middleware_dir "${DEPLOY_MIDDLEWARE_DIR}/" \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"
			;;
		"app_inc")
			if [ -z "$2" ]; then
				echo "Error: Old ota package path argument is missing."
				exit 1
			fi

			echo "create app_inc.zip "
			mk_otapackage.py app_pkg_inc \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--app_dir "${DEPLOY_APP_DIR}_inc/" \
				--old_pkg $2 \
				--diffpatch_dir "${SRC_OTA_TOOLS_DIR}"/ota_diff_tool \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"
			;;
		"middleware_inc")
			if [ -z "$2" ]; then
				echo "Error: Old ota package path argument is missing."
				exit 1
			fi
			echo "create middleware_inc.zip "
			mk_otapackage.py middleware_pkg_inc \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--middleware_dir "${DEPLOY_MIDDLEWARE_DIR}/" \
				--old_pkg $2 \
				--diffpatch_dir "${SRC_OTA_TOOLS_DIR}"/ota_diff_tool \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"
			;;
		"sys_inc")
			echo "create all_in_one_inc.zip "
			if [ -z "$2" ]; then
				echo "Error: Old ota package path argument is missing."
				exit 1
			fi
			mk_otapackage.py sys_pkg_inc \
				--ota_process "${DEPLOY_OTAPACK_DIR}"/tools/ota_process \
				--partition_file "${PRODUCT_IMAGE_DIR}/${GPT_CONFIG##*/}" \
				--image_dir "${PRODUCT_IMAGE_DIR}/" \
				--old_pkg $2 \
				--diffpatch_dir "${SRC_OTA_TOOLS_DIR}"/ota_diff_tool \
				--prepare_dir "${DEPLOY_OTAPACK_DIR}/" \
				--sign_key "${SRC_OTA_TOOLS_DIR}"/keys/private_key.pem \
				--out_dir "${PRODUCT_OTA_DIR}/"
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
		"help")
			print_help
			exit 0
			;;
		*)
			echo "Unknown cmd: $1"
			print_help
			exit 1
			;;
	esac

    finish_build
}

function build_module
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh [docker] module <module_name>"
		echo "part_name=uboot, kernel, hbutils ... etc."
		echo "(e.g.) compile kernel, run \"build.sh module kernel\""
		return
	fi

   	echo "==========Start build $1 module==========="
	export HR_BUILD_ALL_FROM_TOP="true"
	PATH=$PATH:$QNX_HOST/usr/bin:$QNX_CONFIGURATION/bin:$QNX_BASE/jre/bin:$QNX_BASE/host/common/bin
	# execute build_setup.sh the first time
	[ -f ${HR_TOP_DIR}/external/glm/Makefile.dnm ] || bash ${HR_TOP_DIR}/prebuilt/build_setup.sh

	make prebuilt
	build_toolchain

	paral_build.py build "$1"

	# print compile warning
	print_warning

    finish_build
}

function build_clean
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh clean <module_name>"
		echo "part_name=uboot, kernel, hbutils ... etc."
		echo "(e.g.) clean kernel, run \"build.sh clean kernel\""
		return
	fi
    echo "==========Start clean $1 module==========="

	paral_build.py clean "$1"

    finish_build
}

function build_cleanall
{
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh cleanall"
		echo "clean all compile output files"
		echo "(e.g.) clean all, run \"build.sh cleanall\""
		return
	fi
	echo "==========Start clean all module==========="


	bash ${HR_TOP_DIR}/uboot/build.sh clean

	# save PATH
	OLD_PYTHONPATH=$PYTHONPATH

	# build qnx
	PATH=$PATH:$QNX_HOST/usr/bin:$QNX_CONFIGURATION/bin:$QNX_BASE/jre/bin:$QNX_BASE/host/common/bin
	make -C ${HR_TOP_DIR} clean

	# restore PATH
	export PYTHONPATH=$OLD_PYTHONPATH

	bash ${HR_TOP_DIR}/hbbin/build.sh clean
	bash ${HR_TOP_DIR}/tools/misc_tools/build.sh clean

	rm -rf ${TARGET_PRODUCT_DIR}/symbols/basesystem/

	# paral_build.py clean all
	rm -rf ${OUTPUT_HBROOTFS_DIR}
	finish_build
}

function build_toolchain
{
	if [[ "$1" == "--help" ]];then
		echo "build toolchain"
		return
	fi
	[ -f ${HR_TOP_DIR}/out/host/toolchain ] || mkdir -p ${HR_TOP_DIR}/out/host/toolchain
	cp ${HR_TOP_DIR}/prebuilt/toolchain/aarch64-linux-hb-gcc_12.2.0_amd64.deb ${HR_TOP_DIR}/out/host/toolchain/
	if [ ! -d "${HR_TOP_DIR}/out/host/toolchain/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu" ]; then
    	dpkg-deb -x ${HR_TOP_DIR}/out/host/toolchain/aarch64-linux-hb-gcc_12.2.0_amd64.deb ${HR_TOP_DIR}/out/host/toolchain/
	fi
}

# build all projects
function build_demo
{
	if [[ "$1" == "--help" ]];then
		echo "build all image in partition config"
		return
	fi

	export HR_BUILD_ALL_FROM_TOP="true"
	# List relationship information
	echo "============================================"
	echo "TARGET_ARCH=${ARCH}"
	echo "TARGET_MODE=${HR_TARGET_MODE}"
	echo "TARGET_CHIP=${HR_TARGET_PROJECT}"
	echo "TARGET_BASE_BOARD=${HR_BASE_BOARD_TYPE}"
	echo "TARGET_SUB_BOARD=${HR_SUB_BOARD_TYPE}"
	echo "TARGET_TOOLCHAIN_CONFIG=${TOOLCHAIN_NAME}"
	echo "============================================"

	# execute build_setup.sh the first time
	[ -f ${HR_TOP_DIR}/external/glm/Makefile.dnm ] || bash ${HR_TOP_DIR}/prebuilt/build_setup.sh

	update_system_version
	update_runtime_config

	# get toolchain for uboot
	build_toolchain
	bash ${HR_TOP_DIR}/uboot/build.sh

	# save PATH
	OLD_PYTHONPATH=$PYTHONPATH

	# build qnx
	PATH=$PATH:$QNX_HOST/usr/bin:$QNX_CONFIGURATION/bin:$QNX_BASE/jre/bin:$QNX_BASE/host/common/bin
	make -C ${HR_TOP_DIR}

	# restore PATH
	export PYTHONPATH=$OLD_PYTHONPATH

	# build hbbin
	build_module hbbin
	# build misc_tools
	build_module misc_tools

	[ -d ${TARGET_DEPLOY_DIR}/optee/{HR_TARGET_MODE}/ ] || mkdir -p ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/
	cp ${HR_TOP_DIR}/prebuilt/tmp/tee-pager_v2.bin ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/

	# make image
	build_img all



	build_symbols

	build_misc

}


# build all projects
function build_all
{
	if [[ "$1" == "--help" ]];then
		echo "build all image in partition config"
		return
	fi

	export HR_BUILD_ALL_FROM_TOP="true"
	# List relationship information
	echo "============================================"
	echo "TARGET_ARCH=${ARCH}"
	echo "TARGET_MODE=${HR_TARGET_MODE}"
	echo "TARGET_CHIP=${HR_TARGET_PROJECT}"
	echo "TARGET_BASE_BOARD=${HR_BASE_BOARD_TYPE}"
	echo "TARGET_SUB_BOARD=${HR_SUB_BOARD_TYPE}"
	echo "TARGET_TOOLCHAIN_CONFIG=${TOOLCHAIN_NAME}"
	echo "============================================"

	# execute build_setup.sh the first time
	[ -f ${HR_TOP_DIR}/external/glm/Makefile.dnm ] || bash ${HR_TOP_DIR}/prebuilt/build_setup.sh

	update_system_version
	update_runtime_config

	# PATH
	PATH=$PATH:$QNX_HOST/usr/bin:$QNX_CONFIGURATION/bin:$QNX_BASE/jre/bin:$QNX_BASE/host/common/bin

	# get toolchain
	make prebuilt
	build_toolchain

	paral_build.py build all

	[ -d ${TARGET_DEPLOY_DIR}/optee/{HR_TARGET_MODE}/ ] || mkdir -p ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/
	cp ${HR_TOP_DIR}/prebuilt/tmp/tee-pager_v2.bin ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/

	# make image
	build_img all



	build_symbols
	build_misc
}

# build disk projects
function build_disk
{
	if [[ "$1" == "--help" ]];then
		echo "build all image in partition config"
		return
	fi

	export HR_BUILD_ALL_FROM_TOP="true"
	# List relationship information
	echo "============================================"
	echo "TARGET_ARCH=${ARCH}"
	echo "TARGET_MODE=${HR_TARGET_MODE}"
	echo "TARGET_CHIP=${HR_TARGET_PROJECT}"
	echo "TARGET_BASE_BOARD=${HR_BASE_BOARD_TYPE}"
	echo "TARGET_SUB_BOARD=${HR_SUB_BOARD_TYPE}"
	echo "TARGET_TOOLCHAIN_CONFIG=${TOOLCHAIN_NAME}"
	echo "============================================"

	# execute build_setup.sh the first time
	[ -f ${HR_TOP_DIR}/external/glm/Makefile.dnm ] || bash ${HR_TOP_DIR}/prebuilt/build_setup.sh

	update_system_version
	update_runtime_config

	# PATH
	PATH=$PATH:$QNX_HOST/usr/bin:$QNX_CONFIGURATION/bin:$QNX_BASE/jre/bin:$QNX_BASE/host/common/bin

	# get toolchain
	make prebuilt
	build_toolchain

	paral_build.py build all

	[ -d ${TARGET_DEPLOY_DIR}/optee/{HR_TARGET_MODE}/ ] || mkdir -p ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/
	cp ${HR_TOP_DIR}/prebuilt/tmp/tee-pager_v2.bin ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/

	# make image
	build_img disk



	build_symbols
	build_misc
}

####################################entry to build##########################################
# Check whether the environment variables are exported
# if [ ! -f "${HR_TOP_DIR}/.config" ]; then
#     echo "Please to run make menuconfig !!!"
#     exit 1
# fi

if [ "${MENUCONFIG_ENVSETUP}" != "true" ]; then
    echo "Please to run make menuconfig !!!"
    exit 1
fi

# show the current build version
export BUILD_PROJECT_VERSION="1.0"
echo "build_system_version:${BUILD_PROJECT_VERSION}"

# Record the current compilation mode
if [ ! -d "${OUTPUT_DIR}" ];then
    mkdir -p "${OUTPUT_DIR}"
fi
# echo "${HR_TARGET_MODE}" > ${OUTPUT_DIR}/version

build_repository_state_check() {
	if [[ "$1" == "--help" ]]; then
		echo "Usage: build.sh [docker] repository_state_check"
		echo "    Check repository status"
		return
	fi
    repo_clean=1
    for repository in $(${HR_TOP_DIR}/.repo/repo/repo list -p 2>&1)
    do
        pushd $repository 2>&1 >/dev/null
        if [ ! -z "$(git status --porcelain)" ]; then
            echo "repository: $repository not clean, please check it"
            repo_clean=0
        fi
        popd 2>&1 >/dev/null
    done

    if [[ $repo_clean != 1 ]]; then
        echo "repo check failed, please run \"git status --porcelain for detail\""
        exit 1
    fi
}

# MAIN
is_in_docker=$(ps -o comm= 1 | grep -Eq "systemd|init" || echo "in_docker")
set -eE
if [[ $(type -t build_"$1") == function ]];then
	trap 'err_handler' ERR INT
	echo "processing option: $1"
	if [ -z "$is_in_docker" -a "$1" != "docker" ];then
		. envsetup.sh full
	fi
	if [ -n "$is_in_docker" ] || [ -f /.dockerenv ]; then
		cp -rf ${HR_TOP_DIR}/../../tools-bosch-shared/docker/client_library_sdk/pbdpclient.conf /etc/client_library_sdk/pbdpclient.conf
		cp -rf ${HR_TOP_DIR}/../../tools-bosch-shared/docker/client_library_sdk/ecupkiclient.conf /etc/client_library_sdk/ecupkiclient.conf
		cp -rf ${HR_TOP_DIR}/../../tools-bosch-shared/docker/client_library_sdk/signingclient.conf /etc/client_library_sdk/signingclient.conf
		cp -rf ${HR_TOP_DIR}/../../tools-bosch-shared/docker/client_library_sdk/cbdpclient.conf /etc/client_library_sdk/cbdpclient.conf
	fi
	build_"$1" "${@:2}"
else
	help_msg
fi
