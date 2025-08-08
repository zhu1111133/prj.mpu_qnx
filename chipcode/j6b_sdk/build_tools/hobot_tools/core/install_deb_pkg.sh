#!/bin/bash

function download_deb()
{
    local pkg_name=$1
    local pkg_ver=$2
    local download_dir=$3

    if [ -z "$(apt-cache search "${pkg_name}")" ]; then
        echo "${pkg_name} is not exists"
        exit 1
    fi

    if [ ! -d "${download_dir}" ]; then
        mkdir -p "${download_dir}"
    fi

    pushd "${download_dir}" > /dev/zero || exit
    rm -f "${pkg_name}*"
    if [ -z "${pkg_ver}" ];then
        eval apt-get download "${pkg_name}" "${log_relocated}"
    else
        eval apt-get download "${pkg_name}=${pkg_ver}" "${log_relocated}"
    fi
    popd > /dev/zero || exit
}

function update_deb_pkg()
{
    local remote_pkg_name="$1"
    local pkg_ver="$2"
    local deb_dl_dir="$3"

    declare remote_sha1 local_sha1 deb_name

    if [ -z "$(apt-cache search "${remote_pkg_name}")" ]; then
        echo "Unable to locate package ${remote_pkg_name}"
        exit 1
    fi
    if [ ! -d "${deb_dl_dir}" ] || [ ! -f "$(find "${deb_dl_dir}" -name "${remote_pkg_name}*" 2>/dev/zero | tail -n 1)" ]; then
        echo "download ${remote_pkg_name}_${pkg_ver}"
        download_deb "${remote_pkg_name}" "${pkg_ver}" "${deb_dl_dir}"
        return
    fi

    deb_name=$(find "${deb_dl_dir}" -name "${remote_pkg_name}*" 2>/dev/zero | tail -n 1)
    remote_sha1=$(apt-cache show "${remote_pkg_name}" | grep "SHA1" | awk '{print $2}')
    local_sha1=$(sha1sum "${deb_name}" | awk '{print $1}')

    if [ "${remote_sha1}" != "${local_sha1}" ]; then
        echo "update ${remote_pkg_name} to ${pkg_ver}"
        download_deb "${remote_pkg_name}" "${pkg_ver}" "${deb_dl_dir}"
        return
    fi
    eval echo "${remote_pkg_name}_${pkg_ver} is latest" "${log_relocated}"
    flag=0
}

function install_dev_deb_pkg()
{
    local pkg="$1"
    local deb_dl_dir="$2"
	local pkg_ver="$3"
	local install_dir="$4"
    flag=0

    update_deb_pkg "${pkg}" "${pkg_ver}" "${deb_dl_dir}"
    if [ ${flag} == 1 ] || [ -f "${install_dir}/rootfs_recreated" ]; then
        deb_name=$(find "${deb_dl_dir}" -name "${pkg}*" 2>/dev/zero | tail -n 1)
        eval echo "unpack ${pkg}" "${log_relocated}"
        dpkg-deb -x "${deb_name}" "${install_dir}"
    fi
}

function download_runtime_deb_pkg()
{
    local pkg="$1"
	local pkg_ver="$2"
	local deb_dl_dir="$3"
	update_deb_pkg "${pkg}" "${pkg_ver}" "${deb_dl_dir}"
}

