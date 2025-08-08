#!/bin/bash

function check_hashbin()
{
	local full_path="$1"

	if ! hashdeep -h > /dev/null 2>&1; then
		echo "Please install hashdeep"
	fi

	if [ -f "${full_path}/filehash.bin" ]; then
		key_path=$(grep "hashdeep -rl" "${full_path}"/filehash.bin)
		if (cd "${full_path}" && hashdeep -k "${full_path}/filehash.bin" -arl ${key_path##*-rl} > /dev/null 2>&1); then
			eval echo "${local_toolchain} hash check passed!" "${log_relocated}"
		else
			echo "${local_toolchain} hash check Failed!"
			flag=1
		fi
	else
		#echo "${local_toolchain} hashfile.bin not found!"
		flag=1
	fi
}

function check_toolchain()
{
    local full_path="${out_toolchain_dir}/${local_toolchain}"
    declare remote_toolchain_sha1 local_toolchain_sha1 gcc_deb
    gcc_deb=$(find "${deb_dl_dir}" -name "${remote_toolchain}*" 2>/dev/zero | tail -n 1)

    if [ ! -f "${gcc_deb}" ]; then
        echo "download ${remote_toolchain}_${cc_ver}"
        download_deb "${remote_toolchain}" "${cc_ver}" "${deb_dl_dir}"
        flag=1
        return
    fi

    if [ ! -d "${full_path}" ];then
        flag=1
        return
    fi

    gcc_deb=$(find "${deb_dl_dir}" -name "${remote_toolchain}*" 2>/dev/zero | tail -n 1)
    remote_toolchain_sha1=$(apt-cache show "${remote_toolchain}" | grep "SHA1" | awk '{print $2}')
    local_toolchain_sha1=$(sha1sum "${gcc_deb}" | awk '{print $1}')

    if [ "${remote_toolchain_sha1}" != "${local_toolchain_sha1}" ]; then
        echo "update ${remote_toolchain} to ${cc_ver}"
        download_deb "${remote_toolchain}" "${cc_ver}" "${deb_dl_dir}"
        flag=1
        return
    fi
check_hashbin "${full_path}"
}

function handle_remote_toolchain()
{
    declare gcc_deb
    if [ ! -d "${out_toolchain_dir}" ];then
        mkdir -p "${out_toolchain_dir}"
    fi

    flag=0
    check_toolchain
    gcc_deb=$(find "${deb_dl_dir}" -name "${remote_toolchain}*" 2>/dev/zero | tail -n 1)
    if [ "$flag" == "1" ] && [ -n "${local_toolchain}" ];then
        eval echo "Extracting $(basename "${gcc_deb}")" "${log_relocated}"
        rm -rf "${out_toolchain_dir:?}/${local_toolchain:?}"
        dpkg-deb -x "${gcc_deb}" "${out_toolchain_dir}/"
    fi
}

function handle_local_toolchain()
{
	local pkg="$1"
	local deb_dl_dir="$2"
	local pkg_ver="$3"
	local out_toolchain_dir="$4"
	local local_toolchain="$5"
	local full_path="${out_toolchain_dir}/${local_toolchain}"
	local all_suffix=".deb .tar.gz .tar.xz .tar"

	mkdir -p "${out_toolchain_dir}"
	mkdir -p "${deb_dl_dir}"

	flag=0
	update_local_pkg "${pkg}" "${deb_dl_dir}" "${pkg_ver}" "${local_pkg_dir}"
	if [ "$flag" == "0" ]; then
		check_hashbin "${full_path}"
	fi

	if [ "$flag" == "1" ] && [ -n "${local_toolchain}" ];then
		rm -rf "${out_toolchain_dir:?}/${local_toolchain:?}"
		for suffix in ${all_suffix}; do
			dl_pkg_name=$(find "${deb_dl_dir}" -name "${pkg}_${pkg_ver}*${suffix}" 2>/dev/zero | tail -n 1)
			if [ ! -f "${dl_pkg_name}" ]; then
				continue
			fi
			eval echo "Extracting $(basename "${dl_pkg_name}")"
			if [ "${suffix}" = ".deb" ]; then
				dpkg-deb --fsys-tarfile "${dl_pkg_name}" | tar -C "${out_toolchain_dir}/" --keep-directory-symlink --extract
			else
				tar xf "${dl_pkg_name}" -C "${out_toolchain_dir}/" --keep-directory-symlink
			fi
		done
	fi
}

if [ -f ${CROSS_COMPILE}gcc ];then
	echo "toolchian has extracted ."
	exit 0
fi
remote_toolchain="${REMOTE_TOOLCHAIN_NAME}"
local_toolchain="${TOOLCHAIN_NAME}"
cc_ver=${CC_VER_STR#*_}
out_toolchain_dir="${OUT_TOOLCHAIN_DIR}"
local_pkg_dir=${HB_PREBUILT_PKG_LOCAL_PATH}
deb_dl_dir="${PRODUCT_DEB_DIR}/toolchain-pkg"

log_file=${OUTPUT_LOG_DIR}/envsetup.log
log_relocated="1>>\"${log_file}\" 2>&1"
mkdir -p "$(dirname "${log_file}")"

if [ "${HB_PREBUILT_PKG_LOCATION}" = "remote" ]; then
	handle_remote_toolchain
else
	handle_local_toolchain "${remote_toolchain}" "${deb_dl_dir}" "${cc_ver}" "${out_toolchain_dir}" "${local_toolchain}"
fi
