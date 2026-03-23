#!/bin/bash

function check_rootfs()
{
    local remote_pkg_name="$1"
    local pkg_ver="$2"
    local rootfs_dir_name="$3"
    local full_path="${deploy_dir}/${rootfs_dir_name}"
    declare remote_rootfs_sha1 local_rootfs_sha1 deb_name

    if [ ! -d "${deb_dl_dir}" ] || [ ! -f "$(find "${deb_dl_dir}" -name "${remote_pkg_name}_${pkg_ver}*" 2>/dev/zero | tail -n 1)" ]; then
        echo "download ${remote_pkg_name}_${pkg_ver}"
        download_deb "${remote_pkg_name}" "${pkg_ver}" "${deb_dl_dir}"
        flag=1
        return
    fi

    if [ ! -d "${full_path}" ];then
        flag=1
        return
    fi

    deb_name=$(find "${deb_dl_dir}" -name "${remote_pkg_name}_${pkg_ver}*" 2>/dev/zero | tail -n 1)
    remote_rootfs_sha1=$(apt-cache show "${remote_pkg_name}=${pkg_ver}" | grep "SHA1" | awk '{print $2}')
    local_rootfs_sha1=$(sha1sum "${deb_name}" | awk '{print $1}')

    if [ "${remote_rootfs_sha1}" != "${local_rootfs_sha1}" ]; then
        echo "update ${remote_pkg_name} to ${pkg_ver}"
        download_deb "${remote_pkg_name}" "${pkg_ver}" "${deb_dl_dir}"
        flag=1
        return
    fi
}

function handle_remote_rootfs
{
    local remote_pkg_name="$1"
    local pkg_ver="$2"
    local rootfs_dir_name="$3"
    declare deb_name
    if [ ! -d "${deploy_dir}" ];then
        mkdir -p "${deploy_dir}"
    fi

    flag=0
    check_rootfs "${remote_pkg_name}" "${pkg_ver}" "${rootfs_dir_name}"
    deb_name=$(find "${deb_dl_dir}" -name "${remote_pkg_name}_${pkg_ver}*" 2>/dev/zero | tail -n 1)
    if [ "$flag" == "1" ] && [ -n "${rootfs_dir_name}" ];then
        eval echo "Extracting $(basename "${deb_name}")" "${log_relocated}"
        rm -rf "${deploy_dir:?}/${rootfs_dir_name:?}"
        dpkg-deb -x "${deb_name}" "${deploy_dir}/"
        touch "${deploy_dir:?}/${rootfs_dir_name:?}/rootfs_recreated"
    fi
}

function fix_link()
{
    local rootfs_dir="$1"
    local lib_dir=${rootfs_dir}/usr/lib/aarch64-linux-gnu

    so_list=$(find "${lib_dir}" -name "*.so" 2>/dev/zero)
    for so in ${so_list}; do
        if [ ! -e "${so}" ] && [ -L "${so}" ]; then
            ori_file=$(ls -l "${so}" | awk '{print $NF}')
            ln -sfr "${rootfs_dir}/${ori_file}" "${so}"
        fi
    done
}