function handle_remote_pkg()
{
	log_file=${log_out_dir}/envsetup.log
	log_relocated="1>>\"${log_file}\" 2>&1"
	g_pkg_name="$1"

    if [ -n "${g_pkg_name}" ]; then
        log_relocated=""
        _pkg_ver="HB_PKG_$(echo "${g_pkg_name//-/_}" | awk '{print toupper($0)}')_VERSION"
		pkg_ver=$(eval echo "\$${_pkg_ver}")


        if [[ $g_pkg_name == *"runtime"* ]]; then
            download_runtime_deb_pkg "$g_pkg_name" "${deb_rt_dl_dir}"
        elif [[ $g_pkg_name == *"dev"* ]]; then
            install_dev_deb_pkg "${g_pkg_name}" "${deb_dev_dl_dir}" "${rootfs_dev_dir}"
        else
            install_dev_deb_pkg "${g_pkg_name}-dev" "${deb_dev_dl_dir}" "${rootfs_dev_dir}"
            download_runtime_deb_pkg "${g_pkg_name}-runtime" "${deb_rt_dl_dir}"
        fi
        exit 0
    fi
    mkdir -p "$(dirname "${log_file}")"
    if [ -f "${log_file}" ]; then
        rm -f "${log_file}"
    fi
    eval apt-get update "${log_relocated}"
    bash "${local_scripts_dir}/handle_toolchain.sh" || {
        exit 1
    }
    bash "${local_scripts_dir}/handle_base_rootfs.sh" || {
        exit 1
    }
}

function update_local_pkg()
{
	local pkg="$1"
	local deb_dl_dir="$2"
	local pkg_ver="$3"
	local local_pkg_dir="$4"
	local all_suffix=".deb .tar.gz .tar.xz .tar"

	for suffix_dl in ${all_suffix}; do
		dl_pkg_name=$(find "${deb_dl_dir}" -name "${pkg}_${pkg_ver}*${suffix_dl}" 2>/dev/zero | tail -n 1)
		if [ ! -f "${dl_pkg_name}" ]; then
			continue
		else
			break
		fi
	done

	for suffix_lc in ${all_suffix}; do
		local_pkg_name=$(find "${local_pkg_dir}" -name "${pkg}_${pkg_ver}*${suffix_lc}" 2>/dev/zero | tail -n 1)
		if [ ! -f "${local_pkg_name}" ]; then
			continue
		fi

		if [ ! -f "${dl_pkg_name}" ] || [ $(stat -c %Y ${local_pkg_name}) -gt $(stat -c %Y ${dl_pkg_name}) ];then
			rsync -t "${local_pkg_name}" "${deb_dl_dir}/${local_pkg_name##*/}"
			flag=1
			break
		fi
	done
}

function install_local_dev_pkg()
{
	local pkg="$1"
	local deb_dl_dir="$2"
	local pkg_ver="$3"
	local install_dir="$4"
	local local_pkg_dir="$5"
	local all_suffix=".deb .tar.gz .tar.xz .tar"
	flag=0

	mkdir -p "${deb_dl_dir}"
	update_local_pkg "${pkg}" "${deb_dl_dir}" "${pkg_ver}" "${local_pkg_dir}"
	if [ ${flag} == 1 ] || [ -f "${install_dir}/rootfs_recreated" ]; then
		eval echo "unpack ${pkg}"
		for suffix in ${all_suffix}; do
			dl_pkg_name=$(find "${deb_dl_dir}" -name "${pkg}_${pkg_ver}*${suffix}" 2>/dev/zero | tail -n 1)
			if [ ! -f "${dl_pkg_name}" ]; then
				continue
			fi

			if [ "${suffix}" = ".deb" ]; then
				dpkg-deb --fsys-tarfile "${dl_pkg_name}" | tar -C "${install_dir}/" --keep-directory-symlink --extract
			else
				tar xf "${dl_pkg_name}" -C "${install_dir}/" --keep-directory-symlink
			fi
		done
	fi
}

function update_local_rt_pkg()
{
	local pkg="$1"
	local deb_rt_dl_dir="$2"
	local pkg_ver="$3"
	local local_pkg_dir="$4"
	local all_suffix=".deb .tar.gz .tar.xz .tar"
	flag=0

	mkdir -p "${deb_rt_dl_dir}"
	update_local_pkg "${pkg}" "${deb_rt_dl_dir}" "${pkg_ver}" "${local_pkg_dir}"
}

function handle_local_pkg()
{
	g_pkg_name="$1"

	if [ -n "${g_pkg_name}" ]; then
		_pkg_ver="HB_PKG_$(echo "${g_pkg_name//-/_}" | awk '{print toupper($0)}')_VERSION"
		pkg_ver=$(eval echo "\$${_pkg_ver}")
        if [[ $g_pkg_name == *"runtime"* ]]; then
            update_local_rt_pkg "${g_pkg_name}" "${deb_rt_dl_dir}" "${pkg_ver}" "${local_pkg_dir}"
        elif [[ $g_pkg_name == *"dev"* ]]; then
            install_local_dev_pkg "${g_pkg_name}" "${deb_dev_dl_dir}" "${pkg_ver}" "${rootfs_dev_dir}" "${local_pkg_dir}"
        else
            update_local_rt_pkg "${g_pkg_name}-runtime" "${deb_rt_dl_dir}" "${pkg_ver}" "${local_pkg_dir}"
            install_local_dev_pkg "${g_pkg_name}-dev" "${deb_dev_dl_dir}" "${pkg_ver}" "${rootfs_dev_dir}" "${local_pkg_dir}"
        fi
		return
	fi

	bash "${local_scripts_dir}/handle_toolchain.sh" || {
		exit 1
	}
	bash "${local_scripts_dir}/handle_base_rootfs.sh" || {
		exit 1
	}
}

deb_dl_dir="${PRODUCT_DEB_DIR}"
local_scripts_dir="${SRC_CORE_SCRIPTS_DIR}"
rootfs_dev_dir=${DEPLOY_ROOTFS_DEV_DIR}
log_out_dir=${OUTPUT_LOG_DIR}
local_pkg_dir=${HB_PREBUILT_PKG_LOCAL_PATH}
deb_dev_dl_dir=${deb_dl_dir}/dev-pkg
deb_rt_dl_dir=${deb_dl_dir}/runtime-pkg

export -f download_deb update_local_pkg

log_file=${OUTPUT_LOG_DIR}/envsetup.log
log_relocated="1>>\"${log_file}\" 2>&1"
mkdir -p "$(dirname "${log_file}")"

if [ "${HB_PREBUILT_PKG_LOCATION}" = "remote" ]; then
	handle_remote_pkg "$1"
else
	handle_local_pkg "$1"
fi