function handle_local_rootfs()
{
	local pkg="$1"
	local pkg_ver="$2"
	local rootfs_dir_name="$3"
	local local_pkg_dir="$4"
	local deb_dl_dir="$5"
	local full_path="${deploy_dir}/${rootfs_dir_name}"
	local all_suffix=".deb"

	flag=0
	if [ ! -d "${full_path}" ];then
		flag=1
	fi
	mkdir -p "${deb_dl_dir}"
	update_local_pkg "${pkg}" "${deb_dl_dir}" "${pkg_ver}" "${local_pkg_dir}"

	if [ ${flag} == 1 ];then
		rm -rf "${deploy_dir:?}/${rootfs_dir_name:?}"
		for suffix in ${all_suffix}; do
			dl_pkg_name=$(find "${deb_dl_dir}" -name "${pkg}_${pkg_ver}*${suffix}" 2>/dev/zero | tail -n 1)
			if [ ! -f "${dl_pkg_name}" ]; then
				eval echo "No rootfs $(basename "${dl_pkg_name}"), please download it!"
				exit 1
			fi
			eval echo "Extracting $(basename "${dl_pkg_name}")"
			mkdir -p "${deploy_dir}/${rootfs_dir_name}"
			if [ "${suffix}" = ".deb" ]; then
				fakeroot dpkg-deb --fsys-tarfile "${dl_pkg_name}" | fakeroot tar -C "${deploy_dir}/" --keep-directory-symlink --extract
			else
				tar xf "${dl_pkg_name}" -C "${deploy_dir}/${rootfs_dir_name}" --keep-directory-symlink
			fi
			touch "${deploy_dir:?}/${rootfs_dir_name:?}/rootfs_recreated"
		done

		if [[ x"$rootfs_dir_name" == x"rootfs-dev" && x"$HR_TARGET_MODE" == x"debug" ]]; then
			${rootfs_hijack_dir}/proot -0 -R ${rootfs_dev_dir}	\
				-b ${rootfs_hijack_dir}:/deb -q ${rootfs_hijack_dir}/qemu-aarch64-static 	\
				dpkg -i --force-conflicts /deb/libunwind-dev_1.6.2-3_arm64.deb >/dev/null 2>&1
			${rootfs_hijack_dir}/proot -0 -R ${rootfs_dev_dir}	\
				-b ${rootfs_hijack_dir}:/deb -q ${rootfs_hijack_dir}/qemu-aarch64-static	\
				dpkg -i --force-conflicts /deb/libunwind-setjmp0-dev_1.6.2-3_arm64.deb >/dev/null 2>&1
			ln -sf libunwind.so.8.0.1 ${rootfs_dev_dir}/lib/aarch64-linux-gnu/libunwind.so
		fi
	fi
}

function create_link()
{
	local ori=$1
	local dest=$2
	if [ -L "${dest}" ] || [ -d "${dest}" ]; then
		rm -rf "${dest}"
	fi
	ln -rsf "${ori}" "${dest}"
}

deploy_dir=${TARGET_DEPLOY_DIR}
deb_dl_dir="${PRODUCT_DEB_DIR}/rootfs-pkg"
rootfs_deb_pkg=${ROOTFS_TAR_PACKAGE}
rootfs_deb_pkg_ver=${ROOTFS_TAR_PKG_VERSION}
rootfs_dev_deb_pkg_ver=${ROOTFS_DEV_TAR_PKG_VERSION}
rootfs_dev_deb_pkg=${ROOTFS_DEV_TAR_PACKAGE}
local_pkg_dir=${HB_PREBUILT_PKG_LOCAL_PATH}
rootfs_dev_dir="${deploy_dir}/rootfs-dev"
rootfs_hijack_dir="${SRC_PREBUILTS_DIR}/deb_package/debian_hijack"

log_file=${OUTPUT_LOG_DIR}/envsetup.log
log_relocated="1>>\"${log_file}\" 2>&1"
mkdir -p "$(dirname "${log_file}")"

if [ "${HB_PREBUILT_PKG_LOCATION}" = "remote" ]; then
    handle_remote_rootfs "${rootfs_deb_pkg}" "${rootfs_deb_pkg_ver}" rootfs
    handle_remote_rootfs "${rootfs_dev_deb_pkg}" "${rootfs_dev_deb_pkg_ver}" rootfs-dev
else
	handle_local_rootfs "${rootfs_deb_pkg}" "${rootfs_deb_pkg_ver}" rootfs "${local_pkg_dir}" "${deb_dl_dir}"
	handle_local_rootfs "${rootfs_dev_deb_pkg}" "${rootfs_dev_deb_pkg_ver}" rootfs-dev "${local_pkg_dir}" "${deb_dl_dir}"
fi

fix_link "${deploy_dir}/rootfs-dev"
